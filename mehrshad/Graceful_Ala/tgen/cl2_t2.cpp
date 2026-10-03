// ============================================================================
//  cl2_t2.cpp  —  orientation 2 core lemma, t = 2, n = 2r (any r >= 2)
//  values 2*((i+s) mod n) - beta(i);  beta(i) = 2 q_i + e_i.
//  Structure searched:  e_{n-1} = 1, q_{n-1} = qs;
//     class 0 = J0 = [r-2-qs, 2r-3-qs],  q_i = 2r-3-qs-i  on J0;
//     class 1 = {n-1} ∪ J1,  J1 = rest of [0,n-2],
//     need q: J1 -> [0,r)\{qs} bijective with {i - q_i} = {1-qs+2u : u<r-1}.
//  Prints, for each r, the qs that work and one q on J1; verifies beta.
//  usage: cl2_t2 rmax
// ============================================================================
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <vector>

int r, n, qs;
std::vector<int> J1, qv, usedQ, usedU;
bool found;

void rec(int p) {
    if (found) return;
    if (p == (int)J1.size()) { found = true; return; }
    int i = J1[p];
    for (int q = 0; q < r; ++q) {
        if (q == qs || usedQ[q]) continue;
        int d = i - q - (1 - qs);
        if (d < 0 || d % 2) continue;
        int u = d / 2;
        if (u >= r - 1 || usedU[u]) continue;
        usedQ[q] = usedU[u] = 1; qv[p] = q;
        rec(p + 1);
        if (found) return;
        usedQ[q] = usedU[u] = 0;
    }
}

bool checkBeta(const std::vector<int>& beta) {
    std::vector<long long> v;
    for (int i = 0; i < n; ++i)
        for (int s = 0; s < 2; ++s) v.push_back(2LL * ((i + s) % n) - beta[i]);
    std::sort(v.begin(), v.end());
    for (size_t a = 1; a < v.size(); ++a) if (v[a] != v[a - 1] + 1) return false;
    return true;
}

int main(int argc, char** argv) {
    int rmax = argc > 1 ? std::atoi(argv[1]) : 20;
    for (r = 2; r <= rmax; ++r) {
        n = 2 * r;
        std::printf("r=%2d:", r);
        for (qs = 0; qs < r; ++qs) {
            int lo = r - 2 - qs, hi = 2 * r - 3 - qs;
            if (lo < 0) continue;
            J1.clear();
            for (int i = 0; i <= n - 2; ++i) if (i < lo || i > hi) J1.push_back(i);
            qv.assign(J1.size(), -1); usedQ.assign(r, 0); usedU.assign(r, 0); found = false;
            rec(0);
            if (!found) continue;
            std::vector<int> beta(n);
            for (int i = lo; i <= hi; ++i) beta[i] = 2 * (2 * r - 3 - qs - i);
            for (size_t p = 0; p < J1.size(); ++p) beta[J1[p]] = 2 * qv[p] + 1;
            beta[n - 1] = 2 * qs + 1;
            std::printf("  qs=%d%s", qs, checkBeta(beta) ? "" : "(BAD)");
            if (r <= 8) {
                std::printf(" [J1 q:");
                for (size_t p = 0; p < J1.size(); ++p) std::printf(" %d->%d", J1[p], qv[p]);
                std::printf("]");
            }
        }
        std::printf("\n");
    }
    return 0;
}
