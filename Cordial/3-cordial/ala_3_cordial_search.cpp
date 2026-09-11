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
// Ala(m,G,k) 3-cordial-labeling search
//
// Standard Z_3-cordial definition:
//   f : V -> {0,1,2}
//   edge uv gets label (f(u)+f(v)) mod 3.
//   Vertex and edge label-class sizes must differ by at most 1.
//
// Parameter bounds:
//   1 <= m,k,n,t <= 7
// Paper restrictions:
//   m <= k
//   t < n
//
// G is a t-regular bipartite graph with parts B,C, |B|=|C|=n.
// All such G are enumerated up to bipartite isomorphism.
//
// Output files:
//   ala_3_cordial_with_labelings.txt
//   ala_3_cordial_results.txt
// ============================================================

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
    BipartiteGraph G;
    ThreeCordialResult result;
};

vector<vector<int>> allPermutations(int n) {
    vector<int> p(n);
    iota(p.begin(), p.end(), 0);
    vector<vector<int>> perms;
    do perms.push_back(p);
    while (next_permutation(p.begin(), p.end()));
    return perms;
}

string canonicalBipartite(const vector<uint32_t>& rows,
                          int n,
                          const vector<vector<int>>& perms) {
    auto canonicalOrientation = [&](const vector<uint32_t>& M) -> uint64_t {
        uint64_t best = UINT64_MAX;

        for (const auto& cp : perms) {
            vector<uint32_t> transformed(n);
            for (int r = 0; r < n; ++r) {
                uint32_t old = M[r];
                uint32_t nw = 0;
                for (int j = 0; j < n; ++j)
                    if ((old >> cp[j]) & 1U) nw |= (1U << j);
                transformed[r] = nw;
            }

            sort(transformed.begin(), transformed.end());
            uint64_t code = 0;
            for (int r = 0; r < n; ++r)
                code = (code << n) | transformed[r];
            best = min(best, code);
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

    string out(8, '\0');
    for (int i = 0; i < 8; ++i)
        out[i] = static_cast<char>((key >> (8 * i)) & 0xFFU);
    return out;
}

vector<BipartiteGraph> enumerateRegularBipartiteGraphs(int n, int t) {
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
    array<int,7> colDeg{};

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
                if ((pat >> j) & 1U && colDeg[j] >= t) {
                    ok = false;
                    break;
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

    sort(result.begin(), result.end(), [](const auto& a, const auto& b) {
        return a.rows < b.rows;
    });
    return result;
}

AlaInstance buildAla(int m, const BipartiteGraph& G, int k) {
    AlaInstance A;
    A.m = m;
    A.n = G.n;
    A.k = k;
    A.t = G.t;
    A.G = G;
    A.N = m + 2 * G.n + k;

    for (int a = 0; a < m; ++a)
        for (int i = 0; i < G.n; ++i)
            A.edges.emplace_back(a, m + i);

    for (int i = 0; i < G.n; ++i)
        for (int j = 0; j < G.n; ++j)
            if ((G.rows[i] >> j) & 1U)
                A.edges.emplace_back(m + i, m + G.n + j);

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

array<int,3> countColors(const vector<uint8_t>& labels) {
    array<int,3> c{0,0,0};
    for (uint8_t x : labels) ++c[x];
    return c;
}

bool balanced3(const array<int,3>& c) {
    return (*max_element(c.begin(), c.end()) - *min_element(c.begin(), c.end())) <= 1;
}

array<int,3> edgeColorCounts(const AlaInstance& A,
                             const vector<uint8_t>& label) {
    array<int,3> ec{0,0,0};
    for (const auto& [u,v] : A.edges)
        ++ec[(label[u] + label[v]) % 3];
    return ec;
}

// Number of edge labels produced by A-B from the color count vectors.
array<int,3> completeBipartiteEdgeColors(const array<int,3>& left,
                                          const array<int,3>& right) {
    array<int,3> e{0,0,0};
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            e[(i + j) % 3] += left[i] * right[j];
    return e;
}

void add3(array<int,3>& a, const array<int,3>& b) {
    for (int i = 0; i < 3; ++i) a[i] += b[i];
}

vector<array<int,3>> compositions3(int total) {
    vector<array<int,3>> out;
    for (int x = 0; x <= total; ++x)
        for (int y = 0; y <= total - x; ++y)
            out.push_back({x, y, total - x - y});
    return out;
}

ThreeCordialResult find3CordialLabeling(const AlaInstance& A) {
    const int n = A.n;
    const uint32_t totalBC = [&]() {
        uint32_t total = 1;
        for (int i = 0; i < 2 * n; ++i) total *= 3U;
        return total;
    }();

    const auto compsA = compositions3(A.m);
    const auto compsD = compositions3(A.k);

    // Base-3 enumeration of B and C labels.
    for (uint32_t code = 0; code < totalBC; ++code) {
        uint32_t x = code;
        vector<uint8_t> b(n), c(n);
        array<int,3> cb{0,0,0}, cc{0,0,0};

        for (int i = 0; i < n; ++i) {
            b[i] = static_cast<uint8_t>(x % 3U);
            x /= 3U;
            ++cb[b[i]];
        }
        for (int i = 0; i < n; ++i) {
            c[i] = static_cast<uint8_t>(x % 3U);
            x /= 3U;
            ++cc[c[i]];
        }

        const array<int,3> vertexBC{cb[0] + cc[0], cb[1] + cc[1], cb[2] + cc[2]};

        // Compute B-C induced edge counts.
        array<int,3> eBC{0,0,0};
        for (int i = 0; i < n; ++i) {
            uint32_t nbr = A.G.rows[i];
            while (nbr) {
                int j = __builtin_ctz(nbr);
                nbr &= nbr - 1U;
                ++eBC[(b[i] + c[j]) % 3];
            }
        }

        for (const auto& ca : compsA) {
            array<int,3> vertexABC = vertexBC;
            add3(vertexABC, ca);
            if (*max_element(vertexABC.begin(), vertexABC.end()) > A.N) continue;

            for (const auto& cd : compsD) {
                array<int,3> vc = vertexABC;
                add3(vc, cd);
                if (!balanced3(vc)) continue;

                const array<int,3> eAB = completeBipartiteEdgeColors(ca, cb);
                const array<int,3> eCD = completeBipartiteEdgeColors(cc, cd);

                array<int,3> ec = eBC;
                add3(ec, eAB);
                add3(ec, eCD);

                if (!balanced3(ec)) continue;

                return {true, ca, cd, b, c, vc, ec};
            }
        }
    }

    return {};
}

vector<int> materializeLabels(const AlaInstance& A, const ThreeCordialResult& r) {
    vector<int> label(A.N, 0);
    int pos = 0;
    for (int col = 0; col < 3; ++col)
        for (int z = 0; z < r.countA[col]; ++z)
            label[pos++] = col;

    for (int i = 0; i < A.n; ++i) label[pos++] = r.labelB[i];
    for (int i = 0; i < A.n; ++i) label[pos++] = r.labelC[i];

    pos = A.m + 2 * A.n;
    int dPos = 0;
    for (int col = 0; col < 3; ++col)
        for (int z = 0; z < r.countD[col]; ++z)
            label[pos + dPos++] = col;

    return label;
}

bool verifyConcrete(const AlaInstance& A, const ThreeCordialResult& r, string& why) {
    if (!r.cordial) {
        why = "concrete verification called for NOT CORDIAL result";
        return false;
    }
    if (r.labelB.size() != static_cast<size_t>(A.n) ||
        r.labelC.size() != static_cast<size_t>(A.n)) {
        why = "B/C labeling vector has incorrect size";
        return false;
    }
    if (accumulate(r.countA.begin(), r.countA.end(), 0) != A.m ||
        accumulate(r.countD.begin(), r.countD.end(), 0) != A.k) {
        why = "A/D color counts do not sum to group sizes";
        return false;
    }
    for (int x : r.countA) if (x < 0) { why = "negative A count"; return false; }
    for (int x : r.countD) if (x < 0) { why = "negative D count"; return false; }
    for (uint8_t x : r.labelB) if (x > 2) { why = "invalid B label"; return false; }
    for (uint8_t x : r.labelC) if (x > 2) { why = "invalid C label"; return false; }

    vector<int> label = materializeLabels(A, r);
    auto vc = countColors([&]() {
        vector<uint8_t> tmp(label.begin(), label.end());
        return tmp;
    }());
    auto ec = edgeColorCounts(A, vector<uint8_t>(label.begin(), label.end()));

    if (!balanced3(vc)) { why = "vertex classes are not balanced"; return false; }
    if (!balanced3(ec)) { why = "edge classes are not balanced"; return false; }
    if (vc != r.vertexCounts || ec != r.edgeCounts) {
        why = "stored counts do not match recomputed counts";
        return false;
    }
    return true;
}

bool independentlyVerifyNotCordial(const AlaInstance& A) {
    const int n = A.n;
    uint32_t totalBC = 1;
    for (int i = 0; i < 2 * n; ++i) totalBC *= 3U;
    const auto compsA = compositions3(A.m);
    const auto compsD = compositions3(A.k);

    for (uint32_t code = 0; code < totalBC; ++code) {
        uint32_t x = code;
        vector<uint8_t> b(n), c(n);
        array<int,3> cb{0,0,0}, cc{0,0,0};
        for (int i = 0; i < n; ++i) {
            b[i] = x % 3U; x /= 3U; ++cb[b[i]];
        }
        for (int i = 0; i < n; ++i) {
            c[i] = x % 3U; x /= 3U; ++cc[c[i]];
        }

        array<int,3> eBC{0,0,0};
        for (int i = 0; i < n; ++i) {
            uint32_t nbr = A.G.rows[i];
            while (nbr) {
                int j = __builtin_ctz(nbr);
                nbr &= nbr - 1U;
                ++eBC[(b[i] + c[j]) % 3];
            }
        }

        for (const auto& ca : compsA) {
            array<int,3> vc = {cb[0] + cc[0] + ca[0],
                               cb[1] + cc[1] + ca[1],
                               cb[2] + cc[2] + ca[2]};
            for (const auto& cd : compsD) {
                array<int,3> vcc = vc;
                add3(vcc, cd);
                if (!balanced3(vcc)) continue;

                array<int,3> ec = eBC;
                add3(ec, completeBipartiteEdgeColors(ca, cb));
                add3(ec, completeBipartiteEdgeColors(cc, cd));
                if (balanced3(ec)) return false;
            }
        }
    }
    return true;
}

bool finalVerificationPass(const vector<VerificationRecord>& records) {
    cerr << "Running final independent verification pass over "
         << records.size() << " recorded answers...\n";

    for (size_t idx = 0; idx < records.size(); ++idx) {
        const auto& rec = records[idx];
        AlaInstance A = buildAla(rec.m, rec.G, rec.k);

        if (rec.result.cordial) {
            string why;
            if (!verifyConcrete(A, rec.result, why)) {
                cerr << "FINAL VERIFICATION FAILED: instance " << (idx + 1)
                     << " (m=" << rec.m << ", n=" << rec.n
                     << ", k=" << rec.k << ", t=" << rec.t
                     << ", G rows=";
                for (size_t i = 0; i < rec.G.rows.size(); ++i) {
                    cerr << rec.G.rows[i]
                         << (i + 1 == rec.G.rows.size() ? "]" : ",");
                    if (i == 0) cerr << "[";
                }
                cerr << "): " << (why.empty() ? "invalid cordial labeling" : why) << '\n';
                return false;
            }

            // Independently verify that the recorded CORDIAL status is true
            // by searching from scratch with the exact solver.
            ThreeCordialResult independent = find3CordialLabeling(A);
            if (!independent.cordial) {
                cerr << "FINAL VERIFICATION FAILED: instance " << (idx + 1)
                     << " was reported 3-CORDIAL, but an independent search found no cordial labeling.\n";
                return false;
            }
        } else {
            // Independently prove non-cordiality using the exhaustive reduced
            // search over all B,C colorings and all A,D color-count vectors.
            if (!independentlyVerifyNotCordial(A)) {
                cerr << "FINAL VERIFICATION FAILED: instance " << (idx + 1)
                     << " was reported NOT 3-CORDIAL, but a cordial labeling was found.\n";
                return false;
            }
        }
    }

    cerr << "FINAL VERIFICATION PASSED: every recorded answer is correct.\n";
    return true;
}

void writeLabeling(ostream& out, const AlaInstance& A, const ThreeCordialResult& r) {
    vector<int> label = materializeLabels(A, r);
    out << "  Vertex labels:\n";
    for (int i = 0; i < A.N; ++i) {
        out << "    " << vertexName(i, A) << '=' << label[i];
        if (i + 1 < A.N) out << ", ";
    }
    out << "\n";
}

int main() {
    constexpr int CAP = 7;
    const string detailedFile = "ala_3_cordial_with_labelings.txt";
    const string summaryFile = "ala_3_cordial_results.txt";

    ofstream detailed(detailedFile), summary(summaryFile);
    if (!detailed || !summary) {
        cerr << "ERROR: could not open output files.\n";
        return 1;
    }

    detailed << "Ala(m,G,k) 3-CORDIAL LABELING SEARCH\n";
    detailed << "=======================================\n\n";
    detailed << "Definition: f:V -> {0,1,2}; edge uv gets (f(u)+f(v)) mod 3.\n";
    detailed << "Both vertex and edge color classes must differ by at most 1.\n";
    detailed << "Parameter bounds: 1 <= m,k,n,t <= " << CAP << "\n";
    detailed << "Restrictions: m <= k, t < n\n";
    detailed << "G: all t-regular bipartite graphs up to bipartite isomorphism.\n\n";

    summary << "Ala(m,G,k) 3-CORDIALITY SUMMARY\n";
    summary << "===============================\n\n";
    summary << "Definition: Z_3-cordial; edge label=(f(u)+f(v)) mod 3.\n";
    summary << "Parameter bounds: 1 <= m,k,n,t <= " << CAP << "\n";
    summary << "Restrictions: m <= k, t < n\n\n";

    long long totalInstances = 0, cordialInstances = 0, nonCordialInstances = 0;
    array<array<vector<BipartiteGraph>,8>,8> graphCache;
    vector<VerificationRecord> records;

    records.reserve(10000);

    cerr << "Generating non-isomorphic regular bipartite graphs...\n";
    for (int n = 1; n <= CAP; ++n) {
        for (int t = 1; t < n; ++t) {
            graphCache[n][t] = enumerateRegularBipartiteGraphs(n,t);
            cerr << "  n=" << n << ", t=" << t << ": "
                 << graphCache[n][t].size() << " classes\n";
        }
    }

    for (int n = 1; n <= CAP; ++n) {
        for (int t = 1; t < n; ++t) {
            const auto& graphs = graphCache[n][t];
            for (int m = 1; m <= CAP; ++m) {
                for (int k = m; k <= CAP; ++k) {
                    for (size_t gi = 0; gi < graphs.size(); ++gi) {
                        AlaInstance A = buildAla(m, graphs[gi], k);
                        ThreeCordialResult r = find3CordialLabeling(A);

                        string why;
                        bool ok = r.cordial ? verifyConcrete(A,r,why)
                                            : independentlyVerifyNotCordial(A);
                        if (!ok) {
                            if (why.empty()) why = "independent NOT-CORDIAL verification failed";
                            cerr << "FATAL VERIFICATION FAILURE at instance "
                                 << (totalInstances+1) << ": " << why << '\n';
                            return 2;
                        }

                        records.push_back({m, n, k, t, graphs[gi], r});

                        ++totalInstances;
                        if (r.cordial) ++cordialInstances;
                        else ++nonCordialInstances;

                        detailed << "------------------------------------------------------------\n";
                        detailed << "Instance " << totalInstances << '\n';
                        detailed << "Parameters: m=" << m << ", n=" << n
                                 << ", k=" << k << ", t=" << t << '\n';
                        detailed << "G isomorphism class: " << (gi+1)
                                 << " / " << graphs.size() << '\n';
                        detailed << "|V(Ala)| = " << A.N
                                 << ", |E(Ala)| = " << A.edges.size() << '\n';
                        detailed << "G adjacency matrix (rows B, columns C):\n";
                        detailed << matrixString(graphs[gi]) << '\n';
                        detailed << "Result: " << (r.cordial ? "3-CORDIAL" : "NOT 3-CORDIAL") << '\n';
                        if (r.cordial) {
                            detailed << "  Vertex counts: (" << r.vertexCounts[0] << ','
                                      << r.vertexCounts[1] << ',' << r.vertexCounts[2] << ")\n";
                            detailed << "  Edge counts:   (" << r.edgeCounts[0] << ','
                                      << r.edgeCounts[1] << ',' << r.edgeCounts[2] << ")\n";
                            writeLabeling(detailed,A,r);
                        }
                        detailed << '\n';

                        summary << "m=" << m << ", n=" << n << ", k=" << k
                                << ", t=" << t << ", G_class=" << (gi+1)
                                << '/' << graphs.size() << ": "
                                << (r.cordial ? "3-CORDIAL" : "NOT 3-CORDIAL") << '\n';
                    }
                }
            }
        }
    }

    detailed.flush();
    summary.flush();

    if (!finalVerificationPass(records)) {
        detailed << "VERIFICATION: FINAL PASS FAILED\n";
        summary << "VERIFICATION: FINAL PASS FAILED\n";
        return 3;
    }

    detailed << "============================================================\n";
    detailed << "TOTAL INSTANCES: " << totalInstances << '\n';
    detailed << "3-CORDIAL: " << cordialInstances << '\n';
    detailed << "NOT 3-CORDIAL: " << nonCordialInstances << '\n';
    detailed << "VERIFICATION: PASSED FOR EVERY INSTANCE\n";

    summary << "\nTOTAL INSTANCES: " << totalInstances << '\n';
    summary << "3-CORDIAL: " << cordialInstances << '\n';
    summary << "NOT 3-CORDIAL: " << nonCordialInstances << '\n';
    summary << "VERIFICATION: PASSED FOR EVERY INSTANCE\n";

    cout << "Finished. Total instances: " << totalInstances
         << ", 3-cordial: " << cordialInstances
         << ", not 3-cordial: " << nonCordialInstances << '\n';
    cout << "Output: " << detailedFile << " and " << summaryFile << '\n';
    return 0;
}
