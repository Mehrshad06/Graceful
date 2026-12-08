
#include <algorithm>
#include <array>
#include <atomic>
#include <chrono>
#include <cctype>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <mutex>
#include <random>
#include <sstream>
#include <string>
#include <thread>
#include <tuple>
#include <unordered_map>
#include <utility>
#include <vector>

using namespace std;
namespace fs = std::filesystem;

// ============================================================================
// P(7) GRACEFUL LABELING SOLVER
//
// Hybrid:
//   1. CSV-trained empirical probability model from exhaustive P(3), P(4),
//      and P(5) graceful labelings.
//   2. Difference-first / wavefront search inspired by the friend's solver.
//   3. Exact graceful-labeling constraints. Probabilities ONLY rank branches.
//
// P(n):
//   vertices: a, b1..bn, c1..cn, d
//   edges:
//      a-bi                      (all i)
//      bi-cj                     (i != j)
//      cj-d                       (all j)
//
// P(7):
//   V = 16 vertices
//   M = 56 edges
//   labels = 0..56
//   differences = 1..56
//
// Fixed:
//   a = 0
//   b7 = 56
//   b1 < b2 < ... < b7
//
// Difference 55 root split is COMPLETE under these anchors:
//   (i) b6 = 55, giving edge a-b6 of difference 55
//   (ii) c_j = 1 for j=1..6, giving edge b7-c_j of difference 55
// There are therefore 7 root scenarios.
//
// The search is exact within every scenario. The learned model is heuristic
// only: it changes ordering, never legality.
// ============================================================================

static constexpr int TARGET_N = 7;
static constexpr int TARGET_M = TARGET_N * TARGET_N + TARGET_N; // 56
static constexpr int TARGET_V = 2 * TARGET_N + 2;               // 16

static constexpr int A = 0;
static constexpr int B0 = 1;   // b_i = B0 + (i-1)
static constexpr int C0 = 8;   // c_i = C0 + (i-1)
static constexpr int D = 15;

static constexpr uint64_t LABEL_MASK =
    (uint64_t{1} << (TARGET_M + 1)) - 1ULL;
static constexpr uint64_t DIFF_MASK =
    (uint64_t{1} << TARGET_M) - 1ULL;

static atomic<bool> g_stop{false};
static atomic<uint64_t> g_nodes{0};
static atomic<uint64_t> g_candidates{0};
static atomic<uint64_t> g_prunes{0};
static atomic<uint64_t> g_forward_checks{0};
static atomic<uint64_t> g_solutions{0};
static atomic<int> g_active_threads{0};
static atomic<int> g_best_assigned{0};
static atomic<int> g_best_diffs{0};
static atomic<int> g_best_difference{TARGET_M + 1};

static mutex g_output_mutex;
static chrono::steady_clock::time_point g_start_time;

// -----------------------------------------------------------------------------
// Options
// -----------------------------------------------------------------------------

struct Options {
    fs::path data_dir;
    int threads = 7;
    uint64_t seed = 0;
    double time_limit_seconds = 0.0; // 0 = unlimited
    bool randomize_ties = true;
    int forward_difference_count = 6;
    size_t max_candidates_per_difference = 0; // 0 = unlimited
    bool verbose_candidates = false;
};

// -----------------------------------------------------------------------------
// Training data representation
//
// Local indexing is ALWAYS n-specific:
//
//   0       = a
//   1..n    = b1..bn
//   n+1..2n = c1..cn
//   2n+1    = d
//
// This avoids the previous P(7)-indexing bug when reading P(3)/P(4)/P(5).
// -----------------------------------------------------------------------------

struct TrainingSolution {
    int n = 0;
    int m = 0;
    vector<int> lab;
};

// -----------------------------------------------------------------------------
// Role abstraction used by the probability model.
// -----------------------------------------------------------------------------

enum class RoleType : int {
    A = 0,
    B = 1,
    C = 2,
    D = 3,
    UNKNOWN = 4
};

struct RolePos {
    RoleType role = RoleType::UNKNOWN;
    double rank = 0.0; // normalized 0..1 inside B/C layer
};

static RolePos role_pos(int v, int n) {
    if (v == 0) return {RoleType::A, 0.0};
    if (v >= 1 && v <= n) {
        const double r = (n <= 1) ? 0.0 : double(v - 1) / double(n - 1);
        return {RoleType::B, r};
    }
    if (v >= n + 1 && v <= 2 * n) {
        const double r = (n <= 1) ? 0.0 : double(v - (n + 1)) / double(n - 1);
        return {RoleType::C, r};
    }
    if (v == 2 * n + 1) return {RoleType::D, 0.0};
    return {RoleType::UNKNOWN, 0.0};
}

// -----------------------------------------------------------------------------
// Edge helpers for arbitrary n.
// -----------------------------------------------------------------------------

enum class EdgeType : int {
    AB = 0,
    BC = 1,
    CD = 2,
    UNKNOWN = 3
};

static EdgeType edge_type_n(int u, int v, int n) {
    const bool au = (u == 0), av = (v == 0);
    const bool bu = (u >= 1 && u <= n), bv = (v >= 1 && v <= n);
    const bool cu = (u >= n + 1 && u <= 2 * n);
    const bool cv = (v >= n + 1 && v <= 2 * n);
    const int d = 2 * n + 1;
    const bool du = (u == d), dv = (v == d);

    if ((au && bv) || (av && bu)) return EdgeType::AB;
    if ((bu && cv) || (bv && cu)) return EdgeType::BC;
    if ((cu && dv) || (cv && du)) return EdgeType::CD;
    return EdgeType::UNKNOWN;
}

static vector<pair<int,int>> build_edges_n(int n) {
    vector<pair<int,int>> edges;
    edges.reserve(n * n + n);

    for (int i = 1; i <= n; ++i) {
        edges.emplace_back(0, i);
    }

    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= n; ++j) {
            if (i == j) continue;
            edges.emplace_back(i, n + j);
        }
    }

    const int d = 2 * n + 1;
    for (int j = 1; j <= n; ++j) {
        edges.emplace_back(n + j, d);
    }

    return edges;
}

static vector<pair<int,int>> build_target_edges() {
    return build_edges_n(TARGET_N);
}

// -----------------------------------------------------------------------------
// CSV parsing
// -----------------------------------------------------------------------------

static string trim_copy(string s) {
    auto not_space = [](unsigned char c) { return !std::isspace(c); };

    s.erase(s.begin(),
            find_if(s.begin(), s.end(), not_space));

    s.erase(find_if(s.rbegin(), s.rend(), not_space).base(),
            s.end());

    return s;
}

static vector<string> parse_csv_line(const string& line) {
    vector<string> out;
    string cur;
    bool in_quotes = false;

    for (size_t i = 0; i < line.size(); ++i) {
        const char ch = line[i];

        if (ch == '"') {
            if (in_quotes && i + 1 < line.size() && line[i + 1] == '"') {
                cur.push_back('"');
                ++i;
            } else {
                in_quotes = !in_quotes;
            }
        } else if (ch == ',' && !in_quotes) {
            out.push_back(cur);
            cur.clear();
        } else {
            cur.push_back(ch);
        }
    }

    out.push_back(cur);
    return out;
}

// Removes whitespace, '*', punctuation, and makes lowercase.
// Thus "*b2", " b2 ", "B2", "*B2*" all normalize to "b2".
static string normalize_header(string s) {
    s = trim_copy(s);

    string r;
    r.reserve(s.size());

    for (unsigned char c : s) {
        if (std::isalnum(c)) {
            r.push_back(static_cast<char>(std::tolower(c)));
        }
    }
    return r;
}

static bool parse_int_str(const string& s, int& out) {
    const string t = trim_copy(s);
    if (t.empty()) return false;

    char* end = nullptr;
    const long x = strtol(t.c_str(), &end, 10);

    if (end == t.c_str() || *end != '\0') return false;

    if (x < numeric_limits<int>::min() ||
        x > numeric_limits<int>::max()) {
        return false;
    }

    out = static_cast<int>(x);
    return true;
}

static int infer_n_from_filename(const string& filename) {
    // Expected: solutions_n3_labels.csv, etc.
    const string key = "_n";
    const size_t p = filename.find(key);
    if (p == string::npos) return -1;

    size_t q = p + key.size();
    size_t r = q;

    while (r < filename.size() && std::isdigit(
               static_cast<unsigned char>(filename[r]))) {
        ++r;
    }

    if (r == q) return -1;

    if (filename.substr(r) != "_labels.csv") return -1;

    try {
        return stoi(filename.substr(q, r - q));
    } catch (...) {
        return -1;
    }
}

static int find_header_column(const vector<string>& normalized_headers,
                              const string& canonical_name) {
    const string wanted = normalize_header(canonical_name);

    for (size_t i = 0; i < normalized_headers.size(); ++i) {
        if (normalized_headers[i] == wanted) {
            return static_cast<int>(i);
        }
    }

    return -1;
}

static vector<TrainingSolution> read_training_csv(
    const fs::path& file,
    string& error)
{
    vector<TrainingSolution> rows;

    ifstream in(file);
    if (!in) {
        error = "cannot open file";
        return rows;
    }

    string line;
    if (!getline(in, line)) {
        error = "empty file";
        return rows;
    }

    const int n = infer_n_from_filename(file.filename().string());
    if (n < 1) {
        error = "could not infer n from filename";
        return rows;
    }

    const vector<string> raw_headers = parse_csv_line(line);
    vector<string> headers;
    headers.reserve(raw_headers.size());

    for (const string& h : raw_headers) {
        headers.push_back(normalize_header(h));
    }

    // Map local vertex indices for THIS n.
    const int vv = 2 * n + 2;
    vector<int> column(vv, -1);

    column[0] = find_header_column(headers, "a");

    for (int i = 1; i <= n; ++i) {
        column[i] = find_header_column(headers, "b" + to_string(i));
    }

    for (int j = 1; j <= n; ++j) {
        column[n + j] =
            find_header_column(headers, "c" + to_string(j));
    }

    column[2 * n + 1] =
        find_header_column(headers, "d");

    for (int v = 0; v < vv; ++v) {
        if (column[v] < 0) {
            string expected;
            if (v == 0) expected = "a";
            else if (v <= n) expected = "b" + to_string(v);
            else if (v <= 2 * n) expected = "c" + to_string(v - n);
            else expected = "d";

            ostringstream oss;
            oss << "missing normalized column '" << expected
                << "'; headers found: ";

            for (size_t i = 0; i < headers.size(); ++i) {
                if (i) oss << ", ";
                oss << headers[i];
            }

            error = oss.str();
            return rows;
        }
    }

    uint64_t physical_line = 1;

    while (getline(in, line)) {
        ++physical_line;

        if (trim_copy(line).empty()) continue;

        vector<string> fields = parse_csv_line(line);
        if (fields.size() < headers.size()) {
            // Ignore malformed physical rows; report count later through
            // the "rows read" value only for valid parseable rows.
            continue;
        }

        TrainingSolution s;
        s.n = n;
        s.m = n * n + n;
        s.lab.assign(vv, -1);

        bool ok = true;
        for (int v = 0; v < vv; ++v) {
            if (!parse_int_str(fields[column[v]], s.lab[v])) {
                ok = false;
                break;
            }
        }

        if (ok) rows.push_back(std::move(s));
    }

    return rows;
}

// -----------------------------------------------------------------------------
// Exact validation of training rows.
// -----------------------------------------------------------------------------

static bool validate_training_solution(
    const TrainingSolution& s,
    string& why)
{
    const int n = s.n;
    const int m = s.m;
    const int vv = 2 * n + 2;

    if (n < 1 || m != n * n + n) {
        why = "invalid n/m";
        return false;
    }

    if (static_cast<int>(s.lab.size()) != vv) {
        why = "wrong vertex count";
        return false;
    }

    vector<uint8_t> seen_label(m + 1, 0);

    for (int x : s.lab) {
        if (x < 0 || x > m) {
            why = "label out of range";
            return false;
        }
        if (seen_label[x]++) {
            why = "duplicate vertex label";
            return false;
        }
    }

    if (s.lab[0] != 0) {
        why = "training solution does not use a=0";
        return false;
    }

    // The CSVs are expected to use the same symmetry convention:
    // b1 < b2 < ... < bn, and bn = m.
    if (s.lab[n] != m) {
        why = "training solution does not use bn=m";
        return false;
    }

    for (int i = 1; i < n; ++i) {
        if (!(s.lab[i] < s.lab[i + 1])) {
            why = "B-layer is not strictly ordered";
            return false;
        }
    }

    const auto edges = build_edges_n(n);
    if (static_cast<int>(edges.size()) != m) {
        why = "wrong edge count";
        return false;
    }

    vector<uint8_t> seen_diff(m + 1, 0);

    for (auto [u, v] : edges) {
        const int d = abs(s.lab[u] - s.lab[v]);

        if (d < 1 || d > m) {
            why = "edge difference out of range";
            return false;
        }

        if (seen_diff[d]++) {
            why = "duplicate edge difference";
            return false;
        }
    }

    for (int d = 1; d <= m; ++d) {
        if (!seen_diff[d]) {
            why = "missing edge difference";
            return false;
        }
    }

    return true;
}

// -----------------------------------------------------------------------------
// Probability model.
//
// We learn:
//   - label density for A and D
//   - label density conditioned on B/C normalized layer rank
//   - P(edge type | normalized difference)
//
// For B/C, training n is transferred by normalized rank rather than raw
// vertex index. This is essential when moving n=3/4/5 -> n=7.
// -----------------------------------------------------------------------------

struct ProbabilityModel {
    struct VertexSample {
        double x = 0.0;
        double rank = 0.0;
        int n = 0;
    };

    // 0=A, 1=B, 2=C, 3=D
    array<vector<VertexSample>, 4> role_samples;

    // [AB/BC/CD][target diff bin 1..56]
    array<array<double, TARGET_M + 1>, 3> edge_counts{};

    uint64_t total_training_solutions = 0;

    void clear() {
        for (auto& v : role_samples) v.clear();

        for (auto& row : edge_counts) {
            row.fill(0.0);
        }

        total_training_solutions = 0;
    }

    void train(const vector<TrainingSolution>& data) {
        clear();

        for (const auto& s : data) {
            ++total_training_solutions;

            for (int v = 0; v < static_cast<int>(s.lab.size()); ++v) {
                const RolePos rp = role_pos(v, s.n);
                if (rp.role == RoleType::UNKNOWN) continue;

                const int ri = static_cast<int>(rp.role);
                const double x =
                    double(s.lab[v]) / double(s.m);

                role_samples[ri].push_back({x, rp.rank, s.n});
            }

            for (auto [u, v] : build_edges_n(s.n)) {
                const int d = abs(s.lab[u] - s.lab[v]);
                if (d < 1 || d > s.m) continue;

                const EdgeType et = edge_type_n(u, v, s.n);
                if (et == EdgeType::UNKNOWN) continue;

                const int mapped =
                    max(1, min(TARGET_M,
                               static_cast<int>(llround(
                                   double(d) / double(s.m) *
                                   double(TARGET_M)))));

                edge_counts[static_cast<int>(et)][mapped] += 1.0;
            }
        }

        // Pseudocounts keep every branch score finite.
        for (auto& row : edge_counts) {
            for (int k = 1; k <= TARGET_M; ++k) {
                row[k] += 0.25;
            }
        }
    }

    static double gaussian(double z) {
        return exp(-0.5 * z * z);
    }

    double role_label_score(RoleType role,
                            double label_x,
                            double rank,
                            bool use_rank) const
    {
        const int ri = static_cast<int>(role);
        const auto& samples = role_samples[ri];

        if (samples.empty()) return 1e-12;

        // Slightly broad kernels because training sets are small.
        constexpr double hx = 0.065;
        constexpr double hr = 0.25;

        double total = 0.0;
        double denom = 0.0;

        for (const auto& p : samples) {
            const double dx = (label_x - p.x) / hx;
            double w = gaussian(dx);

            if (use_rank) {
                const double dr = (rank - p.rank) / hr;
                w *= gaussian(dr);
            }

            total += w;
            denom += 1.0;
        }

        return total / max(denom, 1.0) + 1e-12;
    }

    double vertex_score_target(int target_v, int label) const {
        const double x =
            double(label) / double(TARGET_M);

        if (target_v == A) {
            return role_label_score(RoleType::A, x, 0.0, false);
        }

        if (target_v == D) {
            return role_label_score(RoleType::D, x, 0.0, false);
        }

        if (target_v >= B0 && target_v <= B0 + TARGET_N - 1) {
            const double rank =
                (TARGET_N <= 1)
                    ? 0.0
                    : double(target_v - B0) /
                          double(TARGET_N - 1);

            return role_label_score(RoleType::B, x, rank, true);
        }

        if (target_v >= C0 && target_v <= C0 + TARGET_N - 1) {
            const double rank =
                (TARGET_N <= 1)
                    ? 0.0
                    : double(target_v - C0) /
                          double(TARGET_N - 1);

            return role_label_score(RoleType::C, x, rank, true);
        }

        return 1e-12;
    }

    double edge_type_score(EdgeType type, int diff) const {
        const int t = static_cast<int>(type);
        if (t < 0 || t > 2 || diff < 1 || diff > TARGET_M) {
            return 1e-12;
        }

        // Smoothed conditional count around this target difference.
        double type_mass = 0.0;
        double all_mass = 0.0;

        constexpr double sigma = 1.5;

        for (int k = 1; k <= TARGET_M; ++k) {
            const double z = double(k - diff) / sigma;
            const double w = gaussian(z);

            type_mass += w * edge_counts[t][k];

            for (int q = 0; q < 3; ++q) {
                all_mass += w * edge_counts[q][k];
            }
        }

        return (type_mass + 0.1) / (all_mass + 0.3);
    }

    double candidate_score(int u,
                           int v,
                           int low,
                           int high,
                           EdgeType et) const
    {
        const double su =
            vertex_score_target(u, low);
        const double sv =
            vertex_score_target(v, high);
        const double se =
            edge_type_score(et, high - low);

        return max(1e-300, su * sv * se);
    }
};

// -----------------------------------------------------------------------------
// Search structures
// -----------------------------------------------------------------------------

struct UndoAssignment {
    int vertex = -1;
    int label = -1;
    uint64_t added_diff_mask = 0;
};

struct Candidate {
    int u = -1;
    int v = -1;
    int low = -1;
    int high = -1;
    double score = -numeric_limits<double>::infinity();
    int assigned_endpoints = 0;
    int new_vertices = 0;
};

struct RootScenario {
    // -1 = b6=55
    // 0..5 = c_(scenario+1)=1
    int id = -1;

    string name() const {
        if (id < 0) return "b6=55";
        return "c" + to_string(id + 1) + "=1";
    }
};

// -----------------------------------------------------------------------------
// Solver
// -----------------------------------------------------------------------------

class WavefrontSolver {
public:
    WavefrontSolver(const ProbabilityModel& model,
                    const Options& options,
                    RootScenario scenario)
        : model_(model),
          opt_(options),
          scenario_(scenario),
          rng_(options.seed ^
               (0x9e3779b97f4a7c15ULL *
                uint64_t(scenario.id + 7))),
          edges_(build_target_edges())
    {
        adj_.assign(TARGET_V, {});

        for (auto [u, v] : edges_) {
            adj_[u].push_back(v);
            adj_[v].push_back(u);
        }

        lab_.assign(TARGET_V, -1);
        owner_.assign(TARGET_M + 1, -1);

        // Precompute target edge types.
        edge_types_.reserve(edges_.size());
        for (auto [u, v] : edges_) {
            edge_types_.push_back(
                edge_type_target(u, v));
        }
    }

    vector<int> solve() {
        if (!initialize_root()) {
            ++g_prunes;
            return {};
        }

        if (!forward_check(TARGET_M)) {
            ++g_prunes;
            return {};
        }

        // At this point diff 55 is already covered by the scenario.
        // Search remaining highest uncovered differences.
        if (dfs()) return lab_;

        return {};
    }

private:
    const ProbabilityModel& model_;
    const Options& opt_;
    RootScenario scenario_;
    mt19937_64 rng_;

    vector<pair<int,int>> edges_;
    vector<vector<int>> adj_;
    vector<EdgeType> edge_types_;

    vector<int> lab_;
    vector<int> owner_;

    uint64_t used_labels_ = 0;
    uint64_t used_diffs_ = 0;

    int assigned_vertices_ = 0;
    int covered_diffs_ = 0;

    static EdgeType edge_type_target(int u, int v) {
        return edge_type_n(u, v, TARGET_N);
    }

    static bool bit_is_set(uint64_t mask, int bit) {
        return ((mask >> bit) & 1ULL) != 0;
    }

    bool label_used(int x) const {
        return ((used_labels_ >> x) & 1ULL) != 0;
    }

    bool diff_used(int d) const {
        return ((used_diffs_ >> (d - 1)) & 1ULL) != 0;
    }

    void note_progress() {
        const int ba = assigned_vertices_;
        const int bd = covered_diffs_;

        int olda = g_best_assigned.load(memory_order_relaxed);
        while (ba > olda &&
               !g_best_assigned.compare_exchange_weak(
                   olda, ba,
                   memory_order_relaxed)) {}

        int oldd = g_best_diffs.load(memory_order_relaxed);
        while (bd > oldd &&
               !g_best_diffs.compare_exchange_weak(
                   oldd, bd,
                   memory_order_relaxed)) {}

        const int next = next_difference();
        int oldk = g_best_difference.load(memory_order_relaxed);
        while (next < oldk &&
               !g_best_difference.compare_exchange_weak(
                   oldk, next,
                   memory_order_relaxed)) {}
    }

    bool b_order_feasible() const {
        // Exact inequalities for assigned neighbors.
        for (int i = 0; i < TARGET_N - 1; ++i) {
            const int b1 = B0 + i;
            const int b2 = B0 + i + 1;

            if (lab_[b1] != -1 &&
                lab_[b2] != -1 &&
                lab_[b1] >= lab_[b2]) {
                return false;
            }
        }

        // Slot feasibility between assigned B labels.
        int previous_label = -1;
        int missing_before = 0;

        for (int i = 0; i < TARGET_N; ++i) {
            const int b = B0 + i;

            if (lab_[b] == -1) {
                ++missing_before;
                continue;
            }

            const int current = lab_[b];

            if (previous_label >= 0) {
                const int slots =
                    current - previous_label - 1;
                if (slots < missing_before) return false;
            } else {
                // Earlier B's must be in labels 1..current-1 because 0 is
                // occupied by a.
                const int slots = current - 1;
                if (slots < missing_before) return false;
            }

            previous_label = current;
            missing_before = 0;
        }

        // Remaining B's must fit before label 56 (=b7 once assigned).
        if (previous_label >= 0 &&
            missing_before > 0) {
            const int upper =
                (lab_[B0 + TARGET_N - 1] == -1)
                    ? TARGET_M
                    : lab_[B0 + TARGET_N - 1];

            const int slots =
                upper - previous_label - 1;

            if (slots < missing_before) return false;
        }

        return true;
    }

    bool can_assign(int v, int label) const {
        if (v < 0 || v >= TARGET_V) return false;
        if (label < 0 || label > TARGET_M) return false;

        if (lab_[v] != -1) {
            return lab_[v] == label;
        }

        if (label_used(label)) return false;

        // Exact B ordering.
        if (v >= B0 && v <= B0 + TARGET_N - 1) {
            const int i = v - B0;

            if (i > 0 &&
                lab_[B0 + i - 1] != -1 &&
                !(lab_[B0 + i - 1] < label)) {
                return false;
            }

            if (i + 1 < TARGET_N &&
                lab_[B0 + i + 1] != -1 &&
                !(label < lab_[B0 + i + 1])) {
                return false;
            }
        }

        // Exact difference constraints against already-assigned neighbors.
        for (int nb : adj_[v]) {
            if (lab_[nb] == -1) continue;

            const int d = abs(label - lab_[nb]);
            if (d < 1 || d > TARGET_M) return false;

            if (diff_used(d)) return false;
        }

        return true;
    }

    bool assign_vertex(int v,
                       int label,
                       UndoAssignment& undo)
    {
        if (!can_assign(v, label)) return false;

        undo = {};
        undo.vertex = v;
        undo.label = label;
        undo.added_diff_mask = 0;

        lab_[v] = label;
        owner_[label] = v;
        used_labels_ |= (1ULL << label);
        ++assigned_vertices_;

        // Create all newly covered differences to assigned neighbors.
        for (int nb : adj_[v]) {
            if (lab_[nb] == -1) continue;

            const int d = abs(label - lab_[nb]);

            // can_assign already checked this before mutation; keep a
            // defensive assertion-like runtime check.
            if (d < 1 || d > TARGET_M ||
                diff_used(d)) {
                undo_vertex(undo);
                return false;
            }

            const uint64_t bit =
                (1ULL << (d - 1));

            undo.added_diff_mask |= bit;
            used_diffs_ |= bit;
            ++covered_diffs_;
        }

        note_progress();

        if (!b_order_feasible()) {
            undo_vertex(undo);
            return false;
        }

        return true;
    }

    void undo_vertex(const UndoAssignment& undo) {
        if (undo.vertex < 0) return;

        uint64_t mask = undo.added_diff_mask;
        while (mask) {
            const int bit =
                __builtin_ctzll(mask);
            mask &= mask - 1ULL;

            used_diffs_ &= ~(1ULL << bit);
            --covered_diffs_;
        }

        if (lab_[undo.vertex] == undo.label) {
            lab_[undo.vertex] = -1;
            owner_[undo.label] = -1;
            used_labels_ &= ~(1ULL << undo.label);
            --assigned_vertices_;
        }
    }

    bool initialize_root() {
        fill(lab_.begin(), lab_.end(), -1);
        fill(owner_.begin(), owner_.end(), -1);

        used_labels_ = 0;
        used_diffs_ = 0;
        assigned_vertices_ = 0;
        covered_diffs_ = 0;

        UndoAssignment undo;

        if (!assign_vertex(A, 0, undo)) return false;
        if (!assign_vertex(B0 + TARGET_N - 1,
                           TARGET_M,
                           undo)) {
            return false;
        }

        // Difference 56 is already covered by a-b7.

        // Difference 55 complete root split:
        //   b6=55  OR  c_j=1 for j=1..6.
        if (scenario_.id < 0) {
            if (!assign_vertex(B0 + TARGET_N - 2,
                               TARGET_M - 1,
                               undo)) {
                return false;
            }
        } else {
            const int c = C0 + scenario_.id;
            if (!assign_vertex(c, 1, undo)) {
                return false;
            }
        }

        // Must have 55 covered now.
        if (!diff_used(55)) return false;

        return true;
    }

    int next_difference() const {
        for (int d = TARGET_M; d >= 1; --d) {
            if (!diff_used(d)) return d;
        }
        return 0;
    }

    // Check whether an unassigned label endpoint can be created on a
    // particular vertex for a proposed edge/difference pair.
    bool pair_endpoint_possible(int v, int label) const {
        return can_assign(v, label);
    }

    // More powerful forward test than merely checking that some raw candidate
    // exists:
    //   for the next few uncovered differences, find at least one edge and
    //   label pair whose assignments are mutually feasible.
    //
    // We do NOT mutate the state here.
    bool has_candidate_for_difference(int d) {
        ++g_forward_checks;

        for (size_t ei = 0; ei < edges_.size(); ++ei) {
            const int u0 = edges_[ei].first;
            const int v0 = edges_[ei].second;

            for (int low = 0;
                 low + d <= TARGET_M;
                 ++low) {

                const int high = low + d;

                // Orientation u=low, v=high.
                if (candidate_pair_compatible(
                        u0, v0, low, high)) {
                    return true;
                }

                // Orientation u=high, v=low.
                if (candidate_pair_compatible(
                        v0, u0, low, high)) {
                    return true;
                }
            }
        }

        return false;
    }

    bool candidate_pair_compatible(
        int u,
        int v,
        int low,
        int high) const
    {
        if (u == v) return false;

        if (lab_[u] != -1 &&
            lab_[u] != low) {
            return false;
        }

        if (lab_[v] != -1 &&
            lab_[v] != high) {
            return false;
        }

        // If already assigned, the edge must still represent this difference.
        if (lab_[u] != -1 &&
            lab_[v] != -1) {
            return abs(lab_[u] - lab_[v]) == high - low;
        }

        // If unassigned, both endpoint assignments must be legal independently.
        // Important: when both are unassigned, their mutual edge difference is
        // exactly d and is not currently in used_diffs because d is uncovered.
        if (lab_[u] == -1 &&
            !pair_endpoint_possible(u, low)) {
            return false;
        }

        if (lab_[v] == -1 &&
            !pair_endpoint_possible(v, high)) {
            return false;
        }

        return true;
    }

    bool forward_check(int current_difference) {
        if (!b_order_feasible()) return false;

        // If no vertices remain but differences do, impossible.
        if (assigned_vertices_ == TARGET_V &&
            covered_diffs_ != TARGET_M) {
            return false;
        }

        // If all differences are covered, all vertices must also be assigned.
        if (covered_diffs_ == TARGET_M) {
            return assigned_vertices_ == TARGET_V;
        }

        // Check the next few highest uncovered differences.
        int checked = 0;

        for (int d = current_difference - 1;
             d >= 1 &&
             checked < opt_.forward_difference_count;
             --d) {

            if (diff_used(d)) continue;

            if (!has_candidate_for_difference(d)) {
                ++g_prunes;
                return false;
            }

            ++checked;
        }

        return true;
    }

    void score_and_sort(vector<Candidate>& candidates)
    {
        for (auto& c : candidates) {
            const EdgeType et =
                edge_type_target(c.u, c.v);

            const double p =
                model_.candidate_score(
                    c.u, c.v,
                    c.low, c.high,
                    et);

            c.score = log(p);

            // Strong exact-search heuristic:
            // candidates touching existing assignments advance the wavefront.
            c.assigned_endpoints =
                (lab_[c.u] != -1 ? 1 : 0) +
                (lab_[c.v] != -1 ? 1 : 0);

            c.new_vertices =
                (lab_[c.u] == -1 ? 1 : 0) +
                (lab_[c.v] == -1 ? 1 : 0);

            c.score += 2.0 *
                        double(c.assigned_endpoints);

            // Prefer candidates which create fewer new vertices once all else
            // is equal; this often strengthens propagation.
            c.score -= 0.20 *
                       double(c.new_vertices);

            // Prefer B-layer propagation modestly, because B-ordering is
            // structurally restrictive.
            if (c.u >= B0 &&
                c.u < B0 + TARGET_N) {
                c.score += 0.10;
            }
            if (c.v >= B0 &&
                c.v < B0 + TARGET_N) {
                c.score += 0.10;
            }

            // Prefer candidates using labels close to already occupied
            // high/low wavefront positions.
            if (label_used(c.low)) c.score += 0.5;
            if (label_used(c.high)) c.score += 0.5;

            if (opt_.randomize_ties) {
                uniform_real_distribution<double> jitter(
                    0.0, 1e-7);
                c.score += jitter(rng_);
            }
        }

        stable_sort(
            candidates.begin(),
            candidates.end(),
            [](const Candidate& a,
               const Candidate& b) {
                if (a.score != b.score)
                    return a.score > b.score;

                if (a.assigned_endpoints !=
                    b.assigned_endpoints) {
                    return a.assigned_endpoints >
                           b.assigned_endpoints;
                }

                if (a.new_vertices != b.new_vertices) {
                    return a.new_vertices <
                           b.new_vertices;
                }

                if (a.low != b.low)
                    return a.low < b.low;

                if (a.u != b.u)
                    return a.u < b.u;

                return a.v < b.v;
            });
    }

    vector<Candidate> generate_candidates(int d) {
        vector<Candidate> candidates;

        // At most 56 label pairs * 70 graph edges * 2 directions.
        candidates.reserve(
            edges_.size() *
            static_cast<size_t>(TARGET_M + 1) *
            2);

        for (size_t ei = 0;
             ei < edges_.size();
             ++ei) {

            const int u0 = edges_[ei].first;
            const int v0 = edges_[ei].second;
            for (int low = 0;
                 low + d <= TARGET_M;
                 ++low) {

                const int high = low + d;

                if (candidate_pair_compatible(
                        u0, v0, low, high)) {
                    candidates.push_back(
                        {u0, v0, low, high,
                         -numeric_limits<double>::infinity(),
                         0, 0});
                }

                if (candidate_pair_compatible(
                        v0, u0, low, high)) {
                    candidates.push_back(
                        {v0, u0, low, high,
                         -numeric_limits<double>::infinity(),
                         0, 0});
                }
            }
        }

        score_and_sort(candidates);

        if (opt_.max_candidates_per_difference > 0 &&
            candidates.size() >
                opt_.max_candidates_per_difference) {

            candidates.resize(
                opt_.max_candidates_per_difference);
        }

        return candidates;
    }

    bool apply_candidate(
        const Candidate& c,
        vector<UndoAssignment>& undos)
    {
        undos.clear();

        ++g_candidates;

        // If both are already assigned, this candidate merely certifies the
        // current difference. It should normally not occur for an uncovered d,
        // because then the difference would already have been covered.
        if (lab_[c.u] != -1 &&
            lab_[c.v] != -1) {
            return abs(lab_[c.u] - lab_[c.v]) ==
                   c.high - c.low;
        }

        UndoAssignment undo1;

        if (lab_[c.u] == -1) {
            if (!assign_vertex(
                    c.u, c.low, undo1)) {
                return false;
            }
            undos.push_back(undo1);
        } else if (lab_[c.u] != c.low) {
            return false;
        }

        UndoAssignment undo2;

        if (lab_[c.v] == -1) {
            if (!assign_vertex(
                    c.v, c.high, undo2)) {
                rollback(undos);
                return false;
            }
            undos.push_back(undo2);
        } else if (lab_[c.v] != c.high) {
            rollback(undos);
            return false;
        }

        // Exact realization of current wavefront difference.
        if (abs(lab_[c.u] - lab_[c.v]) !=
            c.high - c.low) {
            rollback(undos);
            return false;
        }

        if (!diff_used(c.high - c.low)) {
            rollback(undos);
            return false;
        }

        return true;
    }

    void rollback(vector<UndoAssignment>& undos) {
        for (auto it = undos.rbegin();
             it != undos.rend();
             ++it) {
            undo_vertex(*it);
        }
        undos.clear();
    }

    bool final_verify() const {
        if (lab_[A] != 0) return false;
        if (lab_[B0 + TARGET_N - 1] != TARGET_M) {
            return false;
        }

        if (!b_order_feasible()) return false;

        uint64_t labels = 0;

        for (int v = 0; v < TARGET_V; ++v) {
            const int x = lab_[v];

            if (x < 0 || x > TARGET_M)
                return false;

            if ((labels >> x) & 1ULL)
                return false;

            labels |= (1ULL << x);
        }

        uint64_t diffs = 0;

        for (auto [u, v] : edges_) {
            const int d =
                abs(lab_[u] - lab_[v]);

            if (d < 1 || d > TARGET_M)
                return false;

            if ((diffs >> (d - 1)) & 1ULL)
                return false;

            diffs |= (1ULL << (d - 1));
        }

        return diffs == DIFF_MASK;
    }

    bool dfs() {
        if (g_stop.load(memory_order_relaxed))
            return false;

        ++local_nodes_;
        ++g_nodes;

        if ((local_nodes_ & 0xFFFULL) == 0) {
            note_progress();

            if (opt_.time_limit_seconds > 0.0) {
                const double elapsed =
                    chrono::duration<double>(
                        chrono::steady_clock::now() -
                        g_start_time).count();

                if (elapsed >=
                    opt_.time_limit_seconds) {
                    g_stop.store(true,
                                 memory_order_relaxed);
                    return false;
                }
            }
        }

        const int d = next_difference();

        if (d == 0) {
            if (assigned_vertices_ == TARGET_V &&
                final_verify()) {

                g_solutions.fetch_add(
                    1, memory_order_relaxed);

                g_stop.store(
                    true,
                    memory_order_relaxed);

                return true;
            }

            ++g_prunes;
            return false;
        }

        auto candidates =
            generate_candidates(d);

        if (candidates.empty()) {
            ++g_prunes;
            return false;
        }

        if (opt_.verbose_candidates) {
            lock_guard<mutex> lock(
                g_output_mutex);

            cerr << "[scenario " << scenario_.name()
                 << "] d=" << d
                 << " candidates="
                 << candidates.size() << '\n';
        }

        for (const auto& c : candidates) {
            if (g_stop.load(memory_order_relaxed))
                return false;

            vector<UndoAssignment> undos;

            if (!apply_candidate(c, undos))
                continue;

            // The current difference d must be covered after applying.
            if (!diff_used(d)) {
                rollback(undos);
                continue;
            }

            if (forward_check(d) &&
                dfs()) {
                return true;
            }

            rollback(undos);
        }

        ++g_prunes;
        return false;
    }

private:
    uint64_t local_nodes_ = 0;
};

// -----------------------------------------------------------------------------
// Human-readable solution output.
// -----------------------------------------------------------------------------

static string vertex_name(int v) {
    if (v == A) return "a";
    if (v == D) return "d";

    if (v >= B0 &&
        v < B0 + TARGET_N) {
        return "b" + to_string(v - B0 + 1);
    }

    if (v >= C0 &&
        v < C0 + TARGET_N) {
        return "c" + to_string(v - C0 + 1);
    }

    return "?";
}

static bool independent_verify_target(
    const vector<int>& lab)
{
    if (static_cast<int>(lab.size()) != TARGET_V)
        return false;

    if (lab[A] != 0) return false;
    if (lab[B0 + TARGET_N - 1] != TARGET_M)
        return false;

    for (int i = 0; i < TARGET_N - 1; ++i) {
        if (!(lab[B0 + i] <
              lab[B0 + i + 1])) {
            return false;
        }
    }

    vector<uint8_t> labels(
        TARGET_M + 1, 0);

    for (int x : lab) {
        if (x < 0 || x > TARGET_M)
            return false;

        if (labels[x]++)
            return false;
    }

    const auto edges =
        build_target_edges();

    if (static_cast<int>(edges.size()) !=
        TARGET_M) {
        return false;
    }

    vector<uint8_t> diffs(
        TARGET_M + 1, 0);

    for (auto [u, v] : edges) {
        const int d =
            abs(lab[u] - lab[v]);

        if (d < 1 || d > TARGET_M)
            return false;

        if (diffs[d]++)
            return false;
    }

    for (int d = 1; d <= TARGET_M; ++d) {
        if (!diffs[d]) return false;
    }

    return true;
}

static void save_solution(
    const vector<int>& lab,
    const RootScenario& scenario,
    double elapsed_seconds)
{
    lock_guard<mutex> lock(g_output_mutex);

    cout << "\n============================================================\n";
    cout << "GRACEFUL LABELING FOUND FOR CROWN P(7)\n";
    cout << "============================================================\n";
    cout << "Root scenario: "
         << scenario.name() << '\n';
    cout << "Time: "
         << fixed << setprecision(2)
         << elapsed_seconds / 60.0
         << " minutes\n\n";

    cout << "Vertex labels:\n";
    cout << "  a  = " << lab[A] << '\n';

    for (int i = 0; i < TARGET_N; ++i)
        cout << "  b" << i + 1
             << " = " << lab[B0 + i]
             << '\n';

    for (int i = 0; i < TARGET_N; ++i)
        cout << "  c" << i + 1
             << " = " << lab[C0 + i]
             << '\n';

    cout << "  d  = " << lab[D] << "\n\n";

    auto edges = build_target_edges();

    vector<tuple<int,string>> rows;
    rows.reserve(edges.size());

    for (auto [u, v] : edges) {
        const int d =
            abs(lab[u] - lab[v]);

        rows.emplace_back(
            d,
            vertex_name(u) + "-" +
            vertex_name(v));
    }

    sort(rows.begin(), rows.end());

    cout << "Edge differences:\n";
    for (const auto& [d, e] : rows) {
        cout << "  "
             << setw(2) << d
             << " : " << e << '\n';
    }

    ofstream out(
        "solutions_n7.txt",
        ios::app);

    if (out) {
        out << "============================================================\n";
        out << "Graceful Labeling P(7)\n";
        out << "Root scenario: "
            << scenario.name() << '\n';
        out << "Time: "
            << fixed << setprecision(2)
            << elapsed_seconds / 60.0
            << " minutes\n";
        out << "Vertex labels:\n";
        out << "a  = " << lab[A] << '\n';

        for (int i = 0; i < TARGET_N; ++i)
            out << "b" << i + 1
                << " = " << lab[B0 + i] << '\n';

        for (int i = 0; i < TARGET_N; ++i)
            out << "c" << i + 1
                << " = " << lab[C0 + i] << '\n';

        out << "d  = " << lab[D] << '\n';
        out << "Verification: PASSED\n";
        out << "============================================================\n\n";
    }
}

// -----------------------------------------------------------------------------
// Reporter
// -----------------------------------------------------------------------------

static void reporter_thread() {
    auto last_report =
        chrono::steady_clock::now();

    while (!g_stop.load(memory_order_relaxed)) {
        this_thread::sleep_for(
            chrono::seconds(1));

        if (g_stop.load(memory_order_relaxed))
            break;

        const auto now =
            chrono::steady_clock::now();

        if (chrono::duration_cast<
                chrono::seconds>(
                now - last_report).count() < 30) {
            continue;
        }

        last_report = now;

        const double elapsed =
            chrono::duration<double>(
                now - g_start_time).count();

        const uint64_t nodes =
            g_nodes.load(memory_order_relaxed);

        const uint64_t candidates =
            g_candidates.load(memory_order_relaxed);

        const uint64_t prunes =
            g_prunes.load(memory_order_relaxed);

        const uint64_t fchecks =
            g_forward_checks.load(
                memory_order_relaxed);

        const int ba =
            g_best_assigned.load(
                memory_order_relaxed);

        const int bd =
            g_best_diffs.load(
                memory_order_relaxed);

        const int bk =
            g_best_difference.load(
                memory_order_relaxed);

        lock_guard<mutex> lock(
            g_output_mutex);

        cerr << "[30s report] "
             << "time=" << fixed
             << setprecision(1)
             << elapsed / 60.0
             << " min"
             << " | nodes=" << nodes
             << " | candidates=" << candidates
             << " | prunes=" << prunes
             << " | forward=" << fchecks
             << " | best vertices="
             << ba << "/" << TARGET_V
             << " | best differences="
             << bd << "/" << TARGET_M
             << " | highest remaining diff="
             << bk
             << " | active threads="
             << g_active_threads.load(
                    memory_order_relaxed)
             << '\n';
    }
}

// -----------------------------------------------------------------------------
// CLI
// -----------------------------------------------------------------------------

static Options parse_options(
    int argc,
    char** argv)
{
    Options o;

    const char* home = getenv("HOME");

    if (home) {
        o.data_dir =
            fs::path(home) /
            "C:/0Me/IUST/Graceful/Graceful/crown/enumeration/probability_used" /
            "graceful_analysis";
    } else {
        o.data_dir =
            "graceful_analysis";
    }

    for (int i = 1; i < argc; ++i) {
        const string arg = argv[i];

        auto need = [&](const string& option)
            -> string {
            if (i + 1 >= argc) {
                throw runtime_error(
                    "missing value after " +
                    option);
            }

            return argv[++i];
        };

        if (arg == "--data-dir") {
            o.data_dir = need(arg);
        } else if (arg == "--threads") {
            o.threads =
                max(1, stoi(need(arg)));
        } else if (arg == "--seed") {
            o.seed =
                stoull(need(arg));
        } else if (arg == "--time") {
            o.time_limit_seconds =
                stod(need(arg));
        } else if (arg == "--forward") {
            o.forward_difference_count =
                max(0, stoi(need(arg)));
        } else if (arg == "--max-candidates") {
            o.max_candidates_per_difference =
                stoull(need(arg));
        } else if (arg == "--no-random-ties") {
            o.randomize_ties = false;
        } else if (arg == "--verbose-candidates") {
            o.verbose_candidates = true;
        } else if (arg == "--help") {
            cout
                << "Usage: ./n7_probability_wavefront [options]\n\n"
                << "  --data-dir PATH       training CSV directory\n"
                << "  --threads N           worker threads (default 7)\n"
                << "  --seed N              base RNG seed\n"
                << "  --time SECONDS        time limit; 0=unlimited\n"
                << "  --forward N           next differences checked (default 6)\n"
                << "  --max-candidates N    cap candidates per difference; 0=unlimited\n"
                << "  --no-random-ties      deterministic tie ordering\n"
                << "  --verbose-candidates  print candidate counts\n";
            exit(EXIT_SUCCESS);
        } else {
            throw runtime_error(
                "unknown option: " + arg);
        }
    }

    if (o.seed == 0) {
        o.seed =
            chrono::high_resolution_clock::now()
                .time_since_epoch()
                .count();
    }

    return o;
}

// -----------------------------------------------------------------------------
// Main
// -----------------------------------------------------------------------------

int main(int argc, char** argv) {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    Options opt;

    try {
        opt = parse_options(argc, argv);
    } catch (const exception& e) {
        cerr << "[ERROR] "
             << e.what() << '\n';
        return EXIT_FAILURE;
    }

    cout
        << "============================================================\n"
        << " Hybrid Probability + Wavefront Solver - Crown Graph P(7)\n"
        << " CSV-trained ranking + exact difference-first search\n"
        << " a=0, b7=56, b1<b2<...<b7\n"
        << "============================================================\n\n";

    cout << "CSV directory: "
         << opt.data_dir << '\n';

    if (!fs::exists(opt.data_dir) ||
        !fs::is_directory(opt.data_dir)) {

        cerr
            << "[ERROR] Training directory does not exist: "
            << opt.data_dir << '\n';

        return EXIT_FAILURE;
    }

    // -------------------------------------------------------------------------
    // Load and validate n=3,4,5 CSVs.
    // -------------------------------------------------------------------------

    vector<TrainingSolution> all_training;

    for (int n : {3, 4, 5}) {
        const fs::path file =
            opt.data_dir /
            ("solutions_n" +
             to_string(n) +
             "_labels.csv");

        if (!fs::exists(file)) {
            cerr
                << "[ERROR] Missing training CSV: "
                << file << '\n';
            return EXIT_FAILURE;
        }

        string error;
        const auto rows =
            read_training_csv(file, error);

        if (rows.empty()) {
            cerr
                << "[ERROR] Could not parse "
                << file << ": "
                << error << '\n';
            return EXIT_FAILURE;
        }

        size_t valid = 0;
        string first_invalid_reason;

        for (const auto& s : rows) {
            string why;

            if (validate_training_solution(
                    s, why)) {

                all_training.push_back(s);
                ++valid;

            } else if (first_invalid_reason.empty()) {
                first_invalid_reason = why;
            }
        }

        cout
            << "Training n=" << n
            << ": parsed=" << rows.size()
            << ", valid graceful="
            << valid << '\n';

        if (valid == 0) {
            cerr
                << "[ERROR] No valid graceful rows found in "
                << file << '\n';

            if (!first_invalid_reason.empty()) {
                cerr
                    << "First validation reason: "
                    << first_invalid_reason << '\n';
            }

            return EXIT_FAILURE;
        }
    }

    cout
        << "Total valid training solutions: "
        << all_training.size() << '\n';

    // -------------------------------------------------------------------------
    // Train empirical model.
    // -------------------------------------------------------------------------

    ProbabilityModel model;
    model.train(all_training);

    cout
        << "Probability model trained.\n"
        << "  A/D label KDE: ON\n"
        << "  B/C normalized-rank KDE: ON\n"
        << "  P(edge type | difference): ON\n"
        << "  Probabilities are ordering-only: YES\n\n";

    // -------------------------------------------------------------------------
    // Root scenarios: COMPLETE split for difference 55.
    //
    //   -1 -> b6=55
    //    0 -> c1=1
    //    1 -> c2=1
    //    ...
    //    5 -> c6=1
    //
    // c7=1 is NOT included because b7-c7 is not an edge.
    // -------------------------------------------------------------------------

    vector<RootScenario> scenarios;
    scenarios.push_back({-1});

    for (int j = 0; j < TARGET_N - 1; ++j) {
        scenarios.push_back({j});
    }

    cout
        << "Root scenarios for difference 55: "
        << scenarios.size() << "\n";

    for (const auto& s : scenarios) {
        cout << "  " << s.name() << '\n';
    }

    cout << '\n';

    // -------------------------------------------------------------------------
    // Shared stop/time.
    // -------------------------------------------------------------------------

    g_stop.store(false, memory_order_relaxed);
    g_nodes.store(0, memory_order_relaxed);
    g_candidates.store(0, memory_order_relaxed);
    g_prunes.store(0, memory_order_relaxed);
    g_forward_checks.store(0,
                           memory_order_relaxed);
    g_solutions.store(0,
                      memory_order_relaxed);
    g_active_threads.store(0,
                           memory_order_relaxed);
    g_best_assigned.store(0,
                          memory_order_relaxed);
    g_best_diffs.store(0,
                       memory_order_relaxed);
    g_best_difference.store(
        TARGET_M + 1,
        memory_order_relaxed);

    g_start_time =
        chrono::steady_clock::now();

    thread reporter(reporter_thread);

    vector<vector<int>> answers(
        scenarios.size());

    atomic<size_t> next_scenario{0};

    const int worker_count =
        min<int>(
            max(1, opt.threads),
            static_cast<int>(
                scenarios.size()));

    vector<thread> workers;
    workers.reserve(worker_count);

    auto worker_function = [&]() {
        g_active_threads.fetch_add(
            1,
            memory_order_relaxed);

        while (!g_stop.load(
                   memory_order_relaxed)) {

            const size_t idx =
                next_scenario.fetch_add(
                    1,
                    memory_order_relaxed);

            if (idx >= scenarios.size())
                break;

            Options local = opt;
            local.seed =
                opt.seed ^
                (0xD1B54A32D192ED03ULL *
                 uint64_t(idx + 1));

            WavefrontSolver solver(
                model,
                local,
                scenarios[idx]);

            {
                lock_guard<mutex> lock(
                    g_output_mutex);

                cout
                    << "[START] "
                    << scenarios[idx].name()
                    << '\n';
            }

            const vector<int> answer =
                solver.solve();

            if (!answer.empty()) {
                answers[idx] = answer;

                g_stop.store(
                    true,
                    memory_order_relaxed);

                {
                    lock_guard<mutex> lock(
                        g_output_mutex);

                    cout
                        << "[FOUND] "
                        << scenarios[idx].name()
                        << '\n';
                }

                break;
            }

            {
                lock_guard<mutex> lock(
                    g_output_mutex);

                if (!g_stop.load(
                        memory_order_relaxed)) {
                    cout
                        << "[DONE] "
                        << scenarios[idx].name()
                        << " -- exhausted.\n";
                }
            }
        }

        g_active_threads.fetch_sub(
            1,
            memory_order_relaxed);
    };

    for (int i = 0;
         i < worker_count;
         ++i) {
        workers.emplace_back(
            worker_function);
    }

    for (auto& t : workers) {
        t.join();
    }

    g_stop.store(true,
                 memory_order_relaxed);

    if (reporter.joinable())
        reporter.join();

    const double elapsed =
        chrono::duration<double>(
            chrono::steady_clock::now() -
            g_start_time).count();

    // -------------------------------------------------------------------------
    // Find answer and independently verify from scratch.
    // -------------------------------------------------------------------------

    vector<int> answer;
    RootScenario answer_scenario;

    for (size_t i = 0;
         i < answers.size();
         ++i) {
        if (!answers[i].empty()) {
            answer = answers[i];
            answer_scenario = scenarios[i];
            break;
        }
    }

    cout
        << "\n============================================================\n"
        << "Search summary\n"
        << "============================================================\n"
        << "Elapsed: "
        << fixed << setprecision(2)
        << elapsed / 60.0
        << " minutes\n"
        << "Nodes: "
        << g_nodes.load()
        << '\n'
        << "Candidates: "
        << g_candidates.load()
        << '\n'
        << "Prunes: "
        << g_prunes.load()
        << '\n'
        << "Forward checks: "
        << g_forward_checks.load()
        << '\n'
        << "Best assigned vertices: "
        << g_best_assigned.load()
        << "/" << TARGET_V
        << '\n'
        << "Best covered differences: "
        << g_best_diffs.load()
        << "/" << TARGET_M
        << '\n'
        << "============================================================\n";

    if (!answer.empty()) {
        if (!independent_verify_target(answer)) {
            cerr
                << "[INTERNAL ERROR] Search returned an invalid "
                   "labeling. It will NOT be reported as a solution.\n";
            return EXIT_FAILURE;
        }

        save_solution(
            answer,
            answer_scenario,
            elapsed);

        cout
            << "\nVERIFICATION: PASSED\n";

        return EXIT_SUCCESS;
    }

    if (opt.time_limit_seconds > 0.0 &&
        elapsed >= opt.time_limit_seconds) {

        cout
            << "Time limit reached before a solution was found.\n";

    } else {

        cout
            << "All 7 root scenarios were exhausted "
               "without a graceful labeling.\n";
    }

    return EXIT_SUCCESS;
}
