#include <algorithm>
#include <array>
#include <atomic>
#include <cstdint>
#include <fstream>
#include <functional>
#include <iostream>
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
// Ala(m,G,k): exhaustive search for standard 3-cordial labelings.
//
// Vertex labels are in {0,1,2}.
// The induced edge label is EXACTLY
//
//     f*(uv) = |f(u) - f(v)| mod 3.
//
// No addition rule and no color permutation is used anywhere in this program.
//
// Graph family:
//   |A| = m, |B| = |C| = n, |D| = k
//   G is t-regular bipartite on B,C
//   A is complete to B
//   D is complete to C
//
// Search restrictions:
//   1 <= m <= k <= 7
//   2 <= n <= 7
//   1 <= t < n
//
// Every accepted result is checked directly from the explicit Ala edge list.
// A second independent verifier searches again without using the main cache.
// Two output files are always created in the working directory:
//   ala_3_cordial_with_labelings.txt
//   ala_3_cordial_results.txt
// ============================================================================

static constexpr int CAP = 7;
static constexpr uint16_t NO_WITNESS = 0xFFFFu;

static_assert(CAP >= 2 && CAP <= 7, "CAP must be between 2 and 7");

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

struct Result {
    bool cordial = false;
    array<int,3> countA{0,0,0};
    array<int,3> countD{0,0,0};
    vector<uint8_t> labelB;
    vector<uint8_t> labelC;
    array<int,3> vertexCounts{0,0,0};
    array<int,3> edgeCounts{0,0,0};
};

static bool balanced3(const array<int,3>& c) {
    return *max_element(c.begin(), c.end()) - *min_element(c.begin(), c.end()) <= 1;
}

static vector<array<int,3>> compositions3(int total) {
    vector<array<int,3>> out;
    out.reserve((total + 1) * (total + 2) / 2);
    for (int x = 0; x <= total; ++x) {
        for (int y = 0; y <= total - x; ++y) {
            out.push_back({x, y, total - x - y});
        }
    }
    return out;
}

static vector<array<int,3>> balancedTargets(int total) {
    const int q = total / 3;
    const int r = total % 3;
    vector<array<int,3>> out;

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

static array<int,3> add3(array<int,3> a, const array<int,3>& b) {
    for (int i = 0; i < 3; ++i) a[i] += b[i];
    return a;
}

static array<int,3> sub3(const array<int,3>& a, const array<int,3>& b) {
    return {a[0]-b[0], a[1]-b[1], a[2]-b[2]};
}

static bool nonnegative3(const array<int,3>& x) {
    return x[0] >= 0 && x[1] >= 0 && x[2] >= 0;
}

static int compositionId(const array<int,3>& x, int base) {
    return x[0] + base * (x[1] + base * x[2]);
}

// EXACT edge rule requested by the user:
//     edge color = abs(vertex_color_u - vertex_color_v) mod 3.
static constexpr int edgeColor(int uColor, int vColor) {
    return (uColor > vColor ? uColor - vColor : vColor - uColor) % 3;
}

static array<int,3> completeBipartiteAbsEdgeColors(const array<int,3>& left,
                                                    const array<int,3>& right) {
    array<int,3> e{0,0,0};
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            e[edgeColor(i,j)] += left[i] * right[j];
        }
    }
    return e;
}

// ---------------------------------------------------------------------------
// Exact side-preserving isomorphism for regular bipartite graph enumeration.
// ---------------------------------------------------------------------------

struct GraphInvariant {
    vector<uint8_t> rowProfile;
    vector<uint8_t> colProfile;

    bool operator==(const GraphInvariant& other) const {
        return rowProfile == other.rowProfile && colProfile == other.colProfile;
    }
};

struct GraphInvariantHash {
    size_t operator()(const GraphInvariant& x) const noexcept {
        size_t h = 1469598103934665603ULL;
        for (uint8_t v : x.rowProfile) {
            h ^= static_cast<size_t>(v + 1);
            h *= 1099511628211ULL;
        }
        h ^= 0x9e3779b97f4a7c15ULL;
        h *= 1099511628211ULL;
        for (uint8_t v : x.colProfile) {
            h ^= static_cast<size_t>(v + 1);
            h *= 1099511628211ULL;
        }
        return h;
    }
};

static GraphInvariant makeInvariant(const vector<uint32_t>& rows, int n) {
    GraphInvariant inv;
    inv.rowProfile.reserve(n * (n - 1));
    inv.colProfile.reserve(n * (n - 1));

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

static vector<vector<int>> rowCandidatesByProfile(const vector<uint32_t>& rows, int n) {
    vector<vector<int>> profiles(n);
    for (int i = 0; i < n; ++i) {
        vector<int> p;
        p.reserve(n - 1);
        for (int j = 0; j < n; ++j) {
            if (i == j) continue;
            p.push_back(__builtin_popcount(rows[i] & rows[j]));
        }
        sort(p.begin(), p.end());
        profiles[i] = move(p);
    }
    return profiles;
}

static bool exactSidePreservingIsomorphic(const BipartiteGraph& A,
                                          const BipartiteGraph& B) {
    if (A.n != B.n || A.t != B.t) return false;
    const int n = A.n;

    if (!(makeInvariant(A.rows,n) == makeInvariant(B.rows,n))) return false;

    const auto profA = rowCandidatesByProfile(A.rows,n);
    const auto profB = rowCandidatesByProfile(B.rows,n);

    vector<vector<int>> candidates(n);
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            if (profA[i] == profB[j]) candidates[i].push_back(j);
        }
        if (candidates[i].empty()) return false;
    }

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
        vector<uint32_t> transformedCols(n,0);
        vector<uint32_t> targetCols(n,0);

        for (int c = 0; c < n; ++c) {
            uint32_t mask = 0;
            for (int r = 0; r < n; ++r) {
                if ((A.rows[r] >> c) & 1U) mask |= (1U << mapAtoB[r]);
            }
            transformedCols[c] = mask;
        }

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

static vector<BipartiteGraph> enumerateRegularBipartiteGraphs(int n, int t) {
    if (t > n / 2) {
        const auto base = enumerateRegularBipartiteGraphs(n, n-t);
        const uint32_t fullMask = (1U << n) - 1U;
        vector<BipartiteGraph> result;
        result.reserve(base.size());
        for (const auto& G : base) {
            BipartiteGraph H;
            H.n = n;
            H.t = t;
            H.rows.resize(n);
            for (int r = 0; r < n; ++r) H.rows[r] = fullMask ^ G.rows[r];
            result.push_back(move(H));
        }
        return result;
    }

    vector<uint32_t> rowPatterns;
    function<void(int,int,uint32_t)> choose = [&](int start,int left,uint32_t mask) {
        if (left == 0) {
            rowPatterns.push_back(mask);
            return;
        }
        for (int c = start; c <= n-left; ++c) {
            choose(c+1,left-1,mask | (1U << c));
        }
    };
    choose(0,t,0);
    sort(rowPatterns.begin(),rowPatterns.end());

    unordered_map<GraphInvariant, vector<BipartiteGraph>, GraphInvariantHash> buckets;
    vector<BipartiteGraph> result;
    vector<uint32_t> rows(n,0);
    array<int,7> colDeg{};

    auto feasible = [&](int rowsUsed) -> bool {
        const int remainingRows = n - rowsUsed;
        int deficit = 0;
        for (int c = 0; c < n; ++c) {
            if (colDeg[c] > t) return false;
            if (colDeg[c] + remainingRows < t) return false;
            deficit += t - colDeg[c];
        }
        return deficit == remainingRows*t;
    };

    function<void(int,int)> generate = [&](int r,int firstPattern) {
        if (!feasible(r)) return;

        if (r == n) {
            for (int c = 0; c < n; ++c) {
                if (colDeg[c] != t) return;
            }

            BipartiteGraph candidate{n,t,rows};
            const auto inv = makeInvariant(candidate.rows,n);
            auto& reps = buckets[inv];
            for (const auto& rep : reps) {
                if (exactSidePreservingIsomorphic(candidate,rep)) return;
            }
            reps.push_back(candidate);
            result.push_back(move(candidate));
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
            for (int c = 0; c < n; ++c) {
                if ((pat >> c) & 1U) ++colDeg[c];
            }
            generate(r+1,pi); // nondecreasing row masks quotient B permutations
            for (int c = 0; c < n; ++c) {
                if ((pat >> c) & 1U) --colDeg[c];
            }
        }
    };

    generate(0,0);
    sort(result.begin(), result.end(), [](const auto& a,const auto& b){ return a.rows < b.rows; });
    return result;
}

// ---------------------------------------------------------------------------
// Explicit Ala graph construction and direct checks.
// ---------------------------------------------------------------------------

static AlaInstance buildAla(int m,const BipartiteGraph& G,int k) {
    AlaInstance A;
    A.m = m;
    A.n = G.n;
    A.k = k;
    A.t = G.t;
    A.G = G;
    A.N = m + 2*G.n + k;
    A.edges.reserve(m*G.n + G.n*G.t + k*G.n);

    for (int a = 0; a < m; ++a)
        for (int b = 0; b < G.n; ++b)
            A.edges.emplace_back(a,m+b);

    for (int b = 0; b < G.n; ++b) {
        uint32_t mask = G.rows[b];
        while (mask) {
            const int c = __builtin_ctz(mask);
            mask &= mask - 1U;
            A.edges.emplace_back(m+b,m+G.n+c);
        }
    }

    for (int c = 0; c < G.n; ++c)
        for (int d = 0; d < k; ++d)
            A.edges.emplace_back(m+G.n+c,m+2*G.n+d);

    return A;
}

static array<int,3> countColors(const vector<uint8_t>& labels) {
    array<int,3> c{0,0,0};
    for (uint8_t x : labels) {
        if (x > 2) throw runtime_error("invalid vertex label");
        ++c[x];
    }
    return c;
}

static array<int,3> edgeColorCounts(const AlaInstance& A,const vector<uint8_t>& labels) {
    array<int,3> e{0,0,0};
    for (const auto& [u,v] : A.edges) {
        ++e[edgeColor(labels[u],labels[v])];
    }
    return e;
}

static string vertexName(int v,const AlaInstance& A) {
    if (v < A.m) return "a" + to_string(v+1);
    if (v < A.m+A.n) return "b" + to_string(v-A.m+1);
    if (v < A.m+2*A.n) return "c" + to_string(v-A.m-A.n+1);
    return "d" + to_string(v-A.m-2*A.n+1);
}

static string matrixString(const BipartiteGraph& G) {
    ostringstream out;
    for (int r = 0; r < G.n; ++r) {
        for (int c = 0; c < G.n; ++c) {
            out << (((G.rows[r] >> c) & 1U) ? '1' : '0');
            if (c+1 < G.n) out << ' ';
        }
        if (r+1 < G.n) out << '\n';
    }
    return out.str();
}

// ---------------------------------------------------------------------------
// Completion cache.
// ---------------------------------------------------------------------------

class CompletionCache {
public:
    int n = 0, m = 0, k = 0, Ebc = 0;
    int edgeStates = 0;
    vector<array<int,3>> compsN, compsA, compsD;
    unordered_map<int,int> compIndex;
    vector<uint16_t> witness;

    static int edgeStateIndex(int E,int e0,int e1) {
        if (e0 < 0 || e1 < 0 || e0 + e1 > E) return -1;
        // Row e0 contains E-e0+1 possibilities for e1.
        // offset(e0) = sum_{r=0}^{e0-1}(E-r+1)
        const int offset = e0*(E+1) - e0*(e0-1)/2;
        return offset + e1;
    }

    CompletionCache(int n_,int m_,int k_,int Ebc_)
        : n(n_),m(m_),k(k_),Ebc(Ebc_) {
        compsN = compositions3(n);
        compsA = compositions3(m);
        compsD = compositions3(k);

        for (int i = 0; i < static_cast<int>(compsN.size()); ++i)
            compIndex.emplace(compositionId(compsN[i],n+1),i);

        edgeStates = (Ebc+1)*(Ebc+2)/2;
        witness.assign(compsN.size()*compsN.size()*static_cast<size_t>(edgeStates),NO_WITNESS);

        vector<int> dIndex((k+1)*(k+1),-1);
        for (int i = 0; i < static_cast<int>(compsD.size()); ++i)
            dIndex[compsD[i][0]*(k+1)+compsD[i][1]] = i;

        const auto targetV = balancedTargets(m+2*n+k);
        const auto targetE = balancedTargets(m*n + k*n + Ebc);

        for (size_t bi = 0; bi < compsN.size(); ++bi) {
            const auto& cb = compsN[bi];
            for (size_t ci = 0; ci < compsN.size(); ++ci) {
                const auto& cc = compsN[ci];
                const array<int,3> bcVertices{
                    cb[0]+cc[0], cb[1]+cc[1], cb[2]+cc[2]
                };

                for (const auto& tv : targetV) {
                    const auto needAD = sub3(tv,bcVertices);
                    if (!nonnegative3(needAD) ||
                        needAD[0]+needAD[1]+needAD[2] != m+k) continue;

                    for (int ai = 0; ai < static_cast<int>(compsA.size()); ++ai) {
                        const auto& ca = compsA[ai];
                        const auto cd = sub3(needAD,ca);
                        if (!nonnegative3(cd) || cd[0]+cd[1]+cd[2] != k) continue;

                        const int di = dIndex[cd[0]*(k+1)+cd[1]];
                        if (di < 0) continue;

                        auto added = completeBipartiteAbsEdgeColors(ca,cb);
                        added = add3(added,completeBipartiteAbsEdgeColors(cc,cd));

                        for (const auto& te : targetE) {
                            const auto needBC = sub3(te,added);
                            if (!nonnegative3(needBC) ||
                                needBC[0]+needBC[1]+needBC[2] != Ebc) continue;

                            const int ei = edgeStateIndex(Ebc,needBC[0],needBC[1]);
                            if (ei < 0) continue;

                            const size_t pos =
                                (bi*compsN.size()+ci)*static_cast<size_t>(edgeStates)+ei;

                            if (witness[pos] == NO_WITNESS)
                                witness[pos] = static_cast<uint16_t>((ai << 8) | di);
                        }
                    }
                }
            }
        }
    }

    bool lookup(const array<int,3>& cb,const array<int,3>& cc,const array<int,3>& eb,
                array<int,3>& countA,array<int,3>& countD) const {
        const auto ib = compIndex.find(compositionId(cb,n+1));
        const auto ic = compIndex.find(compositionId(cc,n+1));
        if (ib == compIndex.end() || ic == compIndex.end()) return false;

        const int ei = edgeStateIndex(Ebc,eb[0],eb[1]);
        if (ei < 0) return false;

        const size_t pos =
            (static_cast<size_t>(ib->second)*compsN.size()+static_cast<size_t>(ic->second))*
            static_cast<size_t>(edgeStates)+ei;

        const uint16_t w = witness[pos];
        if (w == NO_WITNESS) return false;

        const int ai = (w >> 8) & 0xFF;
        const int di = w & 0xFF;
        countA = compsA[ai];
        countD = compsD[di];
        return true;
    }
};

// ---------------------------------------------------------------------------
// Main DP solver.
// ---------------------------------------------------------------------------

struct CState {
    int c0 = 0;
    int c1 = 0;
    int e0 = 0;
    int e1 = 0;
    uint32_t code = 0;
};

static uint64_t stateKey(int c0,int c1,int e0,int e1) {
    return static_cast<uint64_t>(c0)
         | (static_cast<uint64_t>(c1) << 4)
         | (static_cast<uint64_t>(e0) << 8)
         | (static_cast<uint64_t>(e1) << 16);
}

static array<int,3> decodeEdgeCounts(int processed,int t,int e0,int e1) {
    return {e0,e1,processed*t-e0-e1};
}

static Result findCordial(const AlaInstance& A,const CompletionCache& cache) {
    const int n = A.n;
    const int t = A.t;

    Result result;
    result.labelB.assign(n,0);
    result.labelC.assign(n,0);

    vector<uint8_t> b(n,0);
    array<int,3> bCount{0,0,0};

    auto tryCurrentB = [&]() -> bool {
        array<array<array<int,3>,3>,7> contrib{};

        for (int j = 0; j < n; ++j) {
            for (int ccol = 0; ccol < 3; ++ccol) {
                contrib[j][ccol] = {0,0,0};
                for (int bi = 0; bi < n; ++bi) {
                    if ((A.G.rows[bi] >> j) & 1U)
                        ++contrib[j][ccol][edgeColor(b[bi],ccol)];
                }
            }
        }

        vector<CState> states;
        states.push_back({0,0,0,0,0});

        for (int j = 0; j < n; ++j) {
            unordered_map<uint64_t,uint32_t> bestCode;
            bestCode.reserve(states.size()*3+16);
            vector<CState> next;
            next.reserve(states.size()*3);

            for (const auto& s : states) {
                for (int col = 0; col < 3; ++col) {
                    CState z;
                    z.c0 = s.c0 + (col == 0);
                    z.c1 = s.c1 + (col == 1);
                    z.e0 = s.e0 + contrib[j][col][0];
                    z.e1 = s.e1 + contrib[j][col][1];
                    z.code = s.code | (static_cast<uint32_t>(col) << (2*j));

                    if (z.e0 + z.e1 > (j+1)*t) continue;
                    const int e2 = (j+1)*t-z.e0-z.e1;
                    if (e2 < 0) continue;

                    const uint64_t key = stateKey(z.c0,z.c1,z.e0,z.e1);
                    if (bestCode.emplace(key,z.code).second)
                        next.push_back(z);
                }
            }

            states.swap(next);
            if (states.empty()) return false;
        }

        const array<int,3> cb{bCount[0],bCount[1],bCount[2]};

        for (const auto& s : states) {
            const array<int,3> cc{s.c0,s.c1,n-s.c0-s.c1};
            const auto eb = decodeEdgeCounts(n,t,s.e0,s.e1);

            array<int,3> ca{}, cd{};
            if (!cache.lookup(cb,cc,eb,ca,cd)) continue;

            const auto vc = add3(add3(cb,cc),add3(ca,cd));
            if (!balanced3(vc)) continue;

            auto ec = eb;
            ec = add3(ec,completeBipartiteAbsEdgeColors(ca,cb));
            ec = add3(ec,completeBipartiteAbsEdgeColors(cc,cd));
            if (!balanced3(ec)) continue;

            vector<uint8_t> cLabels(n,0);
            for (int j = 0; j < n; ++j)
                cLabels[j] = static_cast<uint8_t>((s.code >> (2*j)) & 3U);

            result.cordial = true;
            result.countA = ca;
            result.countD = cd;
            result.labelB = b;
            result.labelC = move(cLabels);
            result.vertexCounts = vc;
            result.edgeCounts = ec;
            return true;
        }
        return false;
    };

    function<bool(int,bool)> enumB = [&](int i,bool seenNonzero) -> bool {
        if (i == n) return tryCurrentB();

        if (i == 0) {
            b[0] = 0;
            ++bCount[0];
            const bool ok = enumB(1,false);
            --bCount[0];
            return ok;
        }

        for (int col = 0; col < 3; ++col) {
            if (!seenNonzero && col == 2) continue; // fix global negation symmetry
            b[i] = static_cast<uint8_t>(col);
            ++bCount[col];
            if (enumB(i+1,seenNonzero || col != 0)) return true;
            --bCount[col];
        }
        return false;
    };

    enumB(0,false);
    return result;
}

// ---------------------------------------------------------------------------
// Materialization and direct concrete verification.
// ---------------------------------------------------------------------------

static vector<uint8_t> materializeLabels(const AlaInstance& A,const Result& r) {
    vector<uint8_t> labels(A.N,0);
    int pos = 0;

    for (int col = 0; col < 3; ++col)
        for (int i = 0; i < r.countA[col]; ++i)
            labels[pos++] = static_cast<uint8_t>(col);

    for (int i = 0; i < A.n; ++i) labels[pos++] = r.labelB[i];
    for (int i = 0; i < A.n; ++i) labels[pos++] = r.labelC[i];

    pos = A.m + 2*A.n;
    for (int col = 0; col < 3; ++col)
        for (int i = 0; i < r.countD[col]; ++i)
            labels[pos++] = static_cast<uint8_t>(col);

    return labels;
}

static bool verifyWitness(const AlaInstance& A,const Result& r,string& why) {
    if (!r.cordial) {
        why = "result is not marked cordial";
        return false;
    }

    if (r.labelB.size() != static_cast<size_t>(A.n) ||
        r.labelC.size() != static_cast<size_t>(A.n)) {
        why = "B/C label length mismatch";
        return false;
    }

    if (accumulate(r.countA.begin(),r.countA.end(),0) != A.m ||
        accumulate(r.countD.begin(),r.countD.end(),0) != A.k) {
        why = "A/D color-count totals are wrong";
        return false;
    }

    const auto labels = materializeLabels(A,r);
    if (labels.size() != static_cast<size_t>(A.N)) {
        why = "wrong total label count";
        return false;
    }

    const auto vc = countColors(labels);
    const auto ec = edgeColorCounts(A,labels);

    if (!balanced3(vc)) {
        why = "vertex classes are not balanced";
        return false;
    }
    if (!balanced3(ec)) {
        why = "edge classes are not balanced";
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
    if (accumulate(vc.begin(),vc.end(),0) != A.N) {
        why = "vertex total mismatch";
        return false;
    }
    if (accumulate(ec.begin(),ec.end(),0) != static_cast<int>(A.edges.size())) {
        why = "edge total mismatch";
        return false;
    }

    return true;
}

// ---------------------------------------------------------------------------
// Independent final verifier.
// It does not use CompletionCache or findCordial.
// ---------------------------------------------------------------------------

static bool independentCheck(const AlaInstance& A,bool expected,Result* witnessOut) {
    const int n = A.n;
    const int t = A.t;
    const auto compsA = compositions3(A.m);
    const auto compsD = compositions3(A.k);

    vector<uint8_t> b(n,0);
    array<int,3> bCount{0,0,0};

    auto tryCurrentB = [&]() -> bool {
        array<array<array<int,3>,3>,7> contrib{};

        for (int j = 0; j < n; ++j) {
            for (int col = 0; col < 3; ++col) {
                contrib[j][col] = {0,0,0};
                for (int bi = 0; bi < n; ++bi) {
                    if ((A.G.rows[bi] >> j) & 1U)
                        ++contrib[j][col][edgeColor(b[bi],col)];
                }
            }
        }

        struct S {
            int c0,c1,e0,e1;
            uint32_t code;
        };

        vector<S> states{{0,0,0,0,0}};

        for (int j = 0; j < n; ++j) {
            unordered_set<uint64_t> seen;
            vector<S> next;
            next.reserve(states.size()*3);
            seen.reserve(states.size()*3+16);

            for (const auto& s : states) {
                for (int col = 0; col < 3; ++col) {
                    S z{
                        s.c0 + (col == 0),
                        s.c1 + (col == 1),
                        s.e0 + contrib[j][col][0],
                        s.e1 + contrib[j][col][1],
                        s.code | (static_cast<uint32_t>(col) << (2*j))
                    };
                    const uint64_t key = stateKey(z.c0,z.c1,z.e0,z.e1);
                    if (seen.insert(key).second) next.push_back(z);
                }
            }
            states.swap(next);
        }

        const array<int,3> cb{bCount[0],bCount[1],bCount[2]};

        for (const auto& s : states) {
            const array<int,3> cc{s.c0,s.c1,n-s.c0-s.c1};
            const auto eb = decodeEdgeCounts(n,t,s.e0,s.e1);

            vector<uint8_t> c(n,0);
            for (int j = 0; j < n; ++j)
                c[j] = static_cast<uint8_t>((s.code >> (2*j)) & 3U);

            for (const auto& ca : compsA) {
                for (const auto& cd : compsD) {
                    auto vc = add3(add3(cb,cc),add3(ca,cd));
                    if (!balanced3(vc)) continue;

                    auto ec = eb;
                    ec = add3(ec,completeBipartiteAbsEdgeColors(ca,cb));
                    ec = add3(ec,completeBipartiteAbsEdgeColors(cc,cd));
                    if (!balanced3(ec)) continue;

                    if (witnessOut != nullptr) {
                        witnessOut->cordial = true;
                        witnessOut->countA = ca;
                        witnessOut->countD = cd;
                        witnessOut->labelB = b;
                        witnessOut->labelC = c;
                        witnessOut->vertexCounts = vc;
                        witnessOut->edgeCounts = ec;
                    }
                    return true;
                }
            }
        }
        return false;
    };

    function<bool(int,bool)> enumB = [&](int i,bool seenNonzero) -> bool {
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
    return found == expected;
}

// ---------------------------------------------------------------------------
// Output helpers.
// ---------------------------------------------------------------------------

static void writeWitness(ostream& out,const AlaInstance& A,const Result& r) {
    const auto labels = materializeLabels(A,r);

    out << "  Vertex class counts: ["
        << r.vertexCounts[0] << ", "
        << r.vertexCounts[1] << ", "
        << r.vertexCounts[2] << "]\n";

    out << "  Edge class counts: ["
        << r.edgeCounts[0] << ", "
        << r.edgeCounts[1] << ", "
        << r.edgeCounts[2] << "]\n";

    out << "  Vertex labels:\n";
    for (int i = 0; i < A.N; ++i) {
        out << "    " << vertexName(i,A) << '=' << static_cast<int>(labels[i]);
        if (i+1 < A.N) out << ",";
    }
    out << "\n";

    out << "  Edge labels (|f(u)-f(v)| mod 3):\n";
    for (const auto& [u,v] : A.edges) {
        out << "    " << vertexName(u,A) << '-' << vertexName(v,A)
            << " -> " << edgeColor(labels[u],labels[v]) << '\n';
    }
}

static int parseThreads(int argc,char** argv) {
    int threads = 1;
    for (int i = 1; i < argc; ++i) {
        const string arg = argv[i];
        if (arg == "--threads") {
            if (i+1 >= argc) throw runtime_error("--threads requires an integer");
            threads = stoi(argv[++i]);
            if (threads < 1) throw runtime_error("--threads must be >= 1");
        } else if (arg == "--graph-only") {
            // handled by main
        } else {
            throw runtime_error("unknown argument: " + arg);
        }
    }
    return threads;
}

// ---------------------------------------------------------------------------
// Main
// ---------------------------------------------------------------------------

int main(int argc,char** argv) {
    try {
        bool graphOnly = false;
        for (int i = 1; i < argc; ++i) {
            if (string(argv[i]) == "--graph-only") graphOnly = true;
        }

        const int threads = parseThreads(argc,argv);

        cerr << "Ala 3-CORDIAL exhaustive search, CAP=" << CAP
             << ", threads=" << threads << '\n';
        cerr << "Edge rule: f*(uv) = |f(u)-f(v)| mod 3\n";
        cerr << "Restrictions: 1 <= m <= k <= 7, 2 <= n <= 7, 1 <= t < n\n";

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

        // Open/truncate both output files BEFORE the expensive search starts.
        ofstream detailed("ala_3_cordial_with_labelings.txt",ios::out|ios::trunc);
        ofstream summary("ala_3_cordial_results.txt",ios::out|ios::trunc);
        if (!detailed.is_open() || !summary.is_open()) {
            throw runtime_error(
                "cannot create output files in the current directory: "
                "ala_3_cordial_with_labelings.txt / ala_3_cordial_results.txt");
        }

        detailed << "Ala(m,G,k) 3-CORDIAL LABELING SEARCH\n"
                 << "=====================================\n\n"
                 << "Definition: f:V -> {0,1,2}\n"
                 << "Edge rule: f*(uv) = |f(u)-f(v)| mod 3\n"
                 << "All 3 vertex classes and all 3 edge classes differ by at most 1.\n"
                 << "Restrictions: 1 <= m <= k <= 7, 2 <= n <= 7, 1 <= t < n.\n"
                 << "B and C are distinguished; graphs are side-preserving isomorphism classes.\n\n";

        summary << "Ala(m,G,k) 3-CORDIALITY SUMMARY\n"
                << "==============================\n\n"
                << "Edge rule: f*(uv) = |f(u)-f(v)| mod 3\n"
                << "Restrictions: 1 <= m <= k <= 7, 2 <= n <= 7, 1 <= t < n.\n"
                << "B and C are distinguished; graphs are side-preserving isomorphism classes.\n\n";

        struct Record {
            int m = 0, n = 0, k = 0, t = 0;
            size_t gClass = 0;
            BipartiteGraph G;
            Result result;
        };

        vector<Record> records;
        long long total = 0;
        long long cordial = 0;
        long long nonCordial = 0;

        for (int n = 2; n <= CAP; ++n) {
            for (int t = 1; t < n; ++t) {
                const auto& graphs = graphCache[n][t];
                if (graphs.empty()) continue;

                for (int m = 1; m <= CAP; ++m) {
                    for (int k = m; k <= CAP; ++k) {
                        const int Ebc = n*t;
                        const CompletionCache cache(n,m,k,Ebc);

                        vector<Result> results(graphs.size());
                        atomic<size_t> next{0};
                        atomic<bool> failed{false};
                        mutex failureMutex;
                        string failureReason;

                        const int useThreads = min<int>(threads,max<size_t>(1,graphs.size()));
                        vector<thread> workers;
                        workers.reserve(useThreads);

                        auto worker = [&]() {
                            while (!failed.load(memory_order_relaxed)) {
                                const size_t gi = next.fetch_add(1,memory_order_relaxed);
                                if (gi >= graphs.size()) break;

                                const AlaInstance A = buildAla(m,graphs[gi],k);
                                Result r = findCordial(A,cache);

                                if (r.cordial) {
                                    string why;
                                    if (!verifyWitness(A,r,why)) {
                                        lock_guard<mutex> lock(failureMutex);
                                        if (!failed.load()) {
                                            failureReason =
                                                "main concrete verification failed for m=" + to_string(m) +
                                                ", n=" + to_string(n) +
                                                ", k=" + to_string(k) +
                                                ", t=" + to_string(t) +
                                                ", G_class=" + to_string(gi+1) +
                                                ": " + why;
                                        }
                                        failed.store(true);
                                        break;
                                    }
                                }

                                results[gi] = move(r);
                            }
                        };

                        for (int q = 0; q < useThreads; ++q)
                            workers.emplace_back(worker);
                        for (auto& th : workers) th.join();

                        if (failed.load()) throw runtime_error(failureReason);

                        for (size_t gi = 0; gi < graphs.size(); ++gi) {
                            const AlaInstance A = buildAla(m,graphs[gi],k);
                            const bool expected = results[gi].cordial;

                            Result independentWitness;
                            if (!independentCheck(A,expected,expected ? &independentWitness : nullptr)) {
                                throw runtime_error(
                                    "independent status verification failed for m=" + to_string(m) +
                                    ", n=" + to_string(n) +
                                    ", k=" + to_string(k) +
                                    ", t=" + to_string(t) +
                                    ", G_class=" + to_string(gi+1));
                            }

                            if (expected) {
                                string why;
                                if (!verifyWitness(A,independentWitness,why)) {
                                    throw runtime_error("independent witness failed: " + why);
                                }
                            }

                            records.push_back({m,n,k,t,gi+1,graphs[gi],results[gi]});
                            ++total;
                            if (expected) ++cordial;
                            else ++nonCordial;
                        }
                    }
                }
            }
        }

        summary << "TOTAL INSTANCES: " << total << '\n'
                << "3-CORDIAL: " << cordial << '\n'
                << "NOT 3-CORDIAL: " << nonCordial << '\n'
                << "VERIFIED: " << total << "\n\n";

        detailed << "TOTAL INSTANCES: " << total << '\n'
                 << "3-CORDIAL: " << cordial << '\n'
                 << "NOT 3-CORDIAL: " << nonCordial << '\n'
                 << "VERIFIED: " << total << "\n\n";

        for (const auto& rec : records) {
            const AlaInstance A = buildAla(rec.m,rec.G,rec.k);
            const char* status = rec.result.cordial ? "3-CORDIAL" : "NOT 3-CORDIAL";

            summary << "m=" << rec.m
                    << ", n=" << rec.n
                    << ", k=" << rec.k
                    << ", t=" << rec.t
                    << ", G_class=" << rec.gClass
                    << ": " << status << '\n';

            detailed << "m=" << rec.m
                     << ", n=" << rec.n
                     << ", k=" << rec.k
                     << ", t=" << rec.t
                     << ", G_class=" << rec.gClass
                     << ": " << status << '\n';

            detailed << "  G adjacency matrix (rows B, columns C):\n"
                     << matrixString(rec.G) << '\n';

            if (rec.result.cordial)
                writeWitness(detailed,A,rec.result);

            detailed << '\n';
        }

        detailed.flush();
        summary.flush();

        // Final pass after output generation.
        cerr << "FINAL VERIFICATION: checking " << records.size() << " recorded results...\n";
        for (const auto& rec : records) {
            const AlaInstance A = buildAla(rec.m,rec.G,rec.k);

            if (rec.result.cordial) {
                string why;
                if (!verifyWitness(A,rec.result,why))
                    throw runtime_error("FINAL VERIFICATION FAILED: " + why);
            }

            if (!independentCheck(A,rec.result.cordial,nullptr))
                throw runtime_error("FINAL STATUS VERIFICATION FAILED");
        }

        detailed << "FINAL VERIFICATION PASSED.\n";
        summary << "FINAL VERIFICATION PASSED.\n";
        detailed.flush();
        summary.flush();

        cerr << "FINAL VERIFICATION PASSED.\n"
             << "TOTAL INSTANCES: " << total << '\n'
             << "3-CORDIAL: " << cordial << '\n'
             << "NOT 3-CORDIAL: " << nonCordial << '\n'
             << "Output files:\n"
             << "  ala_3_cordial_with_labelings.txt\n"
             << "  ala_3_cordial_results.txt\n";

        return 0;
    }
    catch (const exception& ex) {
        cerr << "ERROR: " << ex.what() << '\n';
        return 1;
    }
}
