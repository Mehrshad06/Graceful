// stress.cpp
// ---------------------------------------------------------------------------
// INDEPENDENT counterexample hunt for 3-cordiality of Ala(m, G, v) with a
// t-regular core G, at LARGE n and t (beyond the exhaustive n<=8 range).
//
// This program does NOT use the two-stage construction. It searches directly
// on the concrete graph with simulated annealing over f:V->{0,1,2}, and every
// success is re-verified edge-by-edge by ala::verify. A run that fails after
// many restarts is escalated (more restarts) and, if still failing, printed as
// a CANDIDATE COUNTEREXAMPLE with the full core adjacency for offline study.
//
// Random cores are produced by a Markov chain of edge 2-swaps starting from a
// union of t round-robin matchings, so they are generic (non-circulant)
// t-regular simple bipartite graphs.
//
//   build:  g++ -O2 -std=c++17 -o stress stress.cpp
//   run:    ./stress [nmax=20] [coresPer=6] [seed=1]
// ---------------------------------------------------------------------------
#include "ala_cordial.hpp"
#include <algorithm>
#include <array>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <random>
#include <vector>

using std::array;
using std::vector;

static std::mt19937_64 RNG(1);

// ---- random simple t-regular bipartite core on B,C = {0..n-1} --------------
static ala::Core randomCore(int n, int t) {
    // adjacency as boolean matrix adj[b][c]
    vector<vector<char>> adj(n, vector<char>(n, 0));
    // start: t round-robin matchings  b -> (b + r) mod n,  r = 0..t-1
    for (int r = 0; r < t; ++r)
        for (int b = 0; b < n; ++b) adj[b][(b + r) % n] = 1;
    // randomize with 2-swaps preserving degrees & simplicity
    std::uniform_int_distribution<int> U(0, n - 1);
    int swaps = 30 * n * t;
    for (int it = 0; it < swaps; ++it) {
        int b1 = U(RNG), b2 = U(RNG);
        if (b1 == b2) continue;
        // pick a neighbour c1 of b1 and c2 of b2
        int c1 = U(RNG), c2 = U(RNG);
        if (!adj[b1][c1] || !adj[b2][c2]) continue;
        if (c1 == c2) continue;
        if (adj[b1][c2] || adj[b2][c1]) continue; // would create multi-edge
        // swap: remove (b1,c1),(b2,c2); add (b1,c2),(b2,c1)
        adj[b1][c1] = adj[b2][c2] = 0;
        adj[b1][c2] = adj[b2][c1] = 1;
    }
    ala::Core g; g.n = n; g.t = t; g.rows.assign(n, {});
    for (int b = 0; b < n; ++b)
        for (int c = 0; c < n; ++c) if (adj[b][c]) g.rows[b].push_back(c);
    return g;
}

// ---- cost of a labeling: how far from within-1 balance (0 = 3-cordial) -----
static long long balCost(const array<long long,3>& c) {
    long long lo = std::min({c[0],c[1],c[2]}), hi = std::max({c[0],c[1],c[2]});
    long long d = hi - lo - 1; return d > 0 ? d : 0;
}

// full recompute of vertex & edge class vectors for labeling L
static void classes(const ala::Labeling& L, array<long long,3>& V, array<long long,3>& E) {
    V = {0,0,0}; E = {0,0,0};
    for (int x : L.A) ++V[x]; for (int x : L.B) ++V[x];
    for (int x : L.C) ++V[x]; for (int x : L.D) ++V[x];
    for (int a = 0; a < L.m; ++a) for (int b = 0; b < L.n; ++b) ++E[(L.A[a]+L.B[b])%3];
    for (int b = 0; b < L.n; ++b) for (int c : L.g.rows[b]) ++E[(L.B[b]+L.C[c])%3];
    for (int c = 0; c < L.n; ++c) for (int d = 0; d < L.v; ++d) ++E[(L.C[c]+L.D[d])%3];
}
static long long cost(const ala::Labeling& L) {
    array<long long,3> V,E; classes(L,V,E); return balCost(V)+balCost(E);
}

// simulated annealing search for a 3-cordial labeling of Ala(m,G,v)
static bool anneal(ala::Labeling& L, int restarts, int iters) {
    const int m=L.m, n=L.n, v=L.v;
    std::uniform_real_distribution<double> Uf(0,1);
    auto randcol = [&](){ return (int)(RNG()%3); };
    for (int rs = 0; rs < restarts; ++rs) {
        // random balanced-ish init over all vertices
        for (int& x : L.A) x = randcol();
        for (int& x : L.B) x = randcol();
        for (int& x : L.C) x = randcol();
        for (int& x : L.D) x = randcol();
        long long cur = cost(L);
        if (cur == 0) return true;
        double T = 2.0;
        for (int it = 0; it < iters; ++it) {
            T *= 0.9997; if (T < 0.02) T = 0.02;
            // pick a random vertex across A,B,C,D and recolor
            int which = RNG() % (m+2*n+v);
            int *slot;
            if (which < m) slot = &L.A[which];
            else if (which < m+n) slot = &L.B[which-m];
            else if (which < m+2*n) slot = &L.C[which-m-n];
            else slot = &L.D[which-m-2*n];
            int old = *slot; int nw = (old + 1 + (int)(RNG()%2)) % 3;
            *slot = nw;
            long long nc = cost(L);
            if (nc <= cur || Uf(RNG) < std::exp((cur-nc)/T)) cur = nc;
            else *slot = old;
            if (cur == 0) return true;
        }
    }
    return false;
}

// write one instance (core + labeling + classes) to the labelings file,
// in the same spirit as ala_general_3cordial_labelings.txt
static void saveLabeling(FILE* Lf, const ala::Core& g, const ala::Labeling& L,
                         int ci, uint64_t seed, const char* verdict) {
    ala::CheckResult r = ala::verify(L);
    fprintf(Lf, "m=%d, n=%d, v=%d, t=%d, core=random(seed=%llu,idx=%d): %s\n",
            L.m, L.n, L.v, g.t, (unsigned long long)seed, ci, verdict);
    fprintf(Lf, "  core (rows B, cols C): ");
    for (int i = 0; i < g.n; ++i) {
        std::string row(g.n, '0');
        for (int c : g.rows[i]) row[c] = '1';
        fprintf(Lf, "%s%s", row.c_str(), i + 1 < g.n ? " / " : "\n");
    }
    fprintf(Lf, "  A="); for (int x : L.A) fprintf(Lf, "%d", x);
    fprintf(Lf, " B=");  for (int x : L.B) fprintf(Lf, "%d", x);
    fprintf(Lf, " C=");  for (int x : L.C) fprintf(Lf, "%d", x);
    fprintf(Lf, " D=");  for (int x : L.D) fprintf(Lf, "%d", x);
    fprintf(Lf, "\n  vertex classes=[%lld,%lld,%lld] edge classes=[%lld,%lld,%lld]\n\n",
            r.vertexCounts[0], r.vertexCounts[1], r.vertexCounts[2],
            r.edgeCounts[0], r.edgeCounts[1], r.edgeCounts[2]);
}

int main(int argc, char** argv) {
    int nmax     = argc>=2 ? atoi(argv[1]) : 20;
    int coresPer = argc>=3 ? atoi(argv[2]) : 6;
    uint64_t seed= argc>=4 ? strtoull(argv[3],nullptr,10) : 1;
    RNG.seed(seed);

    // saved outputs (same style as the other result files in this folder)
    char sname[128], lname[128];
    snprintf(sname, sizeof sname, "stress_results_seed%llu.txt", (unsigned long long)seed);
    snprintf(lname, sizeof lname, "stress_labelings_seed%llu.txt", (unsigned long long)seed);
    FILE* S  = fopen(sname, "w");
    FILE* Lf = fopen(lname, "w");
    if (!S || !Lf) { fprintf(stderr, "cannot open output files\n"); return 2; }
    fprintf(Lf, "INDEPENDENT 3-CORDIAL LABELINGS for Ala(m,G,v), random t-regular cores\n");
    fprintf(Lf, "=====================================================================\n");
    fprintf(Lf, "Found by simulated annealing on the concrete graph, each verified edge-by-edge.\n");
    fprintf(Lf, "f:V->{0,1,2}, edge color (f(u)+f(v)) mod 3; vertex & edge classes balanced within 1.\n");
    fprintf(Lf, "Cores are generic (non-circulant) t-regular bipartite graphs (seed=%llu).\n\n",
            (unsigned long long)seed);

    // hardest outer sizes first (least absorbing power), plus a couple larger
    int mvs[][2] = {{1,1},{1,2},{2,1},{2,2},{1,3},{3,1},{2,3},{5,4},{7,7}};
    const int NMV = sizeof(mvs)/sizeof(mvs[0]);

    long long tested=0, solved=0, flagged=0;
    printf("STRESS HUNT  (n up to %d, %d random cores per (n,t), seed=%llu)\n",
           nmax, coresPer, (unsigned long long)seed);
    printf("emphasis: 3 does NOT divide n, large t, small m,v.\n\n");

    for (int n = 9; n <= nmax; ++n) {
        // sample t across the range incl. large t
        vector<int> ts;
        for (int t = 2; t <= n-1; ++t) ts.push_back(t);
        for (int t : ts) {
            for (int ci = 0; ci < coresPer; ++ci) {
                ala::Core g = randomCore(n, t);
                for (int k = 0; k < NMV; ++k) {
                    int m = mvs[k][0], v = mvs[k][1];
                    ala::Labeling L; L.m=m; L.n=n; L.v=v; L.g=g;
                    L.A.assign(m,0); L.B.assign(n,0); L.C.assign(n,0); L.D.assign(v,0);
                    ++tested;
                    bool ok = anneal(L, 8, 40000);
                    if (!ok) ok = anneal(L, 40, 120000); // escalate
                    if (ok && ala::verify(L).ok) {
                        ++solved;
                        fprintf(S, "m=%d, n=%d, v=%d, t=%d, core=random(seed=%llu,idx=%d): 3-CORDIAL\n",
                                m, n, v, t, (unsigned long long)seed, ci);
                        saveLabeling(Lf, g, L, ci, seed, "3-CORDIAL");
                        continue;
                    }
                    // candidate counterexample
                    ++flagged;
                    fprintf(S, "m=%d, n=%d, v=%d, t=%d, core=random(seed=%llu,idx=%d): NOT-FOUND (best-cost=%lld)\n",
                            m, n, v, t, (unsigned long long)seed, ci, cost(L));
                    saveLabeling(Lf, g, L, ci, seed, "NOT-FOUND(best-effort labeling below)");
                    printf("!!! FLAG  n=%d t=%d m=%d v=%d  (core %d)  best-cost=%lld\n",
                           n, t, m, v, ci, cost(L));
                    printf("    core rows (B->C neighbours):\n");
                    for (int b=0;b<n;++b){ printf("      b%02d:",b); for(int c: g.rows[b]) printf(" %d",c); printf("\n"); }
                    fflush(stdout);
                }
            }
        }
        printf("n=%d done: tested=%lld solved=%lld flagged=%lld\n", n, tested, solved, flagged);
        fflush(stdout);
    }
    fprintf(S, "\nTOTAL=%lld  3-CORDIAL=%lld  NOT-FOUND=%lld\n", tested, solved, flagged);
    fclose(S); fclose(Lf);
    printf("\nDONE. tested=%lld  solved(3-cordial, verified)=%lld  flagged=%lld\n",
           tested, solved, flagged);
    printf("WROTE %s and %s\n", sname, lname);
    printf(flagged==0 ? "NO COUNTEREXAMPLE FOUND.\n" : "SEE FLAGS ABOVE.\n");
    return flagged==0 ? 0 : 1;
}
