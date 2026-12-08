// gzone n t gi al ka mode [c]  --  exact description of a ZONE of Ala(m, G, k) (class Z, unique target).
//   mode D : diagonal zone  {m = al, k = ka (mod 6)}                        (both sides "bad")
//   mode W : wedge zone     {m = al, k = ka (mod 6), k >= 2m + c}           (A side bad)
// A profile element e is ACTIVE if the linear relaxation of Theorem G1 (with e fixed) is feasible on
// the zone intersected with {m >= M0, k >= M0} for every M0 (tested for M0 = 10^9) and e passes the
// exact congruence test.  For every non-active element we compute (binary search) the least M0 = m0(e)
// beyond which it is infeasible; m0 = max m0(e).  Then (Theorem, exact):
//   for m, k >= m0 in the zone:  Ala(m,G,k) is 3-cordial  <=>  some ACTIVE element works.
// The program prints m0, the active elements, checks the statement against the full solver on a
// window, and draws the zone.
#include "gcore.h"
#include <thread>
#include <atomic>
using namespace gc;
typedef __int128 I;
int n, t;
static I gcdI(I a, I b) { if (a < 0) a = -a; if (b < 0) b = -b; while (b) { I x = a % b; a = b; b = x; } return a; }
struct Row { I c[5]; };
static void norm(Row& r) { I g = 0; for (int i = 0; i < 5; i++) g = gcdI(g, r.c[i]); if (g > 1) for (int i = 0; i < 5; i++) r.c[i] /= g; }
static bool feasible(vector<Row> rows) {
    for (int v = 4; v >= 1; v--) { vector<Row> pos, neg, nr;
        for (auto& r : rows) { if (r.c[v] > 0) pos.push_back(r); else if (r.c[v] < 0) neg.push_back(r); else nr.push_back(r); }
        for (auto& Pp : pos) for (auto& Nn : neg) { Row R; I a = Pp.c[v], b = -Nn.c[v]; for (int i = 0; i < 5; i++) R.c[i] = Pp.c[i] * b + Nn.c[i] * a; R.c[v] = 0; norm(R);
            bool triv = true; for (int i = 1; i < 5; i++) if (R.c[i]) triv = false; if (triv) { if (R.c[0] < 0) return false; continue; } nr.push_back(R); }
        sort(nr.begin(), nr.end(), [](const Row& x, const Row& y) { for (int i = 0; i < 5; i++) if (x.c[i] != y.c[i]) return x.c[i] < y.c[i]; return false; });
        nr.erase(unique(nr.begin(), nr.end(), [](const Row& x, const Row& y) { for (int i = 0; i < 5; i++) if (x.c[i] != y.c[i]) return false; return true; }), nr.end());
        rows = nr; if (rows.size() > 20000) return true; }
    for (auto& r : rows) if (r.c[0] < 0) return false; return true; }
struct Aff { I c[5]; };
static Aff A(I c0, I cm, I ck, I cp, I ca) { return Aff{{c0, cm, ck, cp, ca}}; }
static Aff operator+(Aff x, Aff y) { for (int i = 0; i < 5; i++) x.c[i] += y.c[i]; return x; }
static Aff operator-(Aff x, Aff y) { for (int i = 0; i < 5; i++) x.c[i] -= y.c[i]; return x; }
static Aff operator*(I s, Aff x) { for (int i = 0; i < 5; i++) x.c[i] *= s; return x; }
static Row ge(Aff x) { Row r; for (int i = 0; i < 5; i++) r.c[i] = x.c[i]; norm(r); return r; }

static bool modPossible(const PT& e, int M0, int K0) {   // unique target in class Z: ev = ee = 0, dl = De = 0
    int q = e.q, r = e.r, b = e.b, c = e.c; long long mu = e.mu, X = e.X;
    long long L1 = 2 * max(1, abs(q - r)), L2 = 2 * max(1, abs(b - c)); long long L = L1 / __gcd(L1, L2) * L2;
    for (long long i = 0; i < L; i++) for (long long j = 0; j < L; j++) {
        long long m = M0 + 6 * i, k = K0 + 6 * j, N = m + 2LL * n + k, E = (long long)n * (m + k + t);
        long long v1 = N / 3, e1 = E / 3, W = v1 - q - r;
        long long num = (long long)n * W + (m + t) * q + (k + t) * r - 2 * mu - e1; if (num & 1) continue;
        long long H = num / 2, sg = -b - c, rhs = -H - mu - X - (long long)c * sg;
        auto odd = [](long long x) { return (x % 2 + 2) % 2; };
        if (q != r) { if ((H - (long long)r * W) % (q - r)) continue; long long p = (H - (long long)r * W) / (q - r), s = W - p;
            if (b != c) { if (rhs % (b - c)) continue; long long a = rhs / (b - c), d = sg - a; if (odd(a - (m - p)) || odd(d - (k - s))) continue; return true; }
            else { if (odd(sg - (m + k - W))) continue; return true; } }
        else { if (b != c && rhs % (b - c)) continue; if (odd(sg - (m + k - W))) continue; return true; }
    }
    return false;
}
// LP for element e on { m >= M0, k >= K0, (mode W) k >= 2m + c }
static bool lpFeasible(const PT& e, long long M0, long long K0, char mode, long long cW) {
    int q = e.q, r = e.r, mu = e.mu, b = e.b, c = e.c, X = e.X;
    Aff one = A(6, 0, 0, 0, 0), m6 = A(0, 6, 0, 0, 0), k6 = A(0, 0, 6, 0, 0), p6 = A(0, 0, 0, 6, 0), a6 = A(0, 0, 0, 0, 6);
    Aff v1 = A(4 * n, 2, 2, 0, 0), W = v1 - (I)(q + r) * one, e1 = A(2LL * n * t, 2 * n, 2 * n, 0, 0), s = W - p6;
    Aff eq1 = (I)n * (p6 + s) + (I)q * (m6 + (I)t * one) + (I)r * (k6 + (I)t * one) - (I)2 * ((I)q * p6 + (I)r * s + (I)mu * one) - e1;
    int sg = -b - c; Aff eq2 = (I)(b - c) * a6 + (I)(c * sg) * one + (I)X * one + (I)q * p6 + (I)r * s + (I)mu * one;
    vector<Row> rows{ge(eq1), ge((I)-1 * eq1), ge(eq2), ge((I)-1 * eq2), ge(p6), ge(m6 - p6), ge(s), ge(k6 - s), ge(m6 - p6 - a6), ge(m6 - p6 + a6)};
    Aff d = (I)sg * one - a6, ks = k6 - s; rows.push_back(ge(ks - d)); rows.push_back(ge(ks + d));
    rows.push_back(ge(m6 - (I)M0 * one)); rows.push_back(ge(k6 - (I)K0 * one));
    if (mode == 'W') rows.push_back(ge(k6 - (I)2 * m6 - (I)cW * one));
    return feasible(rows);
}
int main(int argc, char** argv) {
    n = atoi(argv[1]); t = atoi(argv[2]); int gi = atoi(argv[3]), al = atoi(argv[4]), ka = atoi(argv[5]); char mode = argv[6][0]; long long cW = argc > 7 ? atoll(argv[7]) : 0;
    int WIN = argc > 8 ? atoi(argv[8]) : 120;
    auto Gs = enumerateCached(n, t); Graph G = Gs[gi - 1]; auto P = computeProfile(G);
    // mode V (zone m >= 2k + c): work with the transposed core, Ala(m,G,k) = Ala(k,G^T,m); coordinates swapped
    if (mode == 'V') { Profile Q; Q.n = P.n; Q.t = P.t; for (auto e : P.el) Q.el.push_back({e.r, e.c, e.q, e.b, e.mu, e.X}); Q.buildGroups(); P = Q;
        Graph H; H.n = n; H.t = t; H.rows.assign(n, 0); for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) if ((G.rows[i] >> j) & 1u) H.rows[j] |= 1u << i; G = H;
        swap(al, ka); mode = 'W'; printf("(mode V: transposed core G^T, coordinates (m,k) below are (k,m) of the original)\n"); }
    int m0r = al; while (m0r < 1) m0r += 6; int k0r = ka; while (k0r < 1) k0r += 6;
    { long long N = m0r + 2LL * n + k0r, E = (long long)n * (m0r + k0r + t); if (N % 3 || E % 3) { printf("class is not in Z\n"); return 1; } }
    vector<PT> active; long long m0 = 1; vector<int> isAct(P.el.size(), 0);
    vector<long long> need(P.el.size(), 0);
    atomic<int> nx(0); vector<thread> th;
    for (int T = 0; T < 28; T++) th.emplace_back([&] { for (;;) { int i = nx++; if (i >= (int)P.el.size()) break; const PT& e = P.el[i];
        if (!modPossible(e, m0r, k0r)) { need[i] = 0; continue; }
        const long long BIG = 1000000000LL;
        if (lpFeasible(e, BIG, BIG, mode, cW)) { isAct[i] = 1; continue; }
        long long lo = 0, hi = BIG;   // infeasible at hi; find least M with infeasible
        if (!lpFeasible(e, 1, 1, mode, cW)) { need[i] = 1; continue; }
        while (hi - lo > 1) { long long mid = (lo + hi) / 2; if (lpFeasible(e, mid, mid, mode, cW)) lo = mid; else hi = mid; }
        need[i] = hi; } });
    for (auto& x : th) x.join();
    for (size_t i = 0; i < P.el.size(); i++) { if (isAct[i]) active.push_back(P.el[i]); else m0 = max(m0, need[i]); }
    printf("ZONE n=%d t=%d G%d [%s]  class m=%d k=%d (mod 6)  mode %c%s\n", n, t, gi, graphStr(G).c_str(), al, ka, mode, mode == 'W' ? (" k>=2m" + to_string(cW)).c_str() : "");
    printf("m0 = %lld : for m,k >= m0 in the zone, YES <=> some active element works.\n", m0);
    map<pair<int,int>, int> byqr; for (auto& e : active) byqr[{e.q, e.r}]++;
    printf("active elements: %zu ; by (q,r):", active.size()); for (auto& [k, v] : byqr) printf(" (%d,%d):%d", k.first, k.second, v); printf("\n");
    set<PT> act(active.begin(), active.end());
    // check on a window
    long long mis = 0, tot = 0, yes = 0;
    vector<string> pic;
    for (long long m = m0; m <= m0 + WIN; m++) { if ((m - al) % 6) continue; string row;
        for (long long k = max(m0, 1LL); k <= m0 + 2 * WIN + 40; k++) { if ((k - ka) % 6) { continue; }
            if (mode == 'W' && k < 2 * m + cW) { row += ' '; continue; }
            bool full = solveG(m, k, P), part = solveG(m, k, P, nullptr, [&](const PT& e) { return act.count(e) > 0; });
            tot++; yes += full; if (full != part) mis++; row += full ? '.' : '#'; }
        char buf[32]; snprintf(buf, 32, "%5lld ", m); pic.push_back(buf + row); }
    printf("window check (m in [m0,m0+%d]): %lld points, %lld YES, mismatches full-vs-active = %lld\n", WIN, tot, yes, mis);
    printf("map (rows m, columns k = %lld, %lld+6, ... ; '.'=YES '#'=NO):\n", (long long)((max(m0, 1LL) + 5 - ka) / 6 * 6 + ka), (long long)((max(m0, 1LL) + 5 - ka) / 6 * 6 + ka));
    for (auto& s : pic) printf("%s\n", s.c_str());
    if (argc > 9) { FILE* f = fopen(argv[9], "w"); fprintf(f, "# active elements for zone n=%d t=%d G%d class (%d,%d) mode %c c=%lld, m0=%lld\n# q b r c mu X\n", n, t, gi, al, ka, mode, cW, m0);
        for (auto& e : active) fprintf(f, "%d %d %d %d %d %d\n", e.q, e.b, e.r, e.c, e.mu, e.X); fclose(f); }
}
