// ============================================================================
//  fam_t2k1.cpp  —  explore the two-run family for t = 2, k = 1
//     b_i = i,  a = 4n (one A-vertex; A-extension gives every m),
//     c_j = x + (n-1-j)  for p <= j <= n-1   (run R1, labels x..x+n-1-p)
//     c_j = y + (p-1-j)  for 0 <= j <= p-1   (run R2, labels y..y+p-1)
//     D = {delta}
//  For every n prints all (p, x, y, delta) that give a graceful labeling.
//  usage: fam_t2k1 nmin nmax
// ============================================================================
#include "../ala.h"
#include <cstdlib>

int main(int argc, char** argv) {
    int n1 = argc > 1 ? std::atoi(argv[1]) : 3, n2 = argc > 2 ? std::atoi(argv[2]) : 16;
    for (int n = n1; n <= n2; ++n) {
        const ll Q = 3LL * n;
        int count = 0;
        std::printf("n=%d:", n);
        for (int p = 1; p <= n - 1; ++p)
            for (ll x = n; x < Q + n; ++x)
                for (ll y = n; y < Q + n; ++y) {
                    // quick reject: runs overlap
                    ll e1 = x + (n - 1 - p), e2 = y + p - 1;
                    if (!(e1 < y || e2 < x)) continue;
                    if (e1 >= Q + n || e2 >= Q + n) continue;
                    for (ll delta = n; delta < Q + n; ++delta) {
                        if ((delta >= x && delta <= e1) || (delta >= y && delta <= e2)) continue;
                        Labeling L = emptyLabeling(1, n, 2, 1);
                        L.a[0] = Q + n;
                        for (int i = 0; i < n; ++i) L.b[i] = i;
                        for (int j = p; j < n; ++j) L.c[j] = x + (n - 1 - j);
                        for (int j = 0; j < p; ++j) L.c[j] = y + (p - 1 - j);
                        L.d[0] = delta;
                        if (verifyGraceful(L).empty()) {
                            if (count < 12) std::printf(" (p=%d,x=%lld,y=%lld,d=%lld)", p, x, y, delta);
                            ++count;
                        }
                    }
                }
        std::printf("  total=%d\n", count);
    }
    return 0;
}
