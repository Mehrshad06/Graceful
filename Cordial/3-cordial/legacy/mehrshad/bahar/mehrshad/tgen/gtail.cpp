// gtail n1 n2 MMAX -- row tails for general t (Theorem G23).  For every (n,t,core), every row m <= MMAX
// and every class s = (m+k) mod 3, compare the exact tail (k >= K*, Theorem G6) with the threshold rule
//   NO-tail  <=  m < T(s,pi),   pi = (n+m+t) mod 2,   T(s,pi) = min_{K in K_s} J(K,pi) - (n-t),
//   J(K,pi) = min{ K/q : 1<=q<=n, q | K, K/q = pi (mod 2) }.
// The implication "m < T => NO" is a theorem; the converse ("Conjecture B_t") is tested.
#include "gcore.h"
using namespace gc;
int n, t;
vector<long long> Kset(int s) {   // all K1 = n v1 - e1 over admissible targets when (m+k) = s (mod 3)
    vector<long long> out; long long Nres = ((s + 2LL * n) % 3 + 3) % 3, Eres = ((long long)n * (s + t) % 3 + 3) % 3;
    auto eps = [](long long r) { vector<int> v; if (r == 0) v = {0}; else if (r == 1) v = {-1, 2}; else v = {-2, 1}; return v; };
    for (int ev : eps(Nres)) for (int ee : eps(Eres)) { long long x = (long long)n * (2 * n - t + ev) - ee; if (x % 3 == 0) out.push_back(x / 3); }
    return out;
}
long long J(long long K, int pi) { long long best = LLONG_MAX; if (K == 0) return 0; if (K < 0) return LLONG_MAX;
    for (int q = 1; q <= n; q++) if (K % q == 0 && ((K / q) % 2 + 2) % 2 == pi) best = min(best, K / q); return best; }
int main(int argc, char** argv) {
    int n1 = atoi(argv[1]), n2 = atoi(argv[2]), MMAX = atoi(argv[3]);
    for (n = n1; n <= n2; n++) for (t = 1; t <= n; t++) {
        long long T[3][2]; for (int s = 0; s < 3; s++) for (int pi = 0; pi < 2; pi++) { long long b = LLONG_MAX; for (long long K : Kset(s)) b = min(b, J(K, pi)); T[s][pi] = b == LLONG_MAX ? LLONG_MAX : b - (n - t); }
        auto Gs = enumerateCached(n, t); int viol = 0, convFail = 0, convFailSmall = 0, rows = 0;
        for (size_t gi = 0; gi < Gs.size(); gi++) { auto P = computeProfile(Gs[gi]);
            for (int m = 1; m <= MMAX; m++) { long long Kr = 6LL * m * n + 2LL * m + 6LL * n * n + 7LL * n + 3LL * n * t + 6, Ks = max(Kr, 2LL * m + 4LL * n + 3);
                for (int s = 0; s < 3; s++) { long long k = Ks; while (((m + k) % 3 + 3) % 3 != s) k++;
                    bool no = !solveG(m, (int)k, P); int pi = (n + m + t) % 2; bool pred = m < T[s][pi]; rows++;
                    if (pred && !no) { viol++; printf("  VIOLATION n=%d t=%d G%zu m=%d s=%d\n", n, t, gi + 1, m, s); }
                    if (!pred && no) { if (m >= n) convFail++; else convFailSmall++; } } } }
        printf("n=%d t=%d: T(s,pi) =", n, t); for (int s = 0; s < 3; s++) for (int pi = 0; pi < 2; pi++) { if (T[s][pi] == LLONG_MAX) printf(" inf"); else printf(" %lld", T[s][pi]); }
        printf("  | row-classes tested %d, theorem violations %d, converse fails: m>=n %d, m<n %d\n", rows, viol, convFail, convFailSmall); fflush(stdout);
    }
}
