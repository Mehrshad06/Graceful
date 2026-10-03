// glarge.cpp nmin nmax M L  -- for every (n,t,G): NO points with L<=m,k<=M grouped by
// residue class (m mod 6, k mod 6).  Shows which classes are NO "for large graphs".
#include "gcore.h"
using namespace gc;
int main(int argc, char** argv) {
    int n1 = atoi(argv[1]), n2 = atoi(argv[2]), M = atoi(argv[3]), L = atoi(argv[4]);
    for (int n = n1; n <= n2; n++) for (int t = 1; t <= n; t++) {
        auto Gs = enumerate(n, t);
        for (size_t gi = 0; gi < Gs.size(); gi++) {
            auto P = computeProfile(Gs[gi]);
            int no[6][6] = {}, tot[6][6] = {};
            for (int m = L; m <= M; m++) for (int k = L; k <= M; k++) { tot[m % 6][k % 6]++; if (!solveG(m, k, P)) no[m % 6][k % 6]++; }
            string full, part;
            for (int i = 0; i < 6; i++) for (int j = 0; j < 6; j++) {
                if (no[i][j] == 0) continue;
                char buf[64];
                if (no[i][j] == tot[i][j]) { sprintf(buf, "(%d,%d)", i, j); full += buf; }
                else { sprintf(buf, "(%d,%d:%d/%d)", i, j, no[i][j], tot[i][j]); part += buf; }
            }
            printf("n=%d t=%d G%zu [%s]  FULL-NO classes (m%%6,k%%6): %s | partial: %s\n", n, t, gi + 1, graphStr(Gs[gi]).c_str(), full.c_str(), part.c_str());
            fflush(stdout);
        }
    }
}
