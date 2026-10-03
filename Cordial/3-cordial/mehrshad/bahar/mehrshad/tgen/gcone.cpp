// gcone nmax [check]  --  asymptotic shape of the zones (Proposition G15), exact rationals.
// Class Z with a bad parity pi*.  Dropping all O(n^2) terms of Theorem G1 (limit m,k -> infinity,
// rho = k/m), an element with 1 <= q < r gives the ratio interval
//   I(q,r) = { rho > 0 :  r*rho <= 2r-3q ,  rho*(W(3r-4q) - 3Dr) >= q(W+3D) ,  rho*r(3D-W) <= W(4r-3q) - 3Dq },
//   D = r-q, W = 2n-q-r (= max |b-c|);   and I(q,r) = 1/I(r,q) for q > r.
// Parity of (K) restricts (q,r):  both sides bad (2-adic): q = r (mod 2);  A bad only: r odd if pi*=0,
// q even if pi*=1.  The diagonal zone lies asymptotically inside U I(q,r) (both bad), and the upper edge
// of the A-side wedge has slope rho* = sup U I(q,r) (A bad only).
// With 'check', the zone data of cls/ and the exact solver are compared with the prediction.
#include "gcore.h"
using namespace gc;
struct Q { long long p, q; };   // rational p/q, q > 0
static Q mk(long long a, long long b) { if (b < 0) { a = -a; b = -b; } long long g = __gcd(llabs(a), b); if (g == 0) g = 1; return {a / g, b / g}; }
static bool lessQ(Q a, Q b) { return (__int128)a.p * b.q < (__int128)b.p * a.q; }
static double dv(Q a) { return (double)a.p / a.q; }
// interval for 1 <= q < r (lo, hi, empty flag)
static bool interval(int n, int q, int r, Q& lo, Q& hi) {
    long long D = r - q, W = 2LL * n - q - r; if (W < 0) return false;
    lo = mk(0, 1); hi = mk(2LL * r - 3LL * q, r); bool hiInf = false;
    if (hi.p <= 0) return false;
    long long c2 = W * (3LL * r - 4LL * q) - 3 * D * r, r2 = q * (W + 3 * D);
    if (c2 <= 0) return false; Q l2 = mk(r2, c2); if (lessQ(lo, l2)) lo = l2;
    long long c3 = (long long)r * (3 * D - W), r3 = W * (4LL * r - 3LL * q) - 3 * D * q;
    if (c3 > 0) { Q h3 = mk(r3, c3); if (lessQ(h3, hi)) hi = h3; } else if (c3 == 0) { if (r3 < 0) return false; } else { if (r3 < 0) { Q l3 = mk(r3, c3); if (lessQ(lo, l3)) lo = l3; } }
    (void)hiInf; return !lessQ(hi, lo);
}
int main(int argc, char** argv) {
    int NMAX = atoi(argv[1]); bool check = argc > 2;
    printf("n  t  K1*  type     | diagonal cone (both sides bad)            | A-side wedge: upper slope rho*\n");
    for (int n = 3; n <= NMAX; n++) for (int t = 1; t <= n; t++) {
        int pb = badParity(n, t); if (pb < 0) continue;
        long long K1 = (long long)n * (2 * n - t) / 3;
        // diagonal
        string diag = "-"; vector<pair<Q,Q>> ivs;
        if (pb == 1) { for (int q = 1; q <= n; q++) for (int r = 1; r <= n; r++) { if (q == r || (q + r) % 2) continue;
                Q lo, hi; if (q < r) { if (!interval(n, q, r, lo, hi)) continue; } else { Q l2, h2; if (!interval(n, r, q, l2, h2)) continue; lo = mk(h2.q, h2.p); hi = l2.p == 0 ? mk(1000000, 1) : mk(l2.q, l2.p); }
                ivs.push_back({lo, hi}); }
            if (ivs.empty()) diag = "EMPTY (class is NO for all large m,k)";
            else { Q L = ivs[0].first, H = ivs[0].second; for (auto& iv : ivs) { if (lessQ(iv.first, L)) L = iv.first; if (lessQ(H, iv.second)) H = iv.second; }
                char buf[128]; snprintf(buf, 128, "k/m in [%lld/%lld, %lld/%lld] = [%.3f, %.3f] (hull of %zu intervals)", L.p, L.q, H.p, H.q, dv(L), dv(H), ivs.size()); diag = buf; } }
        else diag = "EMPTY (parity: NO for all m,k)";
        // A-side wedge: A bad, D good: allowed (q,r): pi*=0 -> r odd ; pi*=1 -> q even ; need r >= 1
        Q best = mk(0, 1); bool any = false;
        for (int q = 0; q <= n; q++) for (int r = 1; r <= n; r++) { if (pb == 0 && r % 2 == 0) continue; if (pb == 1 && q % 2) continue; if (q == r) continue;
            Q lo, hi; if (q == 0) continue;
            if (q < r) { if (!interval(n, q, r, lo, hi)) continue; } else { Q l2, h2; if (!interval(n, r, q, l2, h2)) continue; hi = l2.p == 0 ? mk(1000000, 1) : mk(l2.q, l2.p); }
            if (!any || lessQ(best, hi)) best = hi; any = true; }
        char wb[96]; if (any) snprintf(wb, 96, "%lld/%lld = %.4f  (= %.4f n)", best.p, best.q, dv(best), dv(best) / n); else snprintf(wb, 96, "none");
        printf("%-2d %-2d %-4lld %-8s | %-42s | %s\n", n, t, K1, pb == 0 ? "parity" : "2-adic", diag.c_str(), wb);
    }
    if (check) {
        // compare with the exact solver far out: diagonal classes of (6,4),(8,4) and wedge classes
        struct Cs { int n, t; } cs[] = {{6, 4}, {8, 4}, {9, 2}, {3, 1}, {5, 1}, {7, 5}, {9, 1}};
        for (auto c : cs) { int n = c.n, t = c.t; Graph G = circulant(n, [&] { vector<int> v; for (int i = 0; i < t; i++) v.push_back(i); return v; }()); auto P = computeProfile(G);
            int pb = badParity(n, t); double mnD = 1e9, mxD = 0, mxW = 0; int cntD = 0, cntW = 0;
            for (long long m = 600; m <= 606; m++) for (long long k = 1; k <= 8 * m; k++) { if (!classZ(m, k, n, t)) continue;
                bool Ab = ((m + t - n) & 1) == pb, Db = ((k + t - n) & 1) == pb;
                if (Ab && Db && pb == 1) { if (solveG(m, k, P)) { cntD++; mnD = min(mnD, (double)k / m); mxD = max(mxD, (double)k / m); } }
                else if (Ab && !Db) { if (k > 2 * m + 4 * n && solveG(m, k, P)) { cntW++; mxW = max(mxW, (double)k / m); } } }
            printf("check n=%d t=%d (m in [600,606]): diagonal YES k/m in [%.3f, %.3f] (%d pts);  wedge YES above 2m: max k/m = %.3f (%d pts)\n", n, t, cntD ? mnD : 0, mxD, cntD, mxW, cntW);
        }
    }
}
