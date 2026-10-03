// glabel n1 n2 MK out  --  explicit 3-cordial labelings of Ala(m, G, k) for every t-regular core G
// (all t, all cores up to side-preserving isomorphism), 1 <= m,k <= MK.  Every labeling is checked
// directly on the graph (all m*n + n*t + n*k edges).  NO instances are listed as such (Theorem G1:
// the solver is exact, so NO means no labeling exists).
#include "gcore.h"
#include <thread>
#include <atomic>
using namespace gc;
static string lab(const vector<int>& v) { string s; for (int x : v) s += char('0' + x); return s.empty() ? "-" : s; }
int main(int argc, char** argv) {
    int n1 = atoi(argv[1]), n2 = atoi(argv[2]), MK = atoi(argv[3]); FILE* f = fopen(argv[4], "w");
    fprintf(f, "Explicit 3-cordial labelings (edge label |f(u)-f(v)|, vertex and edge classes balanced within 1)\n");
    fprintf(f, "of Ala(m, G, k) for EVERY t-regular bipartite core G on B={b1..bn}, C={c1..cn} (up to side-preserving isomorphism).\n");
    fprintf(f, "Core G is given by its rows: row i = neighbours of b_i among c_1..c_n.\n");
    fprintf(f, "Line format: (m,k): A: labels a1..am | B: labels b1..bn | C: labels c1..cn | D: labels d1..dk | V=(v0,v1,v2) E=(e0,e1,e2)\n");
    fprintf(f, "Every labeling was verified directly on the graph.  'NOT 3-cordial' is exact (Theorem G1).\n\n");
    long long tot = 0, yes = 0, ver = 0;
    for (int n = n1; n <= n2; n++) for (int t = 1; t <= n; t++) {
        auto Gs = enumerateCached(n, t);
        for (size_t gi = 0; gi < Gs.size(); gi++) {
            const Graph& G = Gs[gi]; auto P = computeProfile(G);
            vector<string> lines((MK + 1) * (MK + 1)); vector<int> st((MK + 1) * (MK + 1), 0);
            atomic<int> nx(0); vector<thread> th;
            for (int T = 0; T < 28; T++) th.emplace_back([&] { for (;;) { int id = nx++; if (id >= MK * MK) break; int m = id / MK + 1, k = id % MK + 1;
                Witness w; char buf[1024];
                if (!solveG(m, k, P, &w)) { snprintf(buf, 1024, "(%d,%d): NOT 3-cordial", m, k); lines[m * (MK + 1) + k] = buf; st[m * (MK + 1) + k] = 0; continue; }
                Labeling L; array<long long,3> V, E;
                bool ok = buildLabeling(G, w, L) && verifyLabeling(G, m, k, L, &V, &E);
                snprintf(buf, 1024, "(%d,%d): A: %s | B: %s | C: %s | D: %s | V=(%lld,%lld,%lld) E=(%lld,%lld,%lld)%s", m, k, lab(L.A).c_str(), lab(L.B).c_str(), lab(L.C).c_str(), lab(L.D).c_str(), V[0], V[1], V[2], E[0], E[1], E[2], ok ? "" : "  !!VERIFY FAILED");
                lines[m * (MK + 1) + k] = buf; st[m * (MK + 1) + k] = ok ? 2 : 1; } });
            for (auto& x : th) x.join();
            int no = 0; for (int m = 1; m <= MK; m++) for (int k = 1; k <= MK; k++) { int s = st[m * (MK + 1) + k]; tot++; if (s) yes++; if (s == 2) ver++; if (!s) no++; }
            fprintf(f, "==== n=%d t=%d core G%zu : rows [%s]   (%d NOT 3-cordial in 1<=m,k<=%d)\n", n, t, gi + 1, graphStr(G).c_str(), no, MK);
            for (int m = 1; m <= MK; m++) for (int k = 1; k <= MK; k++) fprintf(f, "%s\n", lines[m * (MK + 1) + k].c_str());
            fprintf(f, "\n");
        }
        printf("n=%d t=%d done\n", n, t); fflush(stdout);
    }
    fprintf(f, "TOTAL instances %lld, 3-cordial %lld, labelings verified on the graph %lld\n", tot, yes, ver);
    printf("TOTAL instances %lld, 3-cordial %lld, verified %lld\n", tot, yes, ver);
    fclose(f);
}
