#include <algorithm>
#include <array>
#include <cstdint>
#include <fstream>
#include <functional>
#include <iostream>
#include <numeric>
#include <sstream>
#include <string>
#include <unordered_set>
#include <vector>

using namespace std;

// ============================================================
// Ala(m,G,k) cordial-labeling search
//
// Parameter bounds:
//   1 <= m,k,n,t <= 7
// Paper restrictions:
//   m <= k
//   t < n
//
// G is a t-regular bipartite graph with parts B,C, |B|=|C|=n.
// We enumerate all such G up to bipartite graph isomorphism.
//
// Important optimization for n <= 7:
//   For a fixed ordering of the rows, the lexicographically smallest
//   column permutation is obtained by sorting the column vectors
//   lexicographically. Therefore canonicalization needs O(n!) row
//   permutations rather than O((n!)^2) row/column permutations.
//
// Important optimization for cordiality:
//   A and D have no internal edges and are joined completely to B
//   and C respectively. For a fixed binary labeling of B and C,
//   only the NUMBER of 1-labels in A and D matters. Thus we enumerate
//   all 2^(2n) labelings of B,C and all possible counts in A,D, rather
//   than all 2^(m+2n+k) labelings of the complete Ala graph.
//
// Output files (unchanged):
//   ala_cordial_with_labelings.txt
//   ala_cordial_results.txt
// ============================================================

struct BipartiteGraph {
    int n = 0;
    int t = 0;
    vector<uint32_t> rows; // row i: n-bit mask of neighbors in C
};

struct AlaInstance {
    int m = 0, n = 0, k = 0, t = 0;
    BipartiteGraph G;
    int N = 0;
    vector<pair<int,int>> edges;
};

struct CordialResult {
    bool cordial = false;
    // Counts of ones in A and D plus masks for B and C.
    int onesA = 0;
    int onesD = 0;
    uint32_t maskB = 0;
    uint32_t maskC = 0;
    int vertexZero = 0, vertexOne = 0;
    int edgeZero = 0, edgeOne = 0;
};

vector<vector<int>> allPermutations(int n) {
    vector<int> p(n);
    iota(p.begin(), p.end(), 0);
    vector<vector<int>> perms;
    do perms.push_back(p);
    while (next_permutation(p.begin(), p.end()));
    return perms;
}

// Canonical bipartite form under permutations of the two sides and
// optional interchange of the two sides.
// For each row permutation, sort column vectors lexicographically.
string canonicalBipartite(const vector<uint32_t>& rows,
                          int n,
                          const vector<vector<int>>& perms) {
    // rows are already treated as an unordered multiset by the generator.
    // Therefore only column permutations need to be considered in each
    // orientation.
    auto canonicalOrientation = [&](const vector<uint32_t>& M) -> uint64_t {
        uint64_t best = UINT64_MAX;

        for (const auto& cp : perms) {
            vector<uint32_t> transformed(n);
            for (int r = 0; r < n; ++r) {
                uint32_t old = M[r];
                uint32_t nw = 0;
                for (int j = 0; j < n; ++j) {
                    if ((old >> cp[j]) & 1U) nw |= (1U << j);
                }
                transformed[r] = nw;
            }

            sort(transformed.begin(), transformed.end());

            uint64_t code = 0;
            for (int r = 0; r < n; ++r) {
                code = (code << n) | transformed[r];
            }
            if (code < best) best = code;
        }
        return best;
    };

    uint64_t a = canonicalOrientation(rows);

    vector<uint32_t> transposed(n, 0);
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
            if ((rows[j] >> i) & 1U)
                transposed[i] |= (1U << j);

    uint64_t b = canonicalOrientation(transposed);
    uint64_t key = min(a, b);

    // Encode the 36-bit-or-less key as a fixed 9-byte string so it is a
    // convenient unordered_set key.
    string out(8, '\0');
    for (int i = 0; i < 8; ++i)
        out[i] = static_cast<char>((key >> (8 * i)) & 0xFFU);
    return out;
}

vector<BipartiteGraph> enumerateRegularBipartiteGraphs(int n, int t) {
    // Complementation gives a bijection between t-regular and
    // (n-t)-regular bipartite graphs and preserves bipartite isomorphism.
    // For n=7 this avoids repeating the expensive canonical generation
    // for t > n/2.
    if (t > n / 2) {
        const auto base = enumerateRegularBipartiteGraphs(n, n - t);
        vector<BipartiteGraph> result;
        result.reserve(base.size());
        const uint32_t fullMask = (1U << n) - 1U;
        for (const auto& G : base) {
            BipartiteGraph H;
            H.n = n;
            H.t = t;
            H.rows.resize(n);
            for (int i = 0; i < n; ++i)
                H.rows[i] = fullMask ^ G.rows[i];
            result.push_back(H);
        }
        return result;
    }

    vector<uint32_t> rowPatterns;
    function<void(int,int,uint32_t)> choose = [&](int start, int left, uint32_t mask) {
        if (left == 0) {
            rowPatterns.push_back(mask);
            return;
        }
        for (int j = start; j <= n - left; ++j)
            choose(j + 1, left - 1, mask | (1U << j));
    };
    choose(0, t, 0);
    sort(rowPatterns.begin(), rowPatterns.end());

    const auto perms = allPermutations(n);
    unordered_set<string> seen;
    vector<BipartiteGraph> result;
    vector<uint32_t> rows(n, 0);
    array<int, 7> colDeg{};

    // Rows are generated in nondecreasing order. This removes all row
    // permutations before canonicalization, substantially reducing work
    // for n=6.
    function<void(int,int)> gen = [&](int r, int firstPattern) {
        if (r == n) {
            for (int j = 0; j < n; ++j)
                if (colDeg[j] != t) return;

            string key = canonicalBipartite(rows, n, perms);
            if (seen.insert(key).second)
                result.push_back({n, t, rows});
            return;
        }

        for (int p = firstPattern; p < static_cast<int>(rowPatterns.size()); ++p) {
            uint32_t pat = rowPatterns[p];
            bool ok = true;
            for (int j = 0; j < n; ++j) {
                if ((pat >> j) & 1U) {
                    if (colDeg[j] >= t) { ok = false; break; }
                }
            }
            if (!ok) continue;

            rows[r] = pat;
            for (int j = 0; j < n; ++j)
                if ((pat >> j) & 1U) ++colDeg[j];

            gen(r + 1, p);

            for (int j = 0; j < n; ++j)
                if ((pat >> j) & 1U) --colDeg[j];
        }
    };

    gen(0, 0);

    sort(result.begin(), result.end(), [](const BipartiteGraph& a, const BipartiteGraph& b) {
        return a.rows < b.rows;
    });
    return result;
}

AlaInstance buildAla(int m, const BipartiteGraph& G, int k) {
    AlaInstance A;
    A.m = m; A.n = G.n; A.k = k; A.t = G.t; A.G = G;
    A.N = m + 2 * G.n + k;

    for (int a = 0; a < m; ++a)
        for (int i = 0; i < G.n; ++i)
            A.edges.emplace_back(a, m + i);

    for (int i = 0; i < G.n; ++i) {
        for (int j = 0; j < G.n; ++j) {
            if ((G.rows[i] >> j) & 1U)
                A.edges.emplace_back(m + i, m + G.n + j);
        }
    }

    for (int j = 0; j < G.n; ++j)
        for (int d = 0; d < k; ++d)
            A.edges.emplace_back(m + G.n + j, m + 2 * G.n + d);

    return A;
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

int countCut(const BipartiteGraph& G, uint32_t maskB, uint32_t maskC) {
    int e1 = 0;
    for (int i = 0; i < G.n; ++i) {
        int bi = (maskB >> i) & 1U;
        uint32_t nbr = G.rows[i];
        for (int j = 0; j < G.n; ++j) {
            if ((nbr >> j) & 1U) {
                int cj = (maskC >> j) & 1U;
                if (bi != cj) ++e1;
            }
        }
    }
    return e1;
}

CordialResult findCordialLabeling(const AlaInstance& A) {
    const int n = A.n;
    const int totalEdges = static_cast<int>(A.edges.size());

    // Enumerate B and C labels only. Then A/D matter solely by their
    // counts of 1-labels.
    const uint32_t totalBC = 1U << (2 * n);
    const int bMaskBits = n;
    const int sizeA = A.m;
    const int sizeD = A.k;

    vector<int> popB(1U << n), popC(1U << n);
    for (uint32_t x = 1; x < (1U << n); ++x) {
        popB[x] = popB[x >> 1] + (x & 1U);
        popC[x] = popC[x >> 1] + (x & 1U);
    }

    for (uint32_t combined = 0; combined < totalBC; ++combined) {
        uint32_t maskB = combined & ((1U << n) - 1U);
        uint32_t maskC = combined >> bMaskBits;

        const int onesB = popB[maskB];
        const int onesC = popC[maskC];
        const int cutBC = countCut(A.G, maskB, maskC);

        // In A-B, edge-label 1 count is:
        // ones(A)*zeros(B) + zeros(A)*ones(B).
        // In C-D, similarly.
        for (int onesA = 0; onesA <= sizeA; ++onesA) {
            const int zerosA = sizeA - onesA;
            const int cutAB = onesA * (n - onesB) + zerosA * onesB;

            for (int onesD = 0; onesD <= sizeD; ++onesD) {
                const int zerosD = sizeD - onesD;
                const int vertexOne = onesA + onesB + onesC + onesD;
                const int vertexZero = A.N - vertexOne;

                if (abs(vertexZero - vertexOne) > 1) continue;

                const int cutCD = onesC * zerosD + (n - onesC) * onesD;
                const int edgeOne = cutAB + cutBC + cutCD;
                const int edgeZero = totalEdges - edgeOne;

                if (abs(edgeZero - edgeOne) <= 1) {
                    return {true, onesA, onesD, maskB, maskC,
                            vertexZero, vertexOne, edgeZero, edgeOne};
                }
            }
        }
    }

    return {};
}

uint32_t buildGroupMaskA(int onesA) {
    return onesA == 0 ? 0U : ((1U << onesA) - 1U);
}

void writeLabeling(ostream& out, const AlaInstance& A, const CordialResult& r) {
    out << "  Vertex labels:\n";

    out << "    A: ";
    uint32_t maskA = buildGroupMaskA(r.onesA);
    for (int i = 0; i < A.m; ++i) {
        out << vertexName(i, A) << '=' << ((maskA >> i) & 1U);
        if (i + 1 < A.m) out << ", ";
    }
    out << "\n";

    out << "    B: ";
    for (int i = 0; i < A.n; ++i) {
        int v = A.m + i;
        out << vertexName(v, A) << '=' << ((r.maskB >> i) & 1U);
        if (i + 1 < A.n) out << ", ";
    }
    out << "\n";

    out << "    C: ";
    for (int i = 0; i < A.n; ++i) {
        int v = A.m + A.n + i;
        out << vertexName(v, A) << '=' << ((r.maskC >> i) & 1U);
        if (i + 1 < A.n) out << ", ";
    }
    out << "\n";

    out << "    D: ";
    uint32_t maskD = buildGroupMaskA(r.onesD);
    for (int i = 0; i < A.k; ++i) {
        int v = A.m + 2 * A.n + i;
        out << vertexName(v, A) << '=' << ((maskD >> i) & 1U);
        if (i + 1 < A.k) out << ", ";
    }
    out << "\n";
}



// ============================================================
// Verification layer
//
// Every answer written to the output files is checked before it is
// written. For a CORDIAL answer, we reconstruct the exact 0/1 labeling
// and independently recompute all vertex/edge counts from the graph.
// For a NOT CORDIAL answer, we independently exhaust the exact reduced
// search space (all B,C bit assignments and all possible numbers of 1s
// in A,D), and require that no valid cordial labeling exists.
// ============================================================

vector<int> materializeLabels(const AlaInstance& A, const CordialResult& r) {
    vector<int> label(A.N, 0);

    uint32_t maskA = buildGroupMaskA(r.onesA);
    uint32_t maskD = buildGroupMaskA(r.onesD);

    for (int i = 0; i < A.m; ++i)
        label[i] = (maskA >> i) & 1U;
    for (int i = 0; i < A.n; ++i)
        label[A.m + i] = (r.maskB >> i) & 1U;
    for (int i = 0; i < A.n; ++i)
        label[A.m + A.n + i] = (r.maskC >> i) & 1U;
    for (int i = 0; i < A.k; ++i)
        label[A.m + 2 * A.n + i] = (maskD >> i) & 1U;

    return label;
}

bool verifyConcreteCordialLabeling(const AlaInstance& A,
                                   const CordialResult& r,
                                   string& why) {
    if (!r.cordial) {
        why = "internal error: concrete-label verification called for NOT CORDIAL result";
        return false;
    }

    if (r.onesA < 0 || r.onesA > A.m || r.onesD < 0 || r.onesD > A.k) {
        why = "onesA/onesD outside valid ranges";
        return false;
    }

    uint32_t fullMask = (1U << A.n) - 1U;
    if ((r.maskB & ~fullMask) != 0U || (r.maskC & ~fullMask) != 0U) {
        why = "B/C mask contains bits outside the n vertices";
        return false;
    }

    const vector<int> label = materializeLabels(A, r);

    int ones = 0;
    for (int x : label) {
        if (x != 0 && x != 1) {
            why = "a vertex received a label other than 0 or 1";
            return false;
        }
        ones += x;
    }
    const int zeros = A.N - ones;

    int edgeOne = 0;
    for (const auto& [u, v] : A.edges) {
        if (label[u] != label[v]) ++edgeOne;
    }
    const int edgeZero = static_cast<int>(A.edges.size()) - edgeOne;

    if (abs(zeros - ones) > 1) {
        why = "vertex label classes are not balanced";
        return false;
    }
    if (abs(edgeZero - edgeOne) > 1) {
        why = "induced edge label classes are not balanced";
        return false;
    }

    if (r.vertexZero != zeros || r.vertexOne != ones ||
        r.edgeZero != edgeZero || r.edgeOne != edgeOne) {
        why = "stored counts do not match recomputed counts";
        return false;
    }

    return true;
}

bool independentlyVerifyNotCordial(const AlaInstance& A) {
    const int n = A.n;
    const int totalEdges = static_cast<int>(A.edges.size());
    const uint32_t sideMask = (1U << n) - 1U;

    // This is an exhaustive mathematical check over every possible
    // labeling, compressed only by the fact that vertices inside A are
    // twins and vertices inside D are twins. For a fixed B/C labeling,
    // every possible binary labeling of A is represented by onesA, and
    // every possible labeling of D by onesD.
    const uint32_t totalBC = 1U << (2 * n);

    for (uint32_t combined = 0; combined < totalBC; ++combined) {
        const uint32_t maskB = combined & sideMask;
        const uint32_t maskC = (combined >> n) & sideMask;

        const int onesB = __builtin_popcount(maskB);
        const int onesC = __builtin_popcount(maskC);

        int edgeBCOne = 0;
        for (int i = 0; i < n; ++i) {
            const int bi = (maskB >> i) & 1U;
            uint32_t nbr = A.G.rows[i];
            while (nbr) {
                const int j = __builtin_ctz(nbr);
                nbr &= nbr - 1U;
                const int cj = (maskC >> j) & 1U;
                if (bi != cj) ++edgeBCOne;
            }
        }

        for (int onesA = 0; onesA <= A.m; ++onesA) {
            const int zerosA = A.m - onesA;
            const int edgeABOne = onesA * (n - onesB) + zerosA * onesB;

            for (int onesD = 0; onesD <= A.k; ++onesD) {
                const int zerosD = A.k - onesD;
                const int totalVertexOne = onesA + onesB + onesC + onesD;
                const int totalVertexZero = A.N - totalVertexOne;

                if (abs(totalVertexZero - totalVertexOne) > 1)
                    continue;

                const int edgeCDOne = onesC * zerosD + (n - onesC) * onesD;
                const int edgeOne = edgeABOne + edgeBCOne + edgeCDOne;
                const int edgeZero = totalEdges - edgeOne;

                if (abs(edgeZero - edgeOne) <= 1)
                    return false; // A valid cordial labeling exists.
            }
        }
    }

    return true;
}

bool verifyResult(const AlaInstance& A, const CordialResult& r, string& why) {
    if (r.cordial)
        return verifyConcreteCordialLabeling(A, r, why);

    if (!independentlyVerifyNotCordial(A)) {
        why = "result says NOT CORDIAL, but exhaustive verification found a cordial labeling";
        return false;
    }

    return true;
}

int main() {
    constexpr int CAP = 7;
    const string detailedFile = "ala_cordial_with_labelings.txt";
    const string summaryFile  = "ala_cordial_results.txt";

    ofstream detailed(detailedFile);
    ofstream summary(summaryFile);
    if (!detailed || !summary) {
        cerr << "ERROR: Could not open output files.\n";
        return 1;
    }

    detailed << "Ala(m,G,k) CORDIAL LABELING SEARCH\n";
    detailed << "====================================\n\n";
    detailed << "Parameter bounds: 1 <= m,k,n,t <= " << CAP << "\n";
    detailed << "Paper restrictions: m <= k, t < n\n";
    detailed << "G: all t-regular bipartite graphs on B,C, |B|=|C|=n, up to bipartite isomorphism\n";
    detailed << "Cordial: binary vertex labels with balanced vertex and induced edge label classes.\n\n";

    summary << "Ala(m,G,k) CORDIALITY SUMMARY\n";
    summary << "=============================\n\n";
    summary << "Parameter bounds: 1 <= m,k,n,t <= " << CAP << "\n";
    summary << "Paper restrictions: m <= k, t < n\n";
    summary << "G: all t-regular bipartite graphs up to bipartite isomorphism\n\n";

    long long totalInstances = 0, cordialInstances = 0, nonCordialInstances = 0;
    array<array<vector<BipartiteGraph>, 8>, 8> graphCache;

    cerr << "Generating non-isomorphic regular bipartite graphs...\n";
    for (int n = 1; n <= CAP; ++n) {
        for (int t = 1; t <= CAP; ++t) {
            if (t < n) {
                graphCache[n][t] = enumerateRegularBipartiteGraphs(n, t);
                cerr << "  n=" << n << ", t=" << t
                     << ": " << graphCache[n][t].size() << " classes\n";
            }
        }
    }

    for (int n = 1; n <= CAP; ++n) {
        for (int t = 1; t <= CAP; ++t) {
            if (t >= n) continue;
            const auto& graphs = graphCache[n][t];

            for (int m = 1; m <= CAP; ++m) {
                for (int k = m; k <= CAP; ++k) {
                    for (size_t gIndex = 0; gIndex < graphs.size(); ++gIndex) {
                        AlaInstance A = buildAla(m, graphs[gIndex], k);
                        CordialResult result = findCordialLabeling(A);

                        string verificationError;
                        if (!verifyResult(A, result, verificationError)) {
                            cerr << "FATAL VERIFICATION FAILURE at instance "
                                 << (totalInstances + 1) << ": "
                                 << verificationError << "\n";
                            return 2;
                        }

                        ++totalInstances;
                        if (result.cordial) ++cordialInstances;
                        else ++nonCordialInstances;

                        detailed << "------------------------------------------------------------\n";
                        detailed << "Instance " << totalInstances << "\n";
                        detailed << "Parameters: m=" << m
                                 << ", n=" << n
                                 << ", k=" << k
                                 << ", t=" << t << "\n";
                        detailed << "G isomorphism class: " << (gIndex + 1)
                                 << " / " << graphs.size() << "\n";
                        detailed << "|V(Ala)| = " << A.N
                                 << ", |E(Ala)| = " << A.edges.size() << "\n";
                        detailed << "G adjacency matrix (rows B, columns C):\n";
                        detailed << matrixString(graphs[gIndex]) << "\n";
                        detailed << "Result: " << (result.cordial ? "CORDIAL" : "NOT CORDIAL") << "\n";

                        if (result.cordial) {
                            detailed << "  Vertex labels: |V0|=" << result.vertexZero
                                     << ", |V1|=" << result.vertexOne << "\n";
                            detailed << "  Edge labels:   |E0|=" << result.edgeZero
                                     << ", |E1|=" << result.edgeOne << "\n";
                            writeLabeling(detailed, A, result);
                        }
                        detailed << "\n";

                        summary << "m=" << m
                                << ", n=" << n
                                << ", k=" << k
                                << ", t=" << t
                                << ", G_class=" << (gIndex + 1)
                                << "/" << graphs.size()
                                << ": "
                                << (result.cordial ? "CORDIAL" : "NOT CORDIAL")
                                << "\n";

                        if ((totalInstances % 1000) == 0) {
                            cout << "Processed " << totalInstances
                                 << " instances. Cordial=" << cordialInstances
                                 << ", Not cordial=" << nonCordialInstances << '\n';
                        }
                    }
                }
            }
        }
    }

    detailed << "============================================================\n";
    detailed << "TOTAL INSTANCES: " << totalInstances << "\n";
    detailed << "CORDIAL:         " << cordialInstances << "\n";
    detailed << "NOT CORDIAL:     " << nonCordialInstances << "\n";

    summary << "\n============================================================\n";
    summary << "TOTAL INSTANCES: " << totalInstances << "\n";
    summary << "CORDIAL:         " << cordialInstances << "\n";
    summary << "NOT CORDIAL:     " << nonCordialInstances << "\n";
    summary << "VERIFICATION:    PASSED FOR EVERY INSTANCE WRITTEN\n";

    cout << "Finished.\n";
    cout << "Instances tested: " << totalInstances << "\n";
    cout << "Cordial:         " << cordialInstances << "\n";
    cout << "Not cordial:     " << nonCordialInstances << "\n";
    cout << "Verification:    PASSED FOR EVERY INSTANCE\n";
    cout << "Detailed output: " << detailedFile << "\n";
    cout << "Summary output:  " << summaryFile << "\n";
    return 0;
}
