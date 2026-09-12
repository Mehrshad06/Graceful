// construct_general.cpp
// ---------------------------------------------------------------------------
// General 3-cordial constructor for Ala(m, G, v) with an ARBITRARY t-regular
// core G (1 <= t <= n-1).
//
// SCHEME (structure-aware, but a clean two-stage pattern):
//   Stage 1 -- color B and C, each balanced within 1. For a fixed balanced B
//     coloring, a DP over C enumerates every achievable pair
//         (gamma = C color counts,  kappa = core edge-color counts).
//     We keep those with gamma balanced within 1. (Depends only on G; cached.)
//   Stage 2 -- A/D correction. Because E_AB and E_CD are complete bipartite,
//     their edge colors are conv(alpha,beta) and conv(gamma,delta), functions of
//     counts only. Pick color counts alpha (A, sum m), delta (D, sum v) with
//         vertices: alpha+beta+gamma+delta            balanced within 1,
//         edges:    conv(alpha,beta)+kappa+conv(gamma,delta) balanced within 1.
//
// Every produced labeling is re-checked edge-by-edge by ala_cordial.hpp.
// Modes:
//   --show n t gclass m v     build & print one labeling
//   --test [nmax] [mvmax]     verify the scheme for ALL cores (2<=n<=nmax, all t)
//                             and all 1<=m,v<=mvmax
// ---------------------------------------------------------------------------
#include "ala_cordial.hpp"
#include "core.hpp"

#include <array>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <unordered_map>
#include <vector>

using std::array;
using std::vector;
using Vec3 = array<int, 3>;

static Vec3 conv(const Vec3& x, const Vec3& y) {
    Vec3 r{0, 0, 0};
    for (int i = 0; i < 3; ++i) for (int j = 0; j < 3; ++j) r[(i + j) % 3] += x[i] * y[j];
    return r;
}
static bool bal(const Vec3& c) { int lo = std::min({c[0], c[1], c[2]}), hi = std::max({c[0], c[1], c[2]}); return hi - lo <= 1; }
static vector<Vec3> comps(int s) { vector<Vec3> o; for (int a = 0; a <= s; ++a) for (int b = 0; b <= s - a; ++b) o.push_back({a, b, s - a - b}); return o; }

static ala::Core toAla(const core::Graph& G) {
    ala::Core g; g.n = G.n; g.t = G.t; g.rows.assign(G.n, {});
    for (int i = 0; i < G.n; ++i) { uint32_t m = G.rows[i]; while (m) { int j = __builtin_ctz(m); m &= m - 1; g.rows[i].push_back(j); } }
    return g;
}

// A candidate B/C coloring with balanced B,C and its core signature.
struct Cand { Vec3 beta{}, gamma{}, kappa{}; vector<int> bcol, ccol; };

// Enumerate candidates for a core: for balanced B colorings, DP over C to reach
// every (gamma,kappa) with gamma balanced within 1; dedup by (beta,gamma,kappa).
static vector<Cand> gatherCandidates(const core::Graph& G, int permCap = 4000, int maxCand = 4000) {
    const int n = G.n, t = G.t, nt = n * t;
    vector<Cand> out;
    std::unordered_map<long long, char> seen;
    auto keyOf = [&](const Vec3& b, const Vec3& g, const Vec3& k) {
        long long h = b[0]; h = h * 41 + b[1]; h = h * 41 + b[2];
        h = h * 41 + g[0]; h = h * 41 + g[1]; h = h * 41 + g[2];
        h = h * 131 + k[0]; h = h * 131 + k[1]; h = h * 131 + k[2]; return h;
    };

    for (auto& bc : core::balColorings(n)) {
        vector<int> perm; for (int col = 0; col < 3; ++col) for (int r = 0; r < bc[col]; ++r) perm.push_back(col);
        std::sort(perm.begin(), perm.end());
        int guard = 0;
        do {
            const vector<int>& bcol = perm;
            Vec3 beta{0,0,0}; for (int x : bcol) ++beta[x];
            vector<array<int,3>> nb(n, {0,0,0});
            for (int i = 0; i < n; ++i) { uint32_t m = G.rows[i]; while (m) { int j = __builtin_ctz(m); m &= m - 1; nb[j][bcol[i]]++; } }
            auto enc = [&](int c0, int c1, int e0, int e1) { return (((long long)c0 * (n+1) + c1) * (nt+1) + e0) * (nt+1) + e1; };
            vector<std::unordered_map<long long, std::pair<long long,int>>> layer(n + 1);
            layer[0][enc(0,0,0,0)] = {-1, -1};
            for (int j = 0; j < n; ++j)
                for (auto& kv : layer[j]) {
                    long long key = kv.first, v = key;
                    int e1 = v % (nt+1); v /= (nt+1); int e0 = v % (nt+1); v /= (nt+1); int c1 = v % (n+1); v /= (n+1); int c0 = v;
                    for (int y = 0; y < 3; ++y) {
                        int d0 = 0, d1 = 0; for (int x = 0; x < 3; ++x) { int cnt = nb[j][x]; int s = (x + y) % 3; if (s == 0) d0 += cnt; else if (s == 1) d1 += cnt; }
                        int nc0 = c0 + (y==0), nc1 = c1 + (y==1), ne0 = e0 + d0, ne1 = e1 + d1;
                        if (nc0 > n || nc1 > n || ne0 > nt || ne1 > nt) continue;
                        long long nk = enc(nc0, nc1, ne0, ne1);
                        if (layer[j+1].find(nk) == layer[j+1].end()) layer[j+1][nk] = {key, y};
                    }
                }
            for (auto& kv : layer[n]) {
                long long key = kv.first, v = key;
                int e1 = v % (nt+1); v /= (nt+1); int e0 = v % (nt+1); v /= (nt+1); int c1 = v % (n+1); v /= (n+1); int c0 = v;
                int c2 = n - c0 - c1, e2 = nt - e0 - e1; if (c2 < 0 || e2 < 0) continue;
                Vec3 gamma{c0, c1, c2}; if (!bal(gamma)) continue;
                Vec3 kappa{e0, e1, e2};
                long long kk = keyOf(beta, gamma, kappa);
                if (seen.count(kk)) continue; seen[kk] = 1;
                Cand cd; cd.beta = beta; cd.gamma = gamma; cd.kappa = kappa; cd.bcol = bcol;
                cd.ccol.assign(n, 0); long long cur = key; for (int j = n - 1; j >= 0; --j) { auto pr = layer[j+1][cur]; cd.ccol[j] = pr.second; cur = pr.first; }
                out.push_back(std::move(cd));
                if ((int)out.size() >= maxCand) return out;
            }
            if (++guard >= permCap) break;
        } while (std::next_permutation(perm.begin(), perm.end()));
    }
    return out;
}

static bool complete(const Vec3& beta, const Vec3& gamma, const Vec3& kappa, int m, int v, Vec3& alpha, Vec3& delta) {
    for (const auto& a : comps(m)) {
        Vec3 eab = conv(a, beta);
        for (const auto& d : comps(v)) {
            Vec3 V{a[0]+beta[0]+gamma[0]+d[0], a[1]+beta[1]+gamma[1]+d[1], a[2]+beta[2]+gamma[2]+d[2]};
            if (!bal(V)) continue;
            Vec3 ecd = conv(gamma, d);
            Vec3 E{eab[0]+kappa[0]+ecd[0], eab[1]+kappa[1]+ecd[1], eab[2]+kappa[2]+ecd[2]};
            if (!bal(E)) continue;
            alpha = a; delta = d; return true;
        }
    }
    return false;
}

static bool buildFrom(const core::Graph& G, const vector<Cand>& cands, int m, int v, ala::Labeling& L, std::string& err) {
    for (const auto& cd : cands) {
        Vec3 alpha, delta;
        if (!complete(cd.beta, cd.gamma, cd.kappa, m, v, alpha, delta)) continue;
        L.m = m; L.n = G.n; L.v = v; L.g = toAla(G);
        L.A.clear(); L.D.clear(); L.B = cd.bcol; L.C = cd.ccol;
        for (int col = 0; col < 3; ++col) for (int i = 0; i < alpha[col]; ++i) L.A.push_back(col);
        for (int col = 0; col < 3; ++col) for (int i = 0; i < delta[col]; ++i) L.D.push_back(col);
        if (ala::verify(L).ok) return true;
    }
    err = "no candidate coloring completes for m=" + std::to_string(m) + " v=" + std::to_string(v);
    return false;
}

static void printLabeling(const core::Graph& G, int m, int v, const ala::Labeling& L) {
    ala::CheckResult r = ala::verify(L);
    printf("Ala(m=%d, G, v=%d)  n=%d  t=%d\n", m, v, G.n, G.t);
    printf("  core adjacency (rows B, cols C):\n");
    for (int i = 0; i < G.n; ++i) { printf("    "); for (int j = 0; j < G.n; ++j) printf("%d", (int)((G.rows[i] >> j) & 1u)); printf("\n"); }
    printf("  A: "); for (int x : L.A) printf("%d", x);
    printf("\n  B: "); for (int x : L.B) printf("%d", x);
    printf("\n  C: "); for (int x : L.C) printf("%d", x);
    printf("\n  D: "); for (int x : L.D) printf("%d", x);
    printf("\n  vertex classes = [%lld,%lld,%lld], edge classes = [%lld,%lld,%lld]\n",
           r.vertexCounts[0], r.vertexCounts[1], r.vertexCounts[2], r.edgeCounts[0], r.edgeCounts[1], r.edgeCounts[2]);
    printf("  VERDICT: %s\n", r.ok ? "3-CORDIAL (verified)" : ("FAILED: " + r.reason).c_str());
}

int main(int argc, char** argv) {
    if (argc >= 2 && std::strcmp(argv[1], "--show") == 0) {
        if (argc != 7) { fprintf(stderr, "usage: --show n t gclass m v\n"); return 2; }
        int n = atoi(argv[2]), t = atoi(argv[3]), gc = atoi(argv[4]), m = atoi(argv[5]), v = atoi(argv[6]);
        auto graphs = core::enumerate(n, t);
        if (gc < 1 || gc > (int)graphs.size()) { fprintf(stderr, "gclass 1..%zu\n", graphs.size()); return 2; }
        auto cands = gatherCandidates(graphs[gc - 1]);
        ala::Labeling L; std::string err;
        if (!buildFrom(graphs[gc - 1], cands, m, v, L, err)) { printf("NO LABELING: %s\n", err.c_str()); return 1; }
        printLabeling(graphs[gc - 1], m, v, L);
        return 0;
    }

    if (argc >= 2 && std::strcmp(argv[1], "--test") == 0) {
        int nmax = argc >= 3 ? atoi(argv[2]) : 8;
        int mv = argc >= 4 ? atoi(argv[3]) : 8;
        long long total = 0, ok = 0;
        std::string firstFail;
        for (int n = 2; n <= nmax; ++n)
            for (int t = 1; t < n; ++t) {
                auto graphs = core::enumerate(n, t);
                for (size_t gi = 0; gi < graphs.size(); ++gi) {
                    auto cands = gatherCandidates(graphs[gi]);
                    for (int m = 1; m <= mv; ++m)
                        for (int v = 1; v <= mv; ++v) {
                            ++total;
                            ala::Labeling L; std::string err;
                            if (buildFrom(graphs[gi], cands, m, v, L, err)) ++ok;
                            else if (firstFail.empty()) {
                                char b[160]; snprintf(b, sizeof b, "n=%d t=%d class=%zu m=%d v=%d", n, t, gi + 1, m, v); firstFail = b;
                            }
                        }
                }
                printf("n=%d t=%d done (running ok=%lld/%lld)\n", n, t, ok, total); fflush(stdout);
            }
        printf("\nGENERAL SCHEME: %lld/%lld instances verified 3-cordial.\n", ok, total);
        if (ok == total) printf("ALL VERIFIED.\n"); else printf("FIRST FAILURE: %s\n", firstFail.c_str());
        return ok == total ? 0 : 1;
    }

    if (argc >= 2 && std::strcmp(argv[1], "--results") == 0) {
        int nmax = argc >= 3 ? atoi(argv[2]) : 8;
        int mv = argc >= 4 ? atoi(argv[3]) : 8;
        const char* sumName = "ala_general_3cordial_results.txt";
        const char* labName = "ala_general_3cordial_labelings.txt";
        FILE* S = fopen(sumName, "w");
        FILE* Lf = fopen(labName, "w");
        if (!S || !Lf) { fprintf(stderr, "cannot open output files\n"); return 2; }

        fprintf(Lf, "Ala(m, G, v) 3-CORDIAL LABELINGS (general t-regular core)\n");
        fprintf(Lf, "=========================================================\n");
        fprintf(Lf, "f:V->{0,1,2}, edge color (f(u)+f(v)) mod 3; vertex & edge classes balanced within 1.\n");
        fprintf(Lf, "Core G ranges over ALL t-regular bipartite graphs up to side-preserving iso.\n");
        fprintf(Lf, "Range: 2<=n<=%d, 1<=t<=n-1, 1<=m,v<=%d. Each labeling verified edge-by-edge.\n\n", nmax, mv);

        long long total = 0, cordial = 0, notc = 0;
        for (int n = 2; n <= nmax; ++n)
            for (int t = 1; t < n; ++t) {
                auto graphs = core::enumerate(n, t);
                for (size_t gi = 0; gi < graphs.size(); ++gi) {
                    auto cands = gatherCandidates(graphs[gi]);
                    for (int m = 1; m <= mv; ++m)
                        for (int v = 1; v <= mv; ++v) {
                            ++total;
                            ala::Labeling L; std::string err;
                            bool good = buildFrom(graphs[gi], cands, m, v, L, err);
                            const char* verdict = good ? "3-CORDIAL" : "NOT-FOUND";
                            if (good) ++cordial; else ++notc;
                            fprintf(S, "m=%d, n=%d, v=%d, t=%d, G_class=%zu: %s\n", m, n, v, t, gi + 1, verdict);

                            fprintf(Lf, "m=%d, n=%d, v=%d, t=%d, G_class=%zu: %s\n", m, n, v, t, gi + 1, verdict);
                            fprintf(Lf, "  core (rows B, cols C): ");
                            for (int i = 0; i < n; ++i) { for (int j = 0; j < n; ++j) fprintf(Lf, "%d", (int)((graphs[gi].rows[i] >> j) & 1u)); fprintf(Lf, i + 1 < n ? " / " : "\n"); }
                            if (good) {
                                ala::CheckResult r = ala::verify(L);
                                fprintf(Lf, "  A=");   for (int x : L.A) fprintf(Lf, "%d", x);
                                fprintf(Lf, " B="); for (int x : L.B) fprintf(Lf, "%d", x);
                                fprintf(Lf, " C="); for (int x : L.C) fprintf(Lf, "%d", x);
                                fprintf(Lf, " D="); for (int x : L.D) fprintf(Lf, "%d", x);
                                fprintf(Lf, "\n  vertex classes=[%lld,%lld,%lld] edge classes=[%lld,%lld,%lld]\n\n",
                                        r.vertexCounts[0], r.vertexCounts[1], r.vertexCounts[2],
                                        r.edgeCounts[0], r.edgeCounts[1], r.edgeCounts[2]);
                            } else fprintf(Lf, "\n");
                        }
                }
                printf("n=%d t=%d written\n", n, t); fflush(stdout);
            }
        fprintf(S, "\nTOTAL=%lld  3-CORDIAL=%lld  NOT-FOUND=%lld\n", total, cordial, notc);
        // Put the summary header at top would need a rewrite; print totals to stdout too.
        fclose(S); fclose(Lf);
        printf("\nWROTE %s and %s\n", sumName, labName);
        printf("TOTAL=%lld  3-CORDIAL=%lld  NOT-FOUND=%lld\n", total, cordial, notc);
        return notc == 0 ? 0 : 1;
    }

    fprintf(stderr,
            "Ala(m,G,v) general 3-cordial constructor\n"
            "  --show n t gclass m v     build & print one labeling\n"
            "  --test [nmax] [mvmax]     verify scheme for all cores & 1<=m,v<=mvmax\n"
            "  --results [nmax] [mvmax]  write results + labelings to text files\n");
    return 2;
}
