#include <algorithm>
#include <array>
#include <atomic>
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
#include <vector>

using namespace std;

// ============================================================================
// Ala(m,G,k): exhaustive search for Z_3-cordial labelings, CAP = 7
//
// Definition used here:
//   f : V -> {0,1,2}
//   f*(uv) = (f(u)+f(v)) mod 3
//   the 3 vertex-color classes differ in size by at most 1
//   the 3 edge-color classes differ in size by at most 1
//
// Ala(m,G,k):
//   |A| = m, |B| = |C| = n, |D| = k
//   G is t-regular bipartite with sides B,C
//   every A-vertex is adjacent to every B-vertex
//   every D-vertex is adjacent to every C-vertex
//
// Restrictions from the paper:
//   1 <= m,k,n,t <= CAP
//   m <= k
//   t < n
//
// IMPORTANT correctness choices:
//   * Bipartite isomorphism preserves the two sides B and C. We do NOT identify
//     a matrix with its transpose, because in Ala(m,G,k) the B-side and C-side
//     have different external attachments when m != k.
//   * A 3-cordial labeling is determined up to the global translation
//       f(v) -> f(v)+c (mod 3),
//     so we fix b1=0 without loss of generality.
//   * Main search and final verification are deliberately different:
//       - main search uses a precomputed completion table;
//       - final status verification recomputes all A/D possibilities directly
//         from scratch for every B/C assignment, without that table.
//   * Every final output line is independently verified before being written.
//
// Output:
//   ala_3_cordial_with_labelings.txt
//   ala_3_cordial_results.txt
// ============================================================================

static constexpr int CAP = 7;
static constexpr uint16_t NO_WITNESS = 0xFFFFu;

struct BipartiteGraph {
    int n = 0;
    int t = 0;
    vector<uint32_t> rows;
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

// --------------------------------------------------------------------------
// Small combinatorial helpers
// --------------------------------------------------------------------------

bool balanced3(const array<int,3>& c) {
    return (*max_element(c.begin(), c.end()) -
            *min_element(c.begin(), c.end())) <= 1;
}

array<int,3> countColors(const vector<uint8_t>& labels) {
    array<int,3> c{0,0,0};
    for (uint8_t x : labels) {
        if (x > 2) throw runtime_error("invalid Z_3 label");
        ++c[x];
    }
    return c;
}

vector<array<int,3>> compositions3(int total) {
    vector<array<int,3>> out;
    for (int x = 0; x <= total; ++x) {
        for (int y = 0; y <= total - x; ++y) {
            out.push_back({x, y, total - x - y});
        }
    }
    return out;
}

vector<array<int,3>> balancedTargetVectors(int total) {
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
            for (int i = 0; i < 3; ++i) {
                if (i != low) ++x[i];
            }
            out.push_back(x);
        }
    }
    return out;
}

array<int,3> sub3(const array<int,3>& a, const array<int,3>& b) {
    return {a[0]-b[0], a[1]-b[1], a[2]-b[2]};
}

void add3(array<int,3>& a, const array<int,3>& b) {
    for (int i = 0; i < 3; ++i) a[i] += b[i];
}

bool nonnegative3(const array<int,3>& x) {
    return x[0] >= 0 && x[1] >= 0 && x[2] >= 0;
}

// Number of edge colors on a complete bipartite graph between color-count
// vectors left and right, where edge color = (left_color + right_color) mod 3.
array<int,3> completeBipartiteEdgeColors(const array<int,3>& left,
                                         const array<int,3>& right) {
    array<int,3> e{0,0,0};
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            e[(i + j) % 3] += left[i] * right[j];
        }
    }
    return e;
}

// --------------------------------------------------------------------------
// Bipartite graph enumeration
// --------------------------------------------------------------------------

vector<vector<int>> allPermutations(int n) {
    vector<int> p(n);
    iota(p.begin(), p.end(), 0);
    vector<vector<int>> perms;
    do {
        perms.push_back(p);
    } while (next_permutation(p.begin(), p.end()));
    return perms;
}

// Canonical code for a bipartite adjacency matrix under SIDE-PRESERVING
// isomorphism only: arbitrary permutation of B and arbitrary permutation of C.
//
// For each column permutation, rows can be sorted because row permutations are
// then already quotiented out. This is exact for side-preserving bipartite
// isomorphism.
uint64_t canonicalSidePreserving(const vector<uint32_t>& rows,
                                 int n,
                                 const vector<vector<int>>& columnPerms) {
    uint64_t best = numeric_limits<uint64_t>::max();

    for (const auto& cp : columnPerms) {
        vector<uint32_t> transformed(n, 0);

        for (int r = 0; r < n; ++r) {
            uint32_t nw = 0;
            const uint32_t old = rows[r];
            for (int newCol = 0; newCol < n; ++newCol) {
                const int oldCol = cp[newCol];
                if ((old >> oldCol) & 1U) {
                    nw |= (1U << newCol);
                }
            }
            transformed[r] = nw;
        }

        sort(transformed.begin(), transformed.end());

        uint64_t code = 0;
        for (uint32_t row : transformed) {
            code = (code << n) | static_cast<uint64_t>(row);
        }
        best = min(best, code);
    }

    return best;
}

vector<BipartiteGraph> enumerateRegularBipartiteGraphs(int n, int t) {
    // Complement gives a bijection between t-regular and (n-t)-regular
    // bipartite graphs and preserves side labels, so enumerate the smaller
    // degree and complement afterward.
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
            for (int i = 0; i < n; ++i) {
                H.rows[i] = fullMask ^ G.rows[i];
            }
            result.push_back(std::move(H));
        }
        return result;
    }

    // All possible degree-t rows.
    vector<uint32_t> rowPatterns;
    function<void(int,int,uint32_t)> choose =
        [&](int start, int left, uint32_t mask) {
            if (left == 0) {
                rowPatterns.push_back(mask);
                return;
            }
            for (int j = start; j <= n - left; ++j) {
                choose(j + 1, left - 1, mask | (1U << j));
            }
        };
    choose(0, t, 0);
    sort(rowPatterns.begin(), rowPatterns.end());

    const auto columnPerms = allPermutations(n);
    unordered_set<uint64_t> seen;
    vector<BipartiteGraph> result;
    vector<uint32_t> rows(n, 0);
    vector<int> colDeg(n, 0);

    auto feasible = [&](int rowsUsed) -> bool {
        const int remainingRows = n - rowsUsed;
        int deficit = 0;

        for (int j = 0; j < n; ++j) {
            if (colDeg[j] > t) return false;
            if (colDeg[j] + remainingRows < t) return false;
            deficit += t - colDeg[j];
        }

        return deficit == remainingRows * t;
    };

    function<void(int,int)> generate = [&](int r, int firstPattern) {
        if (!feasible(r)) return;

        if (r == n) {
            for (int j = 0; j < n; ++j) {
                if (colDeg[j] != t) return;
            }

            const uint64_t key = canonicalSidePreserving(rows, n, columnPerms);
            if (seen.insert(key).second) {
                result.push_back({n, t, rows});
            }
            return;
        }

        for (int pi = firstPattern;
             pi < static_cast<int>(rowPatterns.size());
             ++pi) {
            const uint32_t pat = rowPatterns[pi];
            bool ok = true;

            for (int j = 0; j < n; ++j) {
                if (((pat >> j) & 1U) && colDeg[j] >= t) {
                    ok = false;
                    break;
                }
            }
            if (!ok) continue;

            rows[r] = pat;
            for (int j = 0; j < n; ++j) {
                if ((pat >> j) & 1U) ++colDeg[j];
            }

            // Nondecreasing row masks quotient permutations of B.
            generate(r + 1, pi);

            for (int j = 0; j < n; ++j) {
                if ((pat >> j) & 1U) --colDeg[j];
            }
        }
    };

    generate(0, 0);

    sort(result.begin(), result.end(), [](const auto& a, const auto& b) {
        return a.rows < b.rows;
    });
    return result;
}

// --------------------------------------------------------------------------
// Ala graph construction and direct checking
// --------------------------------------------------------------------------

AlaInstance buildAla(int m, const BipartiteGraph& G, int k) {
    AlaInstance A;
    A.m = m;
    A.n = G.n;
    A.k = k;
    A.t = G.t;
    A.G = G;
    A.N = m + 2 * G.n + k;

    A.edges.reserve(m * G.n + G.n * G.t + k * G.n);

    // A-B
    for (int a = 0; a < m; ++a) {
        for (int b = 0; b < G.n; ++b) {
            A.edges.emplace_back(a, m + b);
        }
    }

    // B-C, according to G
    for (int b = 0; b < G.n; ++b) {
        uint32_t mask = G.rows[b];
        while (mask) {
            const int c = __builtin_ctz(mask);
            mask &= mask - 1U;
            A.edges.emplace_back(m + b, m + G.n + c);
        }
    }

    // C-D
    for (int c = 0; c < G.n; ++c) {
        for (int d = 0; d < k; ++d) {
            A.edges.emplace_back(m + G.n + c, m + 2 * G.n + d);
        }
    }

    return A;
}

array<int,3> edgeColorCounts(const AlaInstance& A,
                             const vector<uint8_t>& labels) {
    array<int,3> ec{0,0,0};
    for (const auto& [u,v] : A.edges) {
        ++ec[(labels[u] + labels[v]) % 3];
    }
    return ec;
}

string vertexName(int v, const AlaInstance& A) {
    if (v < A.m) return "a" + to_string(v + 1);
    if (v < A.m + A.n) return "b" + to_string(v - A.m + 1);
    if (v < A.m + 2 * A.n) return "c" + to_string(v - A.m - A.n + 1);
    return "d" + to_string(v - A.m - 2 * A.n + 1);
}

string matrixString(const BipartiteGraph& G) {
    ostringstream out;
    for (int i = 0; i < G.n; ++i) {
        for (int j = 0; j < G.n; ++j) {
            out << (((G.rows[i] >> j) & 1U) ? '1' : '0');
            if (j + 1 < G.n) out << ' ';
        }
        if (i + 1 < G.n) out << '\n';
    }
    return out.str();
}

// --------------------------------------------------------------------------
// Fast main solver: completion table over A/D color counts
// --------------------------------------------------------------------------

int encodeComposition(const array<int,3>& a, int base) {
    return a[0] + base * (a[1] + base * a[2]);
}

class CompletionCache {
public:
    int n = 0, m = 0, k = 0, Ebc = 0;
    vector<array<int,3>> compsN, compsA, compsD;
    vector<array<int,3>> targetV, targetE;
    unordered_map<int,int> compIndex;

    // For each (B-counts, C-counts, BC-edge-counts), store one A/D witness.
    vector<uint16_t> witness;

    CompletionCache() = default;

    CompletionCache(int n_, int m_, int k_, int Ebc_)
        : n(n_), m(m_), k(k_), Ebc(Ebc_) {

        compsN = compositions3(n);
        compsA = compositions3(m);
        compsD = compositions3(k);

        for (int i = 0; i < static_cast<int>(compsN.size()); ++i) {
            compIndex.emplace(encodeComposition(compsN[i], n + 1), i);
        }

        targetV = balancedTargetVectors(m + 2 * n + k);
        targetE = balancedTargetVectors(n * (m + k) + Ebc);

        const int edgeStates = (Ebc + 1) * (Ebc + 2) / 2;
        const size_t stateCount =
            compsN.size() * compsN.size() * static_cast<size_t>(edgeStates);
        witness.assign(stateCount, NO_WITNESS);

        for (size_t bi = 0; bi < compsN.size(); ++bi) {
            const auto& cb = compsN[bi];
            for (size_t ci = 0; ci < compsN.size(); ++ci) {
                const auto& cc = compsN[ci];
                const array<int,3> vcBC{
                    cb[0] + cc[0],
                    cb[1] + cc[1],
                    cb[2] + cc[2]
                };

                for (const auto& tv : targetV) {
                    const array<int,3> needAD = sub3(tv, vcBC);
                    if (!nonnegative3(needAD)) continue;
                    if (needAD[0] + needAD[1] + needAD[2] != m + k) continue;

                    for (int ai = 0; ai < static_cast<int>(compsA.size()); ++ai) {
                        const auto& ca = compsA[ai];
                        const array<int,3> cd{
                            needAD[0] - ca[0],
                            needAD[1] - ca[1],
                            needAD[2] - ca[2]
                        };
                        if (!nonnegative3(cd)) continue;
                        if (cd[0] + cd[1] + cd[2] != k) continue;

                        // Find D composition directly through a small vector scan.
                        int di = -1;
                        for (int q = 0; q < static_cast<int>(compsD.size()); ++q) {
                            if (compsD[q] == cd) {
                                di = q;
                                break;
                            }
                        }
                        if (di < 0) continue;

                        array<int,3> added = completeBipartiteEdgeColors(ca, cb);
                        add3(added, completeBipartiteEdgeColors(cc, cd));

                        for (const auto& te : targetE) {
                            const array<int,3> neededBC = sub3(te, added);
                            if (!nonnegative3(neededBC)) continue;
                            if (neededBC[0] + neededBC[1] + neededBC[2] != Ebc) continue;

                            const int e0 = neededBC[0];
                            const int e1 = neededBC[1];
                            const int ei =
                                e0 * (2 * Ebc - e0 + 3) / 2 + e1;
                            const size_t pos =
                                (bi * compsN.size() + ci) * static_cast<size_t>(edgeStates) + ei;

                            if (witness[pos] == NO_WITNESS) {
                                witness[pos] = static_cast<uint16_t>((ai << 8) | di);
                            }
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
        const auto itB = compIndex.find(encodeComposition(cb, n + 1));
        const auto itC = compIndex.find(encodeComposition(cc, n + 1));
        if (itB == compIndex.end() || itC == compIndex.end()) {
            throw runtime_error("composition index lookup failed");
        }

        const int e0 = eb[0];
        const int e1 = eb[1];
        const int ei = e0 * (2 * Ebc - e0 + 3) / 2 + e1;
        const int edgeStates = (Ebc + 1) * (Ebc + 2) / 2;

        const size_t pos =
            (static_cast<size_t>(itB->second) * compsN.size() + static_cast<size_t>(itC->second)) *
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

ThreeCordialResult find3CordialLabeling(const AlaInstance& A,
                                        const CompletionCache& cache) {
    const int n = A.n;
    array<int,3> bCount{0,0,0};
    array<int,3> cCount{0,0,0};
    vector<uint8_t> labelB(n,0), labelC(n,0);
    array<array<array<int,3>,3>,CAP> contribution{};
    ThreeCordialResult result;
    bool found = false;

    function<void(int,array<int,3>&)> enumC;
    function<void(int)> enumB;

    enumC = [&](int j, array<int,3>& eBC) {
        if (found) return;

        if (j == n) {
            array<int,3> countA{}, countD{};
            if (!cache.lookup(bCount, cCount, eBC, countA, countD)) return;

            array<int,3> v = bCount;
            add3(v, cCount);
            add3(v, countA);
            add3(v, countD);
            if (!balanced3(v)) return;

            array<int,3> e = eBC;
            add3(e, completeBipartiteEdgeColors(countA, bCount));
            add3(e, completeBipartiteEdgeColors(cCount, countD));
            if (!balanced3(e)) return;

            result.cordial = true;
            result.countA = countA;
            result.countD = countD;
            result.labelB = labelB;
            result.labelC = labelC;
            result.vertexCounts = v;
            result.edgeCounts = e;
            found = true;
            return;
        }

        for (int col = 0; col < 3 && !found; ++col) {
            labelC[j] = static_cast<uint8_t>(col);
            ++cCount[col];
            add3(eBC, contribution[j][col]);

            enumC(j + 1, eBC);

            add3(eBC, array<int,3>{
                -contribution[j][col][0],
                -contribution[j][col][1],
                -contribution[j][col][2]
            });
            --cCount[col];
        }
    };

    enumB = [&](int i) {
        if (found) return;

        if (i == n) {
            for (int j = 0; j < n; ++j) {
                for (int col = 0; col < 3; ++col) {
                    contribution[j][col] = {0,0,0};
                    for (int bi = 0; bi < n; ++bi) {
                        if ((A.G.rows[bi] >> j) & 1U) {
                            ++contribution[j][col][(labelB[bi] + col) % 3];
                        }
                    }
                }
            }

            array<int,3> eBC{0,0,0};
            enumC(0, eBC);
            return;
        }

        const int limit = (i == 0) ? 1 : 3;
        for (int col = 0; col < limit && !found; ++col) {
            labelB[i] = static_cast<uint8_t>(col);
            ++bCount[col];
            enumB(i + 1);
            --bCount[col];
        }
    };

    enumB(0);
    return result;
}

// --------------------------------------------------------------------------
// Materialization and concrete verification
// --------------------------------------------------------------------------

vector<uint8_t> materializeLabels(const AlaInstance& A,
                                  const ThreeCordialResult& r) {
    vector<uint8_t> label(A.N, 0);
    int pos = 0;

    for (int col = 0; col < 3; ++col) {
        for (int z = 0; z < r.countA[col]; ++z) {
            label[pos++] = static_cast<uint8_t>(col);
        }
    }

    for (int i = 0; i < A.n; ++i) {
        label[pos++] = r.labelB[i];
    }
    for (int i = 0; i < A.n; ++i) {
        label[pos++] = r.labelC[i];
    }

    pos = A.m + 2 * A.n;
    for (int col = 0; col < 3; ++col) {
        for (int z = 0; z < r.countD[col]; ++z) {
            label[pos++] = static_cast<uint8_t>(col);
        }
    }

    return label;
}

bool verifyConcrete(const AlaInstance& A,
                    const ThreeCordialResult& r,
                    string& why) {
    if (!r.cordial) {
        why = "concrete verification received a non-cordial result";
        return false;
    }

    if (r.labelB.size() != static_cast<size_t>(A.n) ||
        r.labelC.size() != static_cast<size_t>(A.n)) {
        why = "stored B/C label vector has wrong size";
        return false;
    }

    if (accumulate(r.countA.begin(), r.countA.end(), 0) != A.m ||
        accumulate(r.countD.begin(), r.countD.end(), 0) != A.k) {
        why = "A/D color counts have wrong totals";
        return false;
    }

    vector<uint8_t> labels;
    try {
        labels = materializeLabels(A, r);
    } catch (const exception& ex) {
        why = string("label materialization failed: ") + ex.what();
        return false;
    }

    if (labels.size() != static_cast<size_t>(A.N)) {
        why = "materialized labeling has wrong length";
        return false;
    }

    const auto vc = countColors(labels);
    const auto ec = edgeColorCounts(A, labels);

    if (!balanced3(vc)) {
        why = "vertex-color classes are not balanced";
        return false;
    }
    if (!balanced3(ec)) {
        why = "edge-color classes are not balanced";
        return false;
    }
    if (vc != r.vertexCounts) {
        why = "stored vertex counts disagree with direct counts";
        return false;
    }
    if (ec != r.edgeCounts) {
        why = "stored edge counts disagree with direct counts";
        return false;
    }

    // Direct total checks.
    if (accumulate(vc.begin(), vc.end(), 0) != A.N) {
        why = "vertex counts do not sum to |V|";
        return false;
    }
    if (accumulate(ec.begin(), ec.end(), 0) != static_cast<int>(A.edges.size())) {
        why = "edge counts do not sum to |E|";
        return false;
    }

    return true;
}

// --------------------------------------------------------------------------
// Independent full status verifier
//
// This does NOT use CompletionCache and does not call find3CordialLabeling.
// It directly enumerates all normalized B/C labelings (b1 fixed to 0), then
// directly enumerates every possible A and D color-count composition. That is
// exhaustive because all vertices inside A are twins, and likewise inside D:
// only their color counts affect either vertex balance or edge-color counts.
// --------------------------------------------------------------------------

bool independentStatusCheck(const AlaInstance& A,
                            bool expectedCordial,
                            ThreeCordialResult* witnessOut = nullptr) {
    const int n = A.n;
    const auto compsA = compositions3(A.m);
    const auto compsD = compositions3(A.k);
    vector<uint8_t> labelB(n,0), labelC(n,0);
    array<int,3> bCount{0,0,0}, cCount{0,0,0};
    bool found = false;

    // For a selected B-labeling, compute the contribution of each C vertex
    // to the BC edge-color counts for each possible C color.
    array<array<array<int,3>,3>,CAP> contrib{};

    function<bool(const array<int,3>&, const array<int,3>&,
                  const array<int,3>&)> checkAD =
        [&](const array<int,3>& bcVertex,
            const array<int,3>& eBC,
            const array<int,3>& /*unused*/) -> bool {
            for (const auto& ca : compsA) {
                for (const auto& cd : compsD) {
                    array<int,3> v = bcVertex;
                    add3(v, ca);
                    add3(v, cd);
                    if (!balanced3(v)) continue;

                    array<int,3> e = eBC;
                    add3(e, completeBipartiteEdgeColors(ca, bCount));
                    add3(e, completeBipartiteEdgeColors(cCount, cd));
                    if (!balanced3(e)) continue;

                    if (witnessOut) {
                        witnessOut->cordial = true;
                        witnessOut->countA = ca;
                        witnessOut->countD = cd;
                        witnessOut->labelB = labelB;
                        witnessOut->labelC = labelC;
                        witnessOut->vertexCounts = v;
                        witnessOut->edgeCounts = e;
                    }
                    return true;
                }
            }
            return false;
        };

    function<void(int,array<int,3>&)> enumC;
    function<void(int)> enumB;

    enumC = [&](int j, array<int,3>& eBC) {
        if (found) return;

        if (j == n) {
            const array<int,3> bcVertex{
                bCount[0] + cCount[0],
                bCount[1] + cCount[1],
                bCount[2] + cCount[2]
            };
            array<int,3> dummy{0,0,0};
            if (checkAD(bcVertex, eBC, dummy)) {
                found = true;
            }
            return;
        }

        for (int col = 0; col < 3 && !found; ++col) {
            labelC[j] = static_cast<uint8_t>(col);
            ++cCount[col];
            add3(eBC, contrib[j][col]);

            enumC(j + 1, eBC);

            add3(eBC, array<int,3>{
                -contrib[j][col][0],
                -contrib[j][col][1],
                -contrib[j][col][2]
            });
            --cCount[col];
        }
    };

    enumB = [&](int i) {
        if (found) return;

        if (i == n) {
            for (int j = 0; j < n; ++j) {
                for (int col = 0; col < 3; ++col) {
                    contrib[j][col] = {0,0,0};
                    for (int bi = 0; bi < n; ++bi) {
                        if ((A.G.rows[bi] >> j) & 1U) {
                            ++contrib[j][col][(labelB[bi] + col) % 3];
                        }
                    }
                }
            }

            array<int,3> eBC{0,0,0};
            enumC(0, eBC);
            return;
        }

        const int limit = (i == 0) ? 1 : 3;
        for (int col = 0; col < limit && !found; ++col) {
            labelB[i] = static_cast<uint8_t>(col);
            ++bCount[col];
            enumB(i + 1);
            --bCount[col];
        }
    };

    enumB(0);

    if (witnessOut && !found) witnessOut->cordial = false;
    return found == expectedCordial;
}

// --------------------------------------------------------------------------
// Output
// --------------------------------------------------------------------------

void writeLabeling(ostream& out,
                   const AlaInstance& A,
                   const ThreeCordialResult& r) {
    const auto labels = materializeLabels(A, r);
    out << "  Vertex labels:\n";
    for (int i = 0; i < A.N; ++i) {
        out << "    " << vertexName(i, A) << '=' << static_cast<int>(labels[i]);
        if (i + 1 < A.N) out << ", ";
    }
    out << "\n";
}

int main(int argc, char** argv) {
    int requestedThreads = 1;

    if (argc == 3 && string(argv[1]) == "--threads") {
        requestedThreads = stoi(argv[2]);
        if (requestedThreads < 1) {
            cerr << "ERROR: --threads must be >= 1\n";
            return 1;
        }
    } else if (argc != 1) {
        cerr << "Usage: " << argv[0] << " [--threads N]\n";
        return 1;
    }

    const string detailedFile = "ala_3_cordial_with_labelings.txt";
    const string summaryFile = "ala_3_cordial_results.txt";

    cerr << "Ala Z_3-cordial search, CAP=" << CAP
         << ", threads=" << requestedThreads << '\n';
    cerr << "Graph isomorphism: side-preserving only (B and C are not swapped).\n";
    cerr << "Final verifier: independent, no CompletionCache.\n";

    ofstream detailed(detailedFile), summary(summaryFile);
    if (!detailed || !summary) {
        cerr << "ERROR: cannot open output files.\n";
        return 1;
    }

    detailed << "Ala(m,G,k) 3-CORDIAL LABELING SEARCH\n";
    detailed << "=====================================\n\n";
    detailed << "Definition: f:V -> {0,1,2}; edge uv gets (f(u)+f(v)) mod 3.\n";
    detailed << "All 3 vertex-color classes and all 3 edge-color classes differ by at most 1.\n";
    detailed << "Parameter bounds: 1 <= m,k,n,t <= " << CAP << "\n";
    detailed << "Restrictions: m <= k, t < n\n";
    detailed << "G: all t-regular bipartite graphs up to side-preserving bipartite isomorphism.\n";
    detailed << "A and D are attached to the distinguished B and C sides respectively.\n\n";

    summary << "Ala(m,G,k) 3-CORDIALITY SUMMARY\n";
    summary << "==============================\n\n";
    summary << "Definition: f:V -> {0,1,2}; edge label=(f(u)+f(v)) mod 3.\n";
    summary << "Parameter bounds: 1 <= m,k,n,t <= " << CAP << "\n";
    summary << "Restrictions: m <= k, t < n\n";
    summary << "G: all t-regular bipartite graphs up to side-preserving bipartite isomorphism.\n\n";

    // Cache all graph classes.
    array<array<vector<BipartiteGraph>, CAP + 1>, CAP + 1> graphCache;

    cerr << "Generating non-isomorphic regular bipartite graphs...\n";
    for (int n = 2; n <= CAP; ++n) {
        for (int t = 1; t < n; ++t) {
            graphCache[n][t] = enumerateRegularBipartiteGraphs(n, t);
            cerr << "  n=" << n << ", t=" << t
                 << ": " << graphCache[n][t].size() << " side-preserving classes\n";
        }
    }

    long long totalInstances = 0;
    long long cordialInstances = 0;
    long long nonCordialInstances = 0;
    long long verifiedInstances = 0;

    // We keep every result so that a final pass can re-check all of them after
    // the main output generation has completed.
    vector<VerificationRecord> allRecords;

    for (int n = 2; n <= CAP; ++n) {
        for (int t = 1; t < n; ++t) {
            const auto& graphs = graphCache[n][t];
            if (graphs.empty()) continue;

            for (int m = 1; m <= CAP; ++m) {
                for (int k = m; k <= CAP; ++k) {
                    const int Ebc = n * t;
                    const CompletionCache cache(n, m, k, Ebc);

                    vector<ThreeCordialResult> results(graphs.size());
                    vector<bool> verified(graphs.size(), false);
                    atomic<size_t> nextIndex{0};
                    atomic<bool> failure{false};
                    mutex failureMutex;
                    string firstFailure;

                    auto worker = [&]() {
                        while (!failure.load()) {
                            const size_t gi = nextIndex.fetch_add(1);
                            if (gi >= graphs.size()) break;

                            AlaInstance A = buildAla(m, graphs[gi], k);
                            ThreeCordialResult r = find3CordialLabeling(A, cache);

                            // First verify any positive answer concretely.
                            string why;
                            if (r.cordial && !verifyConcrete(A, r, why)) {
                                lock_guard<mutex> lock(failureMutex);
                                if (!failure.load()) {
                                    firstFailure =
                                        "Concrete verification failed for m=" + to_string(m) +
                                        ", n=" + to_string(n) +
                                        ", k=" + to_string(k) +
                                        ", t=" + to_string(t) +
                                        ", G_class=" + to_string(gi + 1) +
                                        ": " + why;
                                }
                                failure = true;
                                break;
                            }

                            results[gi] = std::move(r);
                            verified[gi] = true;
                        }
                    };

                    const int useThreads =
                        min<int>(requestedThreads, max<size_t>(1, graphs.size()));
                    vector<thread> workers;
                    workers.reserve(useThreads);
                    for (int q = 0; q < useThreads; ++q) {
                        workers.emplace_back(worker);
                    }
                    for (auto& th : workers) th.join();

                    if (failure.load()) {
                        cerr << "FATAL: " << firstFailure << '\n';
                        return 2;
                    }

                    // Independent status verification for every graph class.
                    for (size_t gi = 0; gi < graphs.size(); ++gi) {
                        AlaInstance A = buildAla(m, graphs[gi], k);
                        const bool expected = results[gi].cordial;
                        ThreeCordialResult independentWitness;

                        if (!independentStatusCheck(
                                A, expected, expected ? &independentWitness : nullptr)) {
                            cerr << "FATAL: independent status verification failed for "
                                 << "m=" << m << ", n=" << n << ", k=" << k
                                 << ", t=" << t << ", G_class=" << (gi + 1) << '\n';
                            return 3;
                        }

                        // Positive answers are additionally checked against the
                        // independently discovered witness, not merely the main one.
                        if (expected) {
                            string why;
                            if (!verifyConcrete(A, independentWitness, why)) {
                                cerr << "FATAL: independent witness failed direct verification for "
                                     << "m=" << m << ", n=" << n << ", k=" << k
                                     << ", t=" << t << ", G_class=" << (gi + 1)
                                     << ": " << why << '\n';
                                return 4;
                            }
                        }

                        VerificationRecord rec;
                        rec.m = m;
                        rec.n = n;
                        rec.k = k;
                        rec.t = t;
                        rec.gClass = gi + 1;
                        rec.G = graphs[gi];
                        rec.result = results[gi];
                        allRecords.push_back(std::move(rec));

                        ++totalInstances;
                        ++verifiedInstances;
                        if (expected) ++cordialInstances;
                        else ++nonCordialInstances;
                    }
                }
            }
        }
    }

    // Write files only after every instance has passed the independent checks.
    summary << "TOTAL INSTANCES: " << totalInstances << '\n';
    summary << "CORDIAL: " << cordialInstances << '\n';
    summary << "NOT CORDIAL: " << nonCordialInstances << '\n';
    summary << "VERIFIED: " << verifiedInstances << "\n\n";

    detailed << "TOTAL INSTANCES: " << totalInstances << '\n';
    detailed << "CORDIAL: " << cordialInstances << '\n';
    detailed << "NOT CORDIAL: " << nonCordialInstances << '\n';
    detailed << "VERIFIED: " << verifiedInstances << "\n\n";

    for (size_t idx = 0; idx < allRecords.size(); ++idx) {
        const auto& rec = allRecords[idx];
        AlaInstance A = buildAla(rec.m, rec.G, rec.k);

        summary << "m=" << rec.m
                << ", n=" << rec.n
                << ", k=" << rec.k
                << ", t=" << rec.t
                << ", G_class=" << rec.gClass
                << ": " << (rec.result.cordial ? "CORDIAL" : "NOT CORDIAL")
                << '\n';

        detailed << "m=" << rec.m
                 << ", n=" << rec.n
                 << ", k=" << rec.k
                 << ", t=" << rec.t
                 << ", G_class=" << rec.gClass
                 << ": " << (rec.result.cordial ? "CORDIAL" : "NOT CORDIAL")
                 << '\n';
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
            writeLabeling(detailed, A, rec.result);
        }
        detailed << "\n";
    }

    // ----------------------------------------------------------------------
    // FINAL POST-WRITE VERIFICATION PASS
    // Reopen and verify the complete in-memory result set again. No output
    // line is trusted merely because it was produced earlier.
    // ----------------------------------------------------------------------
    cerr << "Running final verification pass over " << allRecords.size()
         << " recorded results...\n";

    for (size_t idx = 0; idx < allRecords.size(); ++idx) {
        const auto& rec = allRecords[idx];
        AlaInstance A = buildAla(rec.m, rec.G, rec.k);

        if (rec.result.cordial) {
            string why;
            if (!verifyConcrete(A, rec.result, why)) {
                cerr << "FINAL VERIFICATION FAILED at result " << (idx + 1)
                     << ": " << why << '\n';
                return 5;
            }
        }

        if (!independentStatusCheck(A, rec.result.cordial, nullptr)) {
            cerr << "FINAL VERIFICATION FAILED at result " << (idx + 1)
                 << ": independent status mismatch\n";
            return 6;
        }
    }

    cerr << "FINAL VERIFICATION PASSED: every recorded answer is correct.\n";
    cerr << "TOTAL INSTANCES: " << totalInstances << '\n';
    cerr << "CORDIAL: " << cordialInstances << '\n';
    cerr << "NOT CORDIAL: " << nonCordialInstances << '\n';

    return 0;
}
