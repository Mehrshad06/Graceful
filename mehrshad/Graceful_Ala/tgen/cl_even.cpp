// ============================================================================
//  cl_even.cpp  —  core lemma for t = 2, n = 2r with r EVEN (n = 0 mod 4)
//  gamma = identity with the middle swap (r-1 <-> r)
//  beta(2a+b) = r*b + psi_b(a)  with psi_0, psi_1 permutations of [0,r)
//  Enumerates all (psi_0, psi_1) and prints those that work.
//  usage: cl_even r [maxprint]
// ============================================================================
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <vector>

int main(int argc, char** argv) {
    int r = std::atoi(argv[1]);
    int maxp = argc > 2 ? std::atoi(argv[2]) : 20;
    int n = 2 * r, t = 2;
    std::vector<int> gam(n);
    for (int j = 0; j < n; ++j) gam[j] = j;
    std::swap(gam[r - 1], gam[r]);
    std::vector<int> p0(r), p1(r);
    for (int a = 0; a < r; ++a) p0[a] = a;
    long long cnt = 0;
    std::vector<int> beta(n);
    std::vector<char> seen(4 * n * n + 10);
    do {
        for (int a = 0; a < r; ++a) p1[a] = a;
        do {
            for (int a = 0; a < r; ++a) { beta[2 * a] = p0[a]; beta[2 * a + 1] = r + p1[a]; }
            // values
            long long mn = 1LL << 60, mx = -(1LL << 60);
            std::vector<long long> vals;
            for (int i = 0; i < n; ++i)
                for (int s = 0; s < t; ++s) {
                    long long v = gam[(i + s) % n] - 2LL * beta[i];
                    vals.push_back(v);
                    mn = std::min(mn, v); mx = std::max(mx, v);
                }
            if (mx - mn + 1 != (long long)t * n) continue;
            std::fill(seen.begin(), seen.begin() + t * n, 0);
            bool ok = true;
            for (long long v : vals) { if (seen[v - mn]) { ok = false; break; } seen[v - mn] = 1; }
            if (!ok) continue;
            ++cnt;
            if (cnt <= maxp) {
                std::printf("psi0:"); for (int x : p0) std::printf(" %d", x);
                std::printf("  psi1:"); for (int x : p1) std::printf(" %d", x);
                std::printf("   (min %lld)\n", mn);
            }
        } while (std::next_permutation(p1.begin(), p1.end()));
    } while (std::next_permutation(p0.begin(), p0.end()));
    std::printf("r=%d : %lld block solutions\n", r, cnt);
    return 0;
}
