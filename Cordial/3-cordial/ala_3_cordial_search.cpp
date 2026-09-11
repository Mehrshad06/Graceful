#include <algorithm>
#include <array>
#include <atomic>
#include <bitset>
#include <cstdint>
#include <fstream>
#include <functional>
#include <iomanip>
#include <iostream>
#include <limits>
#include <mutex>
#include <numeric>
#include <sstream>
#include <stdexcept>
#include <string>
#include <thread>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

using namespace std;

// ============================================================================
// Ala(m,G,k): exhaustive search for Z_3-cordial labelings.
//
// CAP is 8 by default. For internal testing the source may be compiled with
// -DALA_CAP=3, etc.; the distributed/default program is CAP=8.
//
// Definition:
//   f : V -> Z_3 = {0,1,2}
//   f*(uv) = f(u)+f(v) (mod 3)
//   all 3 vertex-label classes differ by at most 1
//   all 3 edge-label classes differ by at most 1
//
// Ala(m,G,k):
//   |A|=m, |B|=|C|=n, |D|=k
//   G is t-regular bipartite on B,C
//   A is complete to B
//   D is complete to C
//
// Restrictions used from the paper:
//   1 <= m,k,n,t <= CAP
//   m <= k
//   t < n
//
// Correctness / performance design:
//   1. Bipartite isomorphism is SIDE-PRESERVING. B and C are never swapped.
//   2. t > n/2 is obtained by complementing an already enumerated class.
//   3. Regular bipartite graph enumeration first quotients row permutations by
//      generating row masks in nondecreasing order. Remaining column symmetry
//      is removed by an invariant-bucketed, EXACT side-preserving isomorphism
//      test. This avoids the previous 8! canonicalization on every leaf.
//   4. For Z_3 labels, global translations and global negation are symmetries.
//      We fix b1=0 and the first nonzero B-label to 1.
//   5. Given a B-labeling, C-labelings are searched by dynamic programming over
//      (number of C-colors, BC edge-color counts), not by all 3^n assignments.
//   6. Positive answers are checked concretely using the complete Ala edge set.
//   7. A separate final verifier uses its own DP and direct A,D composition
//      enumeration; it does NOT use the main completion cache.
//   8. Output files are written only after all independent checks pass.
//
// Output:
//   ala_3_cordial_with_labelings.txt
//   ala_3_cordial_results.txt
// ============================================================================

#ifndef ALA_CAP
#define ALA_CAP 8
#endif

static constexpr int CAP = ALA_CAP;
static constexpr uint16_t NO_WITNESS = 0xFFFFu;

static_assert(CAP >= 2 && CAP <= 8, "This implementation is designed for 2 <= CAP <= 8");

struct BipartiteGraph {
    int n = 0;
    int t = 0;
    vector<uint32_t> rows; // row i = neighbors of b_i in C
};

struct AlaInstance {
    int m = 0, n = 0, k = 0, t = 0;
    BipartiteGraph G;
    int N = 0;
    vector<pair<int,int>> edges;
};

struct ThreeCordialResult {
    bool cordial = false;
    array<int,3> countA{0,0,0};
    array<int,3> countD{0,0,0};
    vector<uint8_t> labelB;
    vector<uint8_t> labelC;
    array<int,3> vertexCounts{0,0,0};
    array<int,3> edgeCounts{0,0,0};
};

struct VerificationRecord {
    int m = 0, n = 0, k = 0, t = 0;
    size_t gClass = 0;
    BipartiteGraph G;
    ThreeCordialResult result;
};

static bool balanced3(const array<int,3>& c) {
    return (*max_element(c.begin(), c.end()) - *min_element(c.begin(), c.end())) <= 1;
}

static vector<array<int,3>> compositions3(int total) {
    vector<array<int,3>> out;
    for (int x = 0; x <= total; ++x) {
        for (int y = 0; y <= total - x; ++y) {
            out.push_back({x, y, total - x - y});
        }
    }
    return out;
}

static vector<array<int,3>> balancedTargetVectors(int total) {
    vector<array<int,3>> out;
    const int q = total / 3;
    const int r = total % 3;
    if (r == 0) {
        out.push_back({q,q,q});
    } else if (r == 1) {
        for (int i = 0; i < 3; ++i) {
            array<int,3> x{q,q,q};
            ++x[i];
            out.push_back(x);
        }
    } else {
        for (int low = 0; low < 3; ++low) {
            array<int,3> x{q,q,q};
            for (int i = 0; i < 3; ++i) if (i != low) ++x[i];
            out.push_back(x);
        }
    }
    return out;
}

static array<int,3> sub3(const array<int,3>& a, const array<int,3>& b) {
    return {a[0]-b[0], a[1]-b[1], a[2]-b[2]};
}

static void add3(array<int,3>& a, const array<int,3>& b) {
    for (int i = 0; i < 3; ++i) a[i] += b[i];
}

static bool nonnegative3(const array<int,3>& x) {
    return x[0] >= 0 && x[1] >= 0 && x[2] >= 0;
}

static int encodeComposition(const array<int,3>& a, int base) {
    return a[0] + base * (a[1] + base * a[2]);
}

static array<int,3> completeBipartiteEdgeColors(const array<int,3>& left,
                                                 const array<int,3>& right) {
    array<int,3> e{0,0,0};
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            e[(i + j) % 3] += left[i] * right[j];
        }
    }
    return e;
}

// ============================================================================
// Exact side-preserving bipartite isomorphism infrastructure.
// ============================================================================

struct GraphInvariant {
    // Sorted per-row intersection profiles, followed by sorted per-column
    // intersection profiles. This is an isomorphism invariant, used only to
    // place candidates into small exact-isomorphism buckets.
    vector<uint8_t> rowProfile;
    vector<uint8_t> colProfile;

    bool operator==(const GraphInvariant& o) const {
        return rowProfile == o.rowProfile && colProfile == o.colProfile;
    }
};

struct GraphInvariantHash {
    size_t operator()(const GraphInvariant& s) const noexcept {
        size_t h = 1469598103934665603ULL;
        for (uint8_t x : s.rowProfile) {
            h ^= static_cast<size_t>(x + 1);
            h *= 1099511628211ULL;
        }
        h ^= 0x9e3779b97f4a7c15ULL;
        h *= 1099511628211ULL;
        for (uint8_t x : s.colProfile) {
            h ^= static_cast<size_t>(x + 1);
            h *= 1099511628211ULL;
        }
        return h;
    }
};

static GraphInvariant makeInvariant(const vector<uint32_t>& rows, int n) {
    GraphInvariant inv;

    // For each row, store the sorted list of intersections with all other rows.
    // All rows have degree t, so no separate degree field is needed here.
    for (int i = 0; i < n; ++i) {
        vector<int> p;
        p.reserve(n - 1);
        for (int j = 0; j < n; ++j) {
            if (i == j) continue;
            p.push_back(__builtin_popcount(rows[i] & rows[j]));
        }
        sort(p.begin(), p.end());
        for (int x : p) inv.rowProfile.push_back(static_cast<uint8_t>(x));
    }
    sort(inv.rowProfile.begin(), inv.rowProfile.end());

    vector<uint32_t> cols(n, 0);
    for (int r = 0; r < n; ++r) {
        for (int c = 0; c < n; ++c) {
            if ((rows[r] >> c) & 1U) cols[c] |= (1U << r);
        }
    }
    for (int i = 0; i < n; ++i) {
        vector<int> p;
        p.reserve(n - 1);
        for (int j = 0; j < n; ++j) {
            if (i == j) continue;
            p.push_back(__builtin_popcount(cols[i] & cols[j]));
        }
        sort(p.begin(), p.end());
        for (int x : p) inv.colProfile.push_back(static_cast<uint8_t>(x));
    }
    sort(inv.colProfile.begin(), inv.colProfile.end());

    return inv;
}

static vector<vector<int>> rowCandidatesByProfile(const vector<uint32_t>& rows,
                                                  int n) {
    vector<vector<int>> prof(n);
    for (int i = 0; i < n; ++i) {
        vector<int> p;
        p.reserve(n - 1);
        for (int j = 0; j < n; ++j) {
            if (i == j) continue;
            p.push_back(__builtin_popcount(rows[i] & rows[j]));
        }
        sort(p.begin(), p.end());
        prof[i] = std::move(p);
    }
    return prof;
}

static bool exactSidePreservingIsomorphic(const BipartiteGraph& A,
                                          const BipartiteGraph& B) {
    if (A.n != B.n || A.t != B.t) return false;
    const int n = A.n;

    const auto invA = makeInvariant(A.rows, n);
    const auto invB = makeInvariant(B.rows, n);
    if (!(invA == invB)) return false;

    const auto profA = rowCandidatesByProfile(A.rows, n);
    const auto profB = rowCandidatesByProfile(B.rows, n);

    vector<vector<int>> candidates(n);
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            if (profA[i] == profB[j]) candidates[i].push_back(j);
        }
        if (candidates[i].empty()) return false;
    }

    // Order the source rows by increasing candidate count, with profile size
    // used as a deterministic secondary key. This is a standard exact
    // backtracking isomorphism strategy for small colored bipartite graphs.
    vector<int> order(n);
    iota(order.begin(), order.end(), 0);
    sort(order.begin(), order.end(), [&](int x, int y) {
        if (candidates[x].size() != candidates[y].size())
            return candidates[x].size() < candidates[y].size();
        return x < y;
    });

    vector<int> mapAtoB(n, -1);
    vector<char> usedB(n, false);

    auto columnMultisetMatches = [&]() -> bool {
        // Map each source C-column incidence vector through the row mapping.
        vector<uint32_t> transformedCols(n, 0);
        for (int c = 0; c < n; ++c) {
            uint32_t mask = 0;
            for (int r = 0; r < n; ++r) {
                if ((A.rows[r] >> c) & 1U) mask |= (1U << mapAtoB[r]);
            }
            transformedCols[c] = mask;
        }

        vector<uint32_t> targetCols(n, 0);
        for (int r = 0; r < n; ++r) {
            for (int c = 0; c < n; ++c) {
                if ((B.rows[r] >> c) & 1U) targetCols[c] |= (1U << r);
            }
        }

        sort(transformedCols.begin(), transformedCols.end());
        sort(targetCols.begin(), targetCols.end());
        return transformedCols == targetCols;
    };

    function<bool(int)> dfs = [&](int depth) -> bool {
        if (depth == n) return columnMultisetMatches();

        const int r = order[depth];
        for (int q : candidates[r]) {
            if (usedB[q]) continue;

            bool consistent = true;
            for (int d = 0; d < depth; ++d) {
                const int old = order[d];
                const int mappedOld = mapAtoB[old];
                const int x = __builtin_popcount(A.rows[r] & A.rows[old]);
                const int y = __builtin_popcount(B.rows[q] & B.rows[mappedOld]);
                if (x != y) {
                    consistent = false;
                    break;
                }
            }
            if (!consistent) continue;

            mapAtoB[r] = q;
            usedB[q] = true;
            if (dfs(depth + 1)) return true;
            usedB[q] = false;
            mapAtoB[r] = -1;
        }
        return false;
    };

    return dfs(0);
}

// Enumerate t-regular bipartite graphs up to side-preserving isomorphism.
// We use complement symmetry to reduce to t <= n/2.
static vector<BipartiteGraph> enumerateRegularBipartiteGraphs(int n, int t) {
    if (t > n / 2) {
        const auto base = enumerateRegularBipartiteGraphs(n, n - t);
        const uint32_t fullMask = (1U << n) - 1U;
        vector<BipartiteGraph> result;
        result.reserve(base.size());
        for (const auto& G : base) {
            BipartiteGraph H;
            H.n = n;
            H.t = t;
            H.rows.resize(n);
            for (int r = 0; r < n; ++r) H.rows[r] = fullMask ^ G.rows[r];
            result.push_back(std::move(H));
        }
        return result;
    }

    // All possible degree-t row masks.
    vector<uint32_t> rowPatterns;
    function<void(int,int,uint32_t)> choose = [&](int start, int left, uint32_t mask) {
        if (left == 0) {
            rowPatterns.push_back(mask);
            return;
        }
        for (int c = start; c <= n - left; ++c) {
            choose(c + 1, left - 1, mask | (1U << c));
        }
    };
    choose(0, t, 0);
    sort(rowPatterns.begin(), rowPatterns.end());

    // Buckets keyed by a strong invariant. Exact isomorphism is then checked
    // only within a bucket, which is much faster than testing all n! column
    // permutations for every leaf.
    unordered_map<GraphInvariant, vector<BipartiteGraph>, GraphInvariantHash> buckets;
    vector<BipartiteGraph> result;
    vector<uint32_t> rows(n, 0);
    array<int,8> colDeg{};

    auto feasible = [&](int rowsUsed) -> bool {
        const int remainingRows = n - rowsUsed;
        int deficit = 0;
        for (int c = 0; c < n; ++c) {
            if (colDeg[c] > t) return false;
            if (colDeg[c] + remainingRows < t) return false;
            deficit += t - colDeg[c];
        }
        return deficit == remainingRows * t;
    };

    function<void(int,int)> generate = [&](int r, int firstPattern) {
        if (!feasible(r)) return;

        if (r == n) {
            for (int c = 0; c < n; ++c) if (colDeg[c] != t) return;

            BipartiteGraph candidate{n, t, rows};
            const auto inv = makeInvariant(candidate.rows, n);
            auto& reps = buckets[inv];

            for (const auto& rep : reps) {
                if (exactSidePreservingIsomorphic(candidate, rep)) return;
            }

            reps.push_back(candidate);
            result.push_back(std::move(candidate));
            return;
        }

        for (int pi = firstPattern; pi < static_cast<int>(rowPatterns.size()); ++pi) {
            const uint32_t pat = rowPatterns[pi];
            bool ok = true;
            for (int c = 0; c < n; ++c) {
                if (((pat >> c) & 1U) && colDeg[c] >= t) {
                    ok = false;
                    break;
                }
            }
            if (!ok) continue;

            rows[r] = pat;
            for (int c = 0; c < n; ++c) if ((pat >> c) & 1U) ++colDeg[c];

            // Nondecreasing row masks quotient permutations of B exactly.
            generate(r + 1, pi);

            for (int c = 0; c < n; ++c) if ((pat >> c) & 1U) --colDeg[c];
        }
    };

    generate(0, 0);
    sort(result.begin(), result.end(), [](const auto& a, const auto& b) {
        return a.rows < b.rows;
    });
    return result;
}

// ============================================================================
// Ala graph construction / direct concrete checks.
// ============================================================================

static AlaInstance buildAla(int m, const BipartiteGraph& G, int k) {
    AlaInstance A;
    A.m = m; A.n = G.n; A.k = k; A.t = G.t; A.G = G;
    A.N = m + 2 * G.n + k;
    A.edges.reserve(m * G.n + G.n * G.t + k * G.n);

    for (int a = 0; a < m; ++a)
        for (int b = 0; b < G.n; ++b)
            A.edges.emplace_back(a, m + b);

    for (int b = 0; b < G.n; ++b) {
        uint32_t mask = G.rows[b];
        while (mask) {
            const int c = __builtin_ctz(mask);
            mask &= mask - 1U;
            A.edges.emplace_back(m + b, m + G.n + c);
        }
    }

    for (int c = 0; c < G.n; ++c)
        for (int d = 0; d < k; ++d)
            A.edges.emplace_back(m + G.n + c, m + 2 * G.n + d);

    return A;
}

static array<int,3> countColors(const vector<uint8_t>& labels) {
    array<int,3> c{0,0,0};
    for (uint8_t x : labels) {
        if (x > 2) throw runtime_error("invalid Z_3 label");
        ++c[x];
    }
    return c;
}

static array<int,3> edgeColorCounts(const AlaInstance& A,
                                    const vector<uint8_t>& labels) {
    array<int,3> ec{0,0,0};
    for (const auto& [u,v] : A.edges) ++ec[(labels[u] + labels[v]) % 3];
    return ec;
}

static string vertexName(int v, const AlaInstance& A) {
    if (v < A.m) return "a" + to_string(v + 1);
    if (v < A.m + A.n) return "b" + to_string(v - A.m + 1);
    if (v < A.m + 2 * A.n) return "c" + to_string(v - A.m - A.n + 1);
    return "d" + to_string(v - A.m - 2 * A.n + 1);
}

static string matrixString(const BipartiteGraph& G) {
    ostringstream out;
    for (int r = 0; r < G.n; ++r) {
        for (int c = 0; c < G.n; ++c) {
            out << (((G.rows[r] >> c) & 1U) ? '1' : '0');
            if (c + 1 < G.n) out << ' ';
        }
        if (r + 1 < G.n) out << '\n';
    }
    return out.str();
}

// ============================================================================
// A/D completion cache for the main solver.
// ============================================================================

class CompletionCache {
public:
    int n = 0, m = 0, k = 0, Ebc = 0;
    vector<array<int,3>> compsN, compsA, compsD;
    vector<array<int,3>> targetV, targetE;
    unordered_map<int,int> compIndex;
    vector<uint16_t> witness;

    CompletionCache() = default;

    CompletionCache(int n_, int m_, int k_, int Ebc_)
        : n(n_), m(m_), k(k_), Ebc(Ebc_) {
        compsN = compositions3(n);
        compsA = compositions3(m);
        compsD = compositions3(k);
        for (int i = 0; i < static_cast<int>(compsN.size()); ++i)
            compIndex.emplace(encodeComposition(compsN[i], n + 1), i);

        targetV = balancedTargetVectors(m + 2 * n + k);
        targetE = balancedTargetVectors(n * (m + k) + Ebc);

        const int edgeStates = (Ebc + 1) * (Ebc + 2) / 2;
        const size_t stateCount =
            compsN.size() * compsN.size() * static_cast<size_t>(edgeStates);
        witness.assign(stateCount, NO_WITNESS);

        vector<int> dIndex(static_cast<size_t>(k + 1) * (k + 1), -1);
        for (int i = 0; i < static_cast<int>(compsD.size()); ++i) {
            dIndex[compsD[i][0] * (k + 1) + compsD[i][1]] = i;
        }

        for (size_t bi = 0; bi < compsN.size(); ++bi) {
            const auto& cb = compsN[bi];
            for (size_t ci = 0; ci < compsN.size(); ++ci) {
                const auto& cc = compsN[ci];
                const array<int,3> bcVertices{
                    cb[0] + cc[0], cb[1] + cc[1], cb[2] + cc[2]
                };

                for (const auto& tv : targetV) {
                    const auto needAD = sub3(tv, bcVertices);
                    if (!nonnegative3(needAD) ||
                        needAD[0] + needAD[1] + needAD[2] != m + k) continue;

                    for (int ai = 0; ai < static_cast<int>(compsA.size()); ++ai) {
                        const auto& ca = compsA[ai];
                        const array<int,3> cd{
                            needAD[0] - ca[0],
                            needAD[1] - ca[1],
                            needAD[2] - ca[2]
                        };
                        if (!nonnegative3(cd) || cd[0] + cd[1] + cd[2] != k) continue;
                        if (cd[0] > k || cd[1] > k) continue;
                        const int di = dIndex[cd[0] * (k + 1) + cd[1]];
                        if (di < 0) continue;

                        array<int,3> added = completeBipartiteEdgeColors(ca, cb);
                        add3(added, completeBipartiteEdgeColors(cc, cd));

                        for (const auto& te : targetE) {
                            const auto needBC = sub3(te, added);
                            if (!nonnegative3(needBC) ||
                                needBC[0] + needBC[1] + needBC[2] != Ebc) continue;

                            const int e0 = needBC[0], e1 = needBC[1];
                            if (e0 < 0 || e1 < 0 || e0 + e1 > Ebc) continue;
                            const int ei = e0 * (2 * Ebc - e0 + 3) / 2 + e1;
                            const size_t pos =
                                (bi * compsN.size() + ci) * static_cast<size_t>(edgeStates) + ei;
                            if (witness[pos] == NO_WITNESS)
                                witness[pos] = static_cast<uint16_t>((ai << 8) | di);
                        }
                    }
                }
            }
        }
    }

    bool lookup(const array<int,3>& cb,
                const array<int,3>& cc,
                const array<int,3>& eb,
                array<int,3>& countA,
                array<int,3>& countD) const {
        const auto ib = compIndex.find(encodeComposition(cb, n + 1));
        const auto ic = compIndex.find(encodeComposition(cc, n + 1));
        if (ib == compIndex.end() || ic == compIndex.end()) return false;

        const int e0 = eb[0], e1 = eb[1];
        if (e0 < 0 || e1 < 0 || e0 + e1 > Ebc) return false;
        const int edgeStates = (Ebc + 1) * (Ebc + 2) / 2;
        const int ei = e0 * (2 * Ebc - e0 + 3) / 2 + e1;
        const size_t pos =
            (static_cast<size_t>(ib->second) * compsN.size() + static_cast<size_t>(ic->second)) *
            static_cast<size_t>(edgeStates) + ei;

        const uint16_t w = witness[pos];
        if (w == NO_WITNESS) return false;
        const int ai = (w >> 8) & 0xFF;
        const int di = w & 0xFF;
        countA = compsA[ai];
        countD = compsD[di];
        return true;
    }
};

// ============================================================================
// Dynamic-programming Z_3 cordial search.
// ============================================================================

struct CState {
    int c0 = 0, c1 = 0, e0 = 0, e1 = 0;
    uint32_t code = 0; // 2 bits per C-label, position j stored at 2*j.
};

static uint64_t cKey(int c0, int c1, int e0, int e1) {
    // Values are <= 8 for counts and <= 64 for edge counts.
    return static_cast<uint64_t>(c0)
         | (static_cast<uint64_t>(c1) << 4)
         | (static_cast<uint64_t>(e0) << 8)
         | (static_cast<uint64_t>(e1) << 16);
}

static array<int,3> decodeEdgeState(int processed,
                                    int t,
                                    int e0,
                                    int e1) {
    return {e0, e1, processed * t - e0 - e1};
}

static ThreeCordialResult find3CordialLabeling(const AlaInstance& A,
                                               const CompletionCache& cache) {
    const int n = A.n;
    const int t = A.t;
    ThreeCordialResult result;
    result.labelB.assign(n, 0);
    result.labelC.assign(n, 0);

    vector<uint8_t> b(n, 0);
    array<int,3> bCount{0,0,0};

    auto tryCurrentB = [&]() -> bool {
        // contrib[j][color] = BC edge-color counts contributed by C_j if C_j
        // receives that color.
        array<array<array<int,3>,3>,8> contrib{};
        for (int j = 0; j < n; ++j) {
            for (int ccol = 0; ccol < 3; ++ccol) {
                contrib[j][ccol] = {0,0,0};
                for (int bi = 0; bi < n; ++bi) {
                    if ((A.G.rows[bi] >> j) & 1U)
                        ++contrib[j][ccol][(b[bi] + ccol) % 3];
                }
            }
        }

        vector<CState> states;
        vector<CState> next;
        states.push_back({0,0,0,0,0});

        for (int j = 0; j < n; ++j) {
            unordered_map<uint64_t,uint32_t> bestCode;
            bestCode.reserve(states.size() * 3 + 16);
            next.clear();
            next.reserve(states.size() * 3);

            for (const auto& s : states) {
                for (int col = 0; col < 3; ++col) {
                    const int c0 = s.c0 + (col == 0);
                    const int c1 = s.c1 + (col == 1);
                    const int e0 = s.e0 + contrib[j][col][0];
                    const int e1 = s.e1 + contrib[j][col][1];
                    if (e0 + e1 > (j + 1) * t) continue;

                    // Simple feasibility: each final edge count must be
                    // possible with the remaining BC edges.
                    const int e2 = (j + 1) * t - e0 - e1;
                    if (e2 < 0) continue;
                    if (e0 > A.n * A.t || e1 > A.n * A.t || e2 > A.n * A.t) continue;

                    const uint64_t key = cKey(c0, c1, e0, e1);
                    const uint32_t code = s.code | (static_cast<uint32_t>(col) << (2 * j));
                    if (bestCode.emplace(key, code).second)
                        next.push_back({c0,c1,e0,e1,code});
                }
            }
            states.swap(next);
            if (states.empty()) return false;
        }

        for (const auto& s : states) {
            const array<int,3> cb{bCount[0], bCount[1], bCount[2]};
            const array<int,3> cc{s.c0, s.c1, n - s.c0 - s.c1};
            const auto eb = decodeEdgeState(n, t, s.e0, s.e1);

            array<int,3> ca{}, cd{};
            if (!cache.lookup(cb, cc, eb, ca, cd)) continue;

            array<int,3> vc = cb;
            add3(vc, cc); add3(vc, ca); add3(vc, cd);
            if (!balanced3(vc)) continue;

            array<int,3> ec = eb;
            add3(ec, completeBipartiteEdgeColors(ca, cb));
            add3(ec, completeBipartiteEdgeColors(cc, cd));
            if (!balanced3(ec)) continue;

            vector<uint8_t> cLabels(n,0);
            for (int j = 0; j < n; ++j)
                cLabels[j] = static_cast<uint8_t>((s.code >> (2 * j)) & 3U);

            result.cordial = true;
            result.countA = ca;
            result.countD = cd;
            result.labelB = b;
            result.labelC = std::move(cLabels);
            result.vertexCounts = vc;
            result.edgeCounts = ec;
            return true;
        }
        return false;
    };

    // Fix b_1 = 0. Also fix the first nonzero B-color to be 1, using the
    // global negation symmetry x -> -x mod 3. This removes an exact factor-2
    // redundancy on top of translation symmetry.
    function<bool(int,bool)> enumB = [&](int i, bool seenNonzero) -> bool {
        if (i == n) return tryCurrentB();

        if (i == 0) {
            b[0] = 0;
            ++bCount[0];
            const bool ok = enumB(1, false);
            --bCount[0];
            return ok;
        }

        for (int col = 0; col < 3; ++col) {
            if (!seenNonzero && col == 2) continue; // first nonzero must be 1
            b[i] = static_cast<uint8_t>(col);
            ++bCount[col];
            if (enumB(i + 1, seenNonzero || col != 0)) return true;
            --bCount[col];
        }
        return false;
    };

    enumB(0, false);
    return result;
}

// ============================================================================
// Materialization / concrete verification.
// ============================================================================

static vector<uint8_t> materializeLabels(const AlaInstance& A,
                                         const ThreeCordialResult& r) {
    vector<uint8_t> label(A.N, 0);
    int pos = 0;
    for (int col = 0; col < 3; ++col)
        for (int z = 0; z < r.countA[col]; ++z) label[pos++] = static_cast<uint8_t>(col);
    for (int i = 0; i < A.n; ++i) label[pos++] = r.labelB[i];
    for (int i = 0; i < A.n; ++i) label[pos++] = r.labelC[i];
    pos = A.m + 2 * A.n;
    for (int col = 0; col < 3; ++col)
        for (int z = 0; z < r.countD[col]; ++z) label[pos++] = static_cast<uint8_t>(col);
    return label;
}

static bool verifyConcrete(const AlaInstance& A,
                           const ThreeCordialResult& r,
                           string& why) {
    if (!r.cordial) { why = "non-cordial record passed to concrete verifier"; return false; }
    if (r.labelB.size() != static_cast<size_t>(A.n) ||
        r.labelC.size() != static_cast<size_t>(A.n)) {
        why = "B/C labeling length mismatch"; return false;
    }
    if (accumulate(r.countA.begin(), r.countA.end(), 0) != A.m ||
        accumulate(r.countD.begin(), r.countD.end(), 0) != A.k) {
        why = "A/D color counts have wrong totals"; return false;
    }

    const vector<uint8_t> labels = materializeLabels(A, r);
    if (labels.size() != static_cast<size_t>(A.N)) { why = "wrong labeling size"; return false; }

    const auto vc = countColors(labels);
    const auto ec = edgeColorCounts(A, labels);
    if (!balanced3(vc)) { why = "vertex classes are not balanced"; return false; }
    if (!balanced3(ec)) { why = "edge classes are not balanced"; return false; }
    if (vc != r.vertexCounts) { why = "stored vertex counts disagree"; return false; }
    if (ec != r.edgeCounts) { why = "stored edge counts disagree"; return false; }
    if (accumulate(vc.begin(), vc.end(), 0) != A.N) { why = "vertex total wrong"; return false; }
    if (accumulate(ec.begin(), ec.end(), 0) != static_cast<int>(A.edges.size())) { why = "edge total wrong"; return false; }
    return true;
}

// ============================================================================
// Independent final verifier.
//
// It uses a separate DP implementation and directly enumerates every A,D
// composition for each reachable B/C state. It never consults CompletionCache
// or find3CordialLabeling, so a cache bug cannot reproduce itself here.
// ============================================================================

static bool independentStatusCheck(const AlaInstance& A,
                                   bool expectedCordial,
                                   ThreeCordialResult* witnessOut) {
    const int n = A.n;
    const int t = A.t;
    const auto compsA = compositions3(A.m);
    const auto compsD = compositions3(A.k);

    vector<uint8_t> b(n,0);
    array<int,3> bCount{0,0,0};

    auto tryCurrentB = [&]() -> bool {
        array<array<array<int,3>,3>,8> contrib{};
        for (int j = 0; j < n; ++j) {
            for (int col = 0; col < 3; ++col) {
                contrib[j][col] = {0,0,0};
                for (int bi = 0; bi < n; ++bi) {
                    if ((A.G.rows[bi] >> j) & 1U)
                        ++contrib[j][col][(b[bi] + col) % 3];
                }
            }
        }

        struct S { int c0,c1,e0,e1; uint32_t code; };
        vector<S> states{{0,0,0,0,0}}, next;

        for (int j = 0; j < n; ++j) {
            unordered_set<uint64_t> seen;
            next.clear();
            seen.reserve(states.size() * 3 + 16);

            for (const auto& s : states) {
                for (int col = 0; col < 3; ++col) {
                    const int c0 = s.c0 + (col == 0);
                    const int c1 = s.c1 + (col == 1);
                    const int e0 = s.e0 + contrib[j][col][0];
                    const int e1 = s.e1 + contrib[j][col][1];
                    const uint64_t key = cKey(c0,c1,e0,e1);
                    if (seen.insert(key).second) {
                        next.push_back({c0,c1,e0,e1,s.code | (static_cast<uint32_t>(col) << (2*j))});
                    }
                }
            }
            states.swap(next);
            if (states.empty()) return false;
        }

        for (const auto& s : states) {
            const array<int,3> cb{bCount[0],bCount[1],bCount[2]};
            const array<int,3> cc{s.c0,s.c1,n-s.c0-s.c1};
            const array<int,3> eb = decodeEdgeState(n,t,s.e0,s.e1);

            for (const auto& ca : compsA) {
                for (const auto& cd : compsD) {
                    array<int,3> vc = cb;
                    add3(vc,cc); add3(vc,ca); add3(vc,cd);
                    if (!balanced3(vc)) continue;

                    array<int,3> ec = eb;
                    add3(ec,completeBipartiteEdgeColors(ca,cb));
                    add3(ec,completeBipartiteEdgeColors(cc,cd));
                    if (!balanced3(ec)) continue;

                    if (witnessOut) {
                        witnessOut->cordial = true;
                        witnessOut->countA = ca;
                        witnessOut->countD = cd;
                        witnessOut->labelB = b;
                        witnessOut->labelC.resize(n);
                        for (int j = 0; j < n; ++j)
                            witnessOut->labelC[j] = static_cast<uint8_t>((s.code >> (2*j)) & 3U);
                        witnessOut->vertexCounts = vc;
                        witnessOut->edgeCounts = ec;
                    }
                    return true;
                }
            }
        }
        return false;
    };

    function<bool(int,bool)> enumB = [&](int i, bool seenNonzero) -> bool {
        if (i == n) return tryCurrentB();
        if (i == 0) {
            b[0] = 0;
            ++bCount[0];
            const bool ok = enumB(1,false);
            --bCount[0];
            return ok;
        }
        for (int col = 0; col < 3; ++col) {
            if (!seenNonzero && col == 2) continue;
            b[i] = static_cast<uint8_t>(col);
            ++bCount[col];
            if (enumB(i+1,seenNonzero || col != 0)) return true;
            --bCount[col];
        }
        return false;
    };

    const bool found = enumB(0,false);
    if (expectedCordial != found) return false;
    if (witnessOut && !found) witnessOut->cordial = false;
    return true;
}

// ============================================================================
// Output helpers.
// ============================================================================

static void writeLabeling(ostream& out, const AlaInstance& A, const ThreeCordialResult& r) {
    const auto labels = materializeLabels(A,r);
    out << "  Vertex labels:\n";
    for (int i = 0; i < A.N; ++i) {
        out << "    " << vertexName(i,A) << '=' << static_cast<int>(labels[i]);
        if (i + 1 < A.N) out << ", ";
    }
    out << "\n";
}

static int parseThreads(int argc, char** argv) {
    int threads = 1;
    for (int i = 1; i < argc; ++i) {
        const string arg = argv[i];
        if (arg == "--threads") {
            if (i + 1 >= argc) throw runtime_error("--threads requires an integer");
            threads = stoi(argv[++i]);
            if (threads < 1) throw runtime_error("--threads must be >= 1");
        } else if (arg == "--graph-only") {
            // Handled by caller.
        } else {
            throw runtime_error("unknown argument: " + arg);
        }
    }
    return threads;
}

int main(int argc, char** argv) {
    bool graphOnly = false;
    try {
        for (int i = 1; i < argc; ++i) if (string(argv[i]) == "--graph-only") graphOnly = true;
        const int threads = parseThreads(argc,argv);

        cerr << "Ala Z_3-cordial exhaustive search, CAP=" << CAP
             << ", threads=" << threads << '\n';
        cerr << "Graph classes: side-preserving exact isomorphism; B/C are distinguished.\n";
        cerr << "Graph enumeration: row-canonical generation + invariant buckets + exact isomorphism.\n";
        cerr << "Cordial search: B normalization + C-side DP.\n";
        cerr << "Final verifier: independent C-side DP + direct A/D composition enumeration.\n";

        array<array<vector<BipartiteGraph>,CAP+1>,CAP+1> graphCache;
        long long totalGraphClasses = 0;

        for (int n = 2; n <= CAP; ++n) {
            for (int t = 1; t < n; ++t) {
                graphCache[n][t] = enumerateRegularBipartiteGraphs(n,t);
                totalGraphClasses += static_cast<long long>(graphCache[n][t].size());
                cerr << "  G(n=" << n << ",t=" << t << "): "
                     << graphCache[n][t].size() << " classes\n";
            }
        }

        if (graphOnly) {
            cerr << "GRAPH-ONLY COMPLETE. Total classes: " << totalGraphClasses << '\n';
            return 0;
        }

        const string detailedFile = "ala_3_cordial_with_labelings.txt";
        const string summaryFile = "ala_3_cordial_results.txt";
        ofstream detailed(detailedFile), summary(summaryFile);
        if (!detailed || !summary) throw runtime_error("cannot open output files");

        detailed << "Ala(m,G,k) 3-CORDIAL LABELING SEARCH\n";
        detailed << "=====================================\n\n";
        detailed << "Definition: f:V -> {0,1,2}; edge uv gets (f(u)+f(v)) mod 3.\n";
        detailed << "All 3 vertex-color classes and all 3 edge-color classes differ by at most 1.\n";
        detailed << "Parameter bounds: 1 <= m,k,n,t <= " << CAP << "\n";
        detailed << "Restrictions: m <= k, t < n\n";
        detailed << "G: all t-regular bipartite graphs up to SIDE-PRESERVING isomorphism.\n";
        detailed << "B and C are distinguished because A is attached to B and D to C.\n\n";

        summary << "Ala(m,G,k) 3-CORDIALITY SUMMARY\n";
        summary << "==============================\n\n";
        summary << "Parameter bounds: 1 <= m,k,n,t <= " << CAP << "\n";
        summary << "Restrictions: m <= k, t < n\n";
        summary << "G: all t-regular bipartite graphs up to SIDE-PRESERVING isomorphism.\n\n";

        vector<VerificationRecord> records;
        long long total = 0, cordial = 0, nonCordial = 0;

        for (int n = 2; n <= CAP; ++n) {
            for (int t = 1; t < n; ++t) {
                const auto& graphs = graphCache[n][t];
                if (graphs.empty()) continue;

                for (int m = 1; m <= CAP; ++m) {
                    for (int k = m; k <= CAP; ++k) {
                        const int Ebc = n*t;
                        const CompletionCache cache(n,m,k,Ebc);
                        vector<ThreeCordialResult> results(graphs.size());
                        atomic<size_t> next{0};
                        atomic<bool> failed{false};
                        mutex failMutex;
                        string failureReason;

                        const int useThreads = min<int>(threads, max<size_t>(1,graphs.size()));
                        vector<thread> workers;
                        workers.reserve(useThreads);

                        auto worker = [&]() {
                            while (!failed.load(memory_order_relaxed)) {
                                const size_t gi = next.fetch_add(1, memory_order_relaxed);
                                if (gi >= graphs.size()) break;

                                const AlaInstance A = buildAla(m,graphs[gi],k);
                                auto r = find3CordialLabeling(A,cache);
                                if (r.cordial) {
                                    string why;
                                    if (!verifyConcrete(A,r,why)) {
                                        lock_guard<mutex> lock(failMutex);
                                        if (!failed.load()) {
                                            failureReason = "main concrete verification failed for m=" + to_string(m) +
                                                ", n=" + to_string(n) + ", k=" + to_string(k) +
                                                ", t=" + to_string(t) + ", G_class=" + to_string(gi+1) +
                                                ": " + why;
                                        }
                                        failed.store(true);
                                        break;
                                    }
                                }
                                results[gi] = std::move(r);
                            }
                        };

                        for (int q = 0; q < useThreads; ++q) workers.emplace_back(worker);
                        for (auto& th : workers) th.join();
                        if (failed.load()) throw runtime_error(failureReason);

                        // Independent verification for every graph class in this
                        // parameter block.
                        for (size_t gi = 0; gi < graphs.size(); ++gi) {
                            const AlaInstance A = buildAla(m,graphs[gi],k);
                            const bool expected = results[gi].cordial;
                            ThreeCordialResult independentWitness;
                            if (!independentStatusCheck(A,expected,expected ? &independentWitness : nullptr)) {
                                throw runtime_error(
                                    "independent verification failed for m=" + to_string(m) +
                                    ", n=" + to_string(n) + ", k=" + to_string(k) +
                                    ", t=" + to_string(t) + ", G_class=" + to_string(gi+1));
                            }
                            if (expected) {
                                string why;
                                if (!verifyConcrete(A,independentWitness,why)) {
                                    throw runtime_error("independent witness failed concrete verification: " + why);
                                }
                            }

                            VerificationRecord rec;
                            rec.m=m; rec.n=n; rec.k=k; rec.t=t; rec.gClass=gi+1;
                            rec.G=graphs[gi]; rec.result=results[gi];
                            records.push_back(std::move(rec));
                            ++total;
                            if (expected) ++cordial; else ++nonCordial;
                        }
                    }
                }
            }
        }

        summary << "TOTAL INSTANCES: " << total << '\n';
        summary << "3-CORDIAL: " << cordial << '\n';
        summary << "NOT 3-CORDIAL: " << nonCordial << '\n';
        summary << "VERIFIED: " << total << "\n\n";

        detailed << "TOTAL INSTANCES: " << total << '\n';
        detailed << "3-CORDIAL: " << cordial << '\n';
        detailed << "NOT 3-CORDIAL: " << nonCordial << '\n';
        detailed << "VERIFIED: " << total << "\n\n";

        for (const auto& rec : records) {
            const AlaInstance A = buildAla(rec.m,rec.G,rec.k);
            const char* status = rec.result.cordial ? "3-CORDIAL" : "NOT 3-CORDIAL";
            summary << "m=" << rec.m << ", n=" << rec.n << ", k=" << rec.k
                    << ", t=" << rec.t << ", G_class=" << rec.gClass
                    << ": " << status << '\n';

            detailed << "m=" << rec.m << ", n=" << rec.n << ", k=" << rec.k
                     << ", t=" << rec.t << ", G_class=" << rec.gClass
                     << ": " << status << '\n';
            detailed << "  G adjacency matrix (rows B, columns C):\n";
            detailed << matrixString(rec.G) << '\n';
            if (rec.result.cordial) {
                detailed << "  Vertex class counts: ["
                         << rec.result.vertexCounts[0] << ", "
                         << rec.result.vertexCounts[1] << ", "
                         << rec.result.vertexCounts[2] << "]\n";
                detailed << "  Edge class counts: ["
                         << rec.result.edgeCounts[0] << ", "
                         << rec.result.edgeCounts[1] << ", "
                         << rec.result.edgeCounts[2] << "]\n";
                writeLabeling(detailed,A,rec.result);
            }
            detailed << '\n';
        }

        // Final post-output-generation verification pass.
        cerr << "FINAL VERIFICATION: checking " << records.size() << " recorded results...\n";
        for (size_t i = 0; i < records.size(); ++i) {
            const auto& rec = records[i];
            const AlaInstance A = buildAla(rec.m,rec.G,rec.k);
            if (rec.result.cordial) {
                string why;
                if (!verifyConcrete(A,rec.result,why)) {
                    throw runtime_error("FINAL VERIFICATION FAILED at result " + to_string(i+1) + ": " + why);
                }
            }
            if (!independentStatusCheck(A,rec.result.cordial,nullptr)) {
                throw runtime_error("FINAL VERIFICATION FAILED at result " + to_string(i+1) + ": status mismatch");
            }
        }

        cerr << "FINAL VERIFICATION PASSED.\n";
        cerr << "TOTAL INSTANCES: " << total << '\n';
        cerr << "3-CORDIAL: " << cordial << '\n';
        cerr << "NOT 3-CORDIAL: " << nonCordial << '\n';
        return 0;

    } catch (const exception& ex) {
        cerr << "ERROR: " << ex.what() << '\n';
        return 1;
    }
}
