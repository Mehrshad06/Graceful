// gexplore.cpp n t M [out]  -- for every t-regular core G on n+n vertices, list all NO points
// (m,k) with 1<=m,k<=M, and report which points depend on G.
#include "gcore.h"
using namespace gc;
int main(int argc, char** argv) {
    int n = atoi(argv[1]), t = atoi(argv[2]), M = atoi(argv[3]);
    auto Gs = enumerate(n, t);
    printf("n=%d t=%d : %zu core classes\n", n, t, Gs.size());
    vector<vector<char>> yes(Gs.size(), vector<char>((M + 1) * (M + 1), 0));
    for (size_t gi = 0; gi < Gs.size(); gi++) {
        auto P = computeProfile(Gs[gi]);
        int cnt = 0; string lst;
        for (int m = 1; m <= M; m++) for (int k = 1; k <= M; k++) {
            bool y = solveG(m, k, P); yes[gi][m * (M + 1) + k] = y;
            if (!y) { cnt++; lst += "(" + to_string(m) + "," + to_string(k) + ")"; }
        }
        printf("G%zu [%s] |Pi|=%zu  NO=%d : %s\n", gi + 1, graphStr(Gs[gi]).c_str(), P.el.size(), cnt, lst.substr(0, 1500).c_str());
        fflush(stdout);
    }
    // G-dependence
    int dep = 0; string dl;
    for (int m = 1; m <= M; m++) for (int k = 1; k <= M; k++) {
        bool any = false, all = true; for (size_t gi = 0; gi < Gs.size(); gi++) { bool y = yes[gi][m * (M + 1) + k]; any |= y; all &= y; }
        if (any && !all) { dep++; dl += "(" + to_string(m) + "," + to_string(k) + ")"; }
    }
    printf("G-dependent points: %d : %s\n", dep, dl.substr(0, 3000).c_str());
}
