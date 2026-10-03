// gclassify n t gi [GRID] [TM] [out]  --  computer-assisted classification of Ala(m, G, k) for ONE core
// G (the gi-th t-regular class on n+n vertices, gi = 1..).  Generalises ../classify2.cpp (t = 1) to
// an arbitrary core: the core enters only through its profile Pi(G).  No m<->k symmetry is assumed:
// the transposed core G^T (profile with (q,b) <-> (r,c)) is used for the "r-side" and for columns.
//
// Proved moves (hold for EVERY core, they only touch the complete parts A-B and C-D):
//   L1' : witness with q = 0                         (m,k) -> (m+3, k)
//   L3(s): q = 0, r >= 1, D=b-c, Da=-3sr/D integer, |Da|<=3s, Da = s (mod 2)   (m,k) -> (m+3s, k+6s)
//   and the transposed moves for r = 0 witnesses.
// NO-strips are proved by exact Fourier-Motzkin elimination on the linear relaxation of Theorem G1
// (plus the exact class-invariant parity of the cut equation).
#include "gcore.h"
#include <thread>
#include <atomic>
#include <mutex>
using namespace gc;
typedef __int128 I;
int n, t, GD, TM;
Graph G, GT; Profile P, PTr;
template<class F> void parfor(int lo, int hi, F f) { int T = 28; atomic<int> nx(lo); vector<thread> th;
    for (int i = 0; i < T; i++) th.emplace_back([&] { for (;;) { int j = nx++; if (j > hi) break; f(j); } }); for (auto& x : th) x.join(); }
static bool tValid(int r, int D, int s) { if (D == 0 || r < 1) return false; if ((3 * s * r) % D) return false; int Da = -3 * s * r / D; return abs(Da) <= 3 * s && ((Da - s) % 2 == 0); }
Profile transposeProfile(const Profile& A) { Profile B; B.n = A.n; B.t = A.t; for (auto e : A.el) B.el.push_back({e.r, e.c, e.q, e.b, e.mu, e.X}); B.buildGroups(); return B; }
Graph transposeGraph(const Graph& A) { Graph B; B.n = A.n; B.t = A.t; B.rows.assign(A.n, 0); for (int i = 0; i < A.n; i++) for (int j = 0; j < A.n; j++) if ((A.rows[i] >> j) & 1u) B.rows[j] |= 1u << i; return B; }

// ---- verification of every witness on the real graph (realisations cached per profile element)
mutex mtx; map<tuple<int,int,int,int,int,int,int>, pair<vector<int>,vector<int>>> realCache; atomic<long long> verified(0);
bool checkW(const Graph& Gr, int side, int m, int k, const Witness& w) {
    auto key = make_tuple(side, w.e.q, w.e.b, w.e.r, w.e.c, w.e.mu, w.e.X);
    pair<vector<int>,vector<int>> BC;
    { lock_guard<mutex> lk(mtx); auto it = realCache.find(key); if (it != realCache.end()) BC = it->second; }
    if (BC.first.empty()) { if (!realise(Gr, w.e, BC.first, BC.second)) return false; lock_guard<mutex> lk(mtx); realCache[key] = BC; }
    Labeling L; L.B = BC.first; L.C = BC.second; L.A = layerLab(m, w.p, w.a); L.D = layerLab(k, w.s, w.d);
    bool ok = verifyLabeling(Gr, m, k, L); if (ok) verified++; return ok;
}
template<class Pred> bool hasW(const Profile& Pr, const Graph& Gr, int side, int m, int k, Pred pred) {
    Witness w; if (!solveG(m, k, Pr, &w, pred)) return false;
    if (!checkW(Gr, side, m, k, w)) { fprintf(stderr, "BAD WITNESS m=%d k=%d\n", m, k); exit(1); } return true; }

// ---------------- strip LP prover ----------------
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
// Exact congruence test: can p, s, a, d all be integers with the right parities for SOME point
// (m,k) = (M0+6i, K0+6j) of the residue class?  (All quantities are integer-affine in (i,j), so it
// suffices to test (i,j) modulo L = lcm(2|q-r|, 2|b-c|).)  Returning false proves the element and
// target impossible on the whole class, independently of any inequality.
static bool modPossible(const PT& e, long long ev, long long ee, int dl, int De, int M0, int K0) {
    int q = e.q, r = e.r, b = e.b, c = e.c; long long mu = e.mu, X = e.X;
    long long L1 = 2 * max(1, abs(q - r)), L2 = 2 * max(1, abs(b - c)); long long L = L1 / __gcd(L1, L2) * L2;
    int m0 = M0; while (m0 < 1) m0 += 6; int k0 = K0; while (k0 < 1) k0 += 6;
    for (long long i = 0; i < L; i++) for (long long j = 0; j < L; j++) {
        long long m = m0 + 6 * i, k = k0 + 6 * j, N = m + 2LL * n + k, E = (long long)n * (m + k + t);
        if ((N + ev) % 3 || (E + ee) % 3) return true;             // should not happen; be safe
        long long v1 = (N + ev) / 3, e1 = (E + ee) / 3, W = v1 - q - r;
        long long num = (long long)n * W + (m + t) * q + (k + t) * r - 2 * mu - e1; if (num & 1) continue;
        long long H = num / 2, sg = dl - b - c, rhs = De - H - mu - X - (long long)c * sg;
        auto odd = [](long long x) { return (x % 2 + 2) % 2; };
        if (q != r) { if ((H - (long long)r * W) % (q - r)) continue; long long p = (H - (long long)r * W) / (q - r), s = W - p;
            if (b != c) { if (rhs % (b - c)) continue; long long a = rhs / (b - c), d = sg - a;
                if (odd(a - (m - p)) || odd(d - (k - s))) continue; return true; }
            else { if (odd(sg - (m + k - W))) continue; return true; } }
        else { if (b != c && rhs % (b - c)) continue; if (odd(sg - (m + k - W))) continue; return true; }
    }
    return false;
}
// NO-proof for { m=M0, k=K0 (mod 6), m >= mlo, k >= slope*m + cc } for the core with profile Pr.
static bool stripNO(const Profile& Pr, int M0, int K0, int mlo, long long cc, int slope = 2, long long ccHi = LLONG_MAX) {
    int mr = M0; while (mr < max(1, mlo)) mr += 6; long long kr = K0; while (kr < (long long)slope * mr + cc || kr < 1) kr += 6;
    long long N = mr + 2LL * n + kr, E = (long long)n * (mr + kr + t);
    auto VT = balancedTargets(N), ET = balancedTargets(E);
    for (const auto& e : Pr.el) { int q = e.q, r = e.r, mu = e.mu, b = e.b, c = e.c, X = e.X;
        for (auto [v1r, dl] : VT) for (auto [e1r, De] : ET) { long long ev = 3LL * v1r - N, ee = 3LL * e1r - E;
            long long W0 = v1r - q - r; long long num0 = (long long)n * W0 + (long long)(mr + t) * q + (long long)(kr + t) * r - 2LL * mu - e1r; if (num0 & 1) continue;
            Aff one = A(6, 0, 0, 0, 0), m6 = A(0, 6, 0, 0, 0), k6 = A(0, 0, 6, 0, 0), p6 = A(0, 0, 0, 6, 0), a6 = A(0, 0, 0, 0, 6);
            Aff v1 = A(2 * (2 * n + ev), 2, 2, 0, 0), W = v1 - (I)(q + r) * one, e1 = A(2 * ((long long)n * t + ee), 2 * n, 2 * n, 0, 0), s = W - p6;
            Aff eq1 = (I)n * (p6 + s) + (I)q * (m6 + (I)t * one) + (I)r * (k6 + (I)t * one) - (I)2 * ((I)q * p6 + (I)r * s + (I)mu * one) - e1;
            int sg = dl - b - c; Aff eq2 = (I)(b - c) * a6 + (I)(c * sg) * one + (I)X * one + (I)q * p6 + (I)r * s + (I)mu * one - (I)De * one;
            vector<Row> rows{ge(eq1), ge((I)-1 * eq1), ge(eq2), ge((I)-1 * eq2), ge(p6), ge(m6 - p6), ge(s), ge(k6 - s), ge(m6 - p6 - a6), ge(m6 - p6 + a6)};
            Aff d = (I)sg * one - a6, ks = k6 - s; rows.push_back(ge(ks - d)); rows.push_back(ge(ks + d));
            rows.push_back(ge(m6 - (I)mlo * one)); rows.push_back(ge(k6 - (I)slope * m6 - (I)cc * one));
            if (ccHi != LLONG_MAX) rows.push_back(ge((I)ccHi * one + (I)slope * m6 - k6));
            if (feasible(rows) && modPossible(e, ev, ee, dl, De, M0, K0)) return false; } }
    return true;
}

struct Side { bool ok = false; int ctop = 0; int M = 0; };
// q-side analysis (q = 0 witnesses + lifting cones) for one core profile; qm = grid masks.
Side analyse(const vector<vector<int>>& qm, int beta, int kappa) {
    Side res; int c0 = ((kappa - 2 * beta) % 6 + 6) % 6;
    int L = 1; for (int s = 1; s <= TM; s++) L = L / __gcd(L, s) * s; int PP = 3 * L; int LB = 3 * TM + 3;
    int cHi = GD; while (((cHi - c0) % 6 + 6) % 6) cHi--;
    int Hm = GD + 6 * PP; vector<int> prev; bool havePrev = false;
    for (int c = cHi; c >= -2 * GD; c -= 6) {
        vector<int> S(Hm + 1, 0);
        for (int m = 1; m <= Hm; m++) { if (m % 3 != beta) continue; long long k = 2LL * m + c; if (k < 1) continue;
            int st = 0; if (m <= GD && k <= GD) st |= qm[m][k];
            for (int s = 1; s <= TM; s++) { int mp = m - 3 * s; if (mp >= 1 && (S[mp] >> s & 1)) st |= 1 | (1 << s); }
            if (havePrev && m - 3 >= 1 && prev[m - 3]) st |= prev[m - 3];
            S[m] = st; }
        bool per = true; for (int m = Hm - PP - LB - 3; m <= Hm - PP; m++) if (m >= 1 && m % 3 == beta && S[m] != S[m + PP]) per = false;
        if (Hm - PP - LB - 3 <= GD + 3 * TM + 3) per = false;
        if (!per) { res.ok = false; res.ctop = -999999; return res; }
        bool full = true; for (int m = Hm - PP; m <= Hm; m++) if (m % 3 == beta && 2LL * m + c >= 1 && !S[m]) full = false;
        if (full) { int M = Hm; for (int m = Hm; m >= 1; m--) { if (m % 3 != beta || 2LL * m + c < 1) continue; if (!S[m]) break; M = m; }
            res.ok = true; res.ctop = c; res.M = M; return res; }
        prev = S; havePrev = true;
    }
    return res;
}

int main(int argc, char** argv) {
    n = atoi(argv[1]); t = atoi(argv[2]); int gi = atoi(argv[3]); GD = argc > 4 ? atoi(argv[4]) : 150; TM = argc > 5 ? atoi(argv[5]) : 6;
    const char* outp = argc > 6 ? argv[6] : nullptr; FILE* out = outp ? fopen(outp, "w") : stdout;
    auto Gs = enumerateCached(n, t); G = Gs[gi - 1]; GT = transposeGraph(G);
    P = computeProfile(G); PTr = transposeProfile(P);
    bool selfT = isoSP(G, GT);
    // grid masks for both orientations
    auto grid = [&](const Profile& Pr, const Graph& Gr, int side) {
        vector<vector<int>> qm(GD + 1, vector<int>(GD + 1, 0));
        // sub-profiles: q = 0 elements, and q = 0 elements valid for lifting step s
        vector<Profile> sub(TM + 1); for (auto& S : sub) { S.n = Pr.n; S.t = Pr.t; }
        for (auto& e : Pr.el) if (e.q == 0) { sub[0].el.push_back(e); for (int s = 1; s <= TM; s++) if (tValid(e.r, e.b - e.c, s)) sub[s].el.push_back(e); }
        for (auto& S : sub) S.buildGroups();
        auto all = [](const PT&) { return true; };
        parfor(1, GD, [&](int m) { for (int k = 1; k <= GD; k++) { int mask = 0;
            if (hasW(sub[0], Gr, side, m, k, all)) { mask |= 1;
                for (int s = 1; s <= TM; s++) if (!sub[s].el.empty() && hasW(sub[s], Gr, side, m, k, all)) mask |= 1 << s; }
            qm[m][k] = mask; } });
        return qm; };
    auto qmG = grid(P, G, 0); auto qmT = selfT ? qmG : grid(PTr, GT, 1);
    Side qsG[3][6], qsT[3][6];
    parfor(0, 17, [&](int i) { qsG[i / 6][i % 6] = analyse(qmG, i / 6, i % 6); });
    if (selfT) { for (int i = 0; i < 18; i++) qsT[i / 6][i % 6] = qsG[i / 6][i % 6]; } else parfor(0, 17, [&](int i) { qsT[i / 6][i % 6] = analyse(qmT, i / 6, i % 6); });

    fprintf(out, "CLASSIFICATION n=%d t=%d core G%d = [%s]%s  (grid %d, lifting steps <= %d)\n", n, t, gi, graphStr(G).c_str(), selfT ? " (G ~ G^T)" : " (G not ~ G^T)", GD, TM);
    fprintf(out, "|Pi(G)| = %zu profile elements\n", P.el.size());
    int Mrow = 1;
    // regions: kind 0 = whole class NO, 1 = strip k>=2m+cc (m>=mlo) NO, 2 = strip m>=2k+cc (k>=mlo) NO, 3 = zone k-side, 4 = zone m-side, 5 = unresolved class
    struct Reg { int kind, al, ka; long long cc; int mlo; long long ctop; };
    vector<Reg> regs; vector<string> lines;
    for (int al = 0; al < 6; al++) for (int ka = 0; ka < 6; ka++) {
        Side q = qsG[al % 3][ka], r = qsT[ka % 3][al];
        if (q.ok) Mrow = max(Mrow, 2 * q.M + q.ctop + 1); if (r.ok) Mrow = max(Mrow, 2 * r.M + r.ctop + 1);
        char buf[400];
        if (q.ok && r.ok) continue;
        if (!q.ok && !r.ok) {
            if (stripNO(P, al, ka, 1, -4000000000LL)) { regs.push_back({0, al, ka, 0, 1, 0}); snprintf(buf, 400, "  whole class m=%d, k=%d (mod 6): NOT 3-cordial (proved: LP + exact congruences)", al, ka); lines.push_back(buf); continue; }
            int mlo = -1; if (stripNO(P, al, ka, 100, 100, 0)) for (int ml : {2, 4, 8, 16, 32, 61, 100}) if (stripNO(P, al, ka, ml, ml, 0)) { mlo = ml; break; }
            if (mlo > 0) { Mrow = max(Mrow, mlo); regs.push_back({0, al, ka, 0, mlo, 0}); snprintf(buf, 400, "  class m=%d, k=%d (mod 6) with m,k>=%d: NOT 3-cordial (proved: LP + exact congruences)", al, ka, mlo); lines.push_back(buf); }
            else { regs.push_back({5, al, ka, 0, 1, 0}); snprintf(buf, 400, "  whole class m=%d, k=%d (mod 6): neither lifting cone applies -> DIAGONAL ZONE (see zone analysis)", al, ka); lines.push_back(buf); }
            continue; }
        if (q.ok) { long long cc = 0; int mlo = 1; bool okp = false;
            if (stripNO(P, al, ka, 61, q.ctop + 60)) for (int extra : {6, 12, 18, 24, 36, 60}) { if (okp) break; cc = q.ctop + extra; for (int ml : {1, 2, 4, 8, 16, 32, 61}) if (stripNO(P, al, ka, ml, cc)) { okp = true; mlo = ml; break; } }
            if (!okp) { regs.push_back({3, al, ka, 0, 1, q.ctop}); snprintf(buf, 400, "  ZONE class m=%d, k=%d (mod 6): YES for k<=2m%+d (m>=Mrow); NO for k>=Kr(m); in between see zone data", al, ka, q.ctop); lines.push_back(buf); continue; }
            Mrow = max(Mrow, mlo); regs.push_back({1, al, ka, cc, mlo, q.ctop});
            snprintf(buf, 400, "  m=%d, k=%d (mod 6), m>=%d, k>=2m%+lld : NOT 3-cordial (strip)%s ; YES for k<=2m%+d", al, ka, mlo, cc, cc > q.ctop + 6 ? " [irregular line(s) between]" : "", q.ctop); lines.push_back(buf);
        } else { long long cc = 0; int mlo = 1; bool okp = false;
            if (stripNO(PTr, ka, al, 61, r.ctop + 60)) for (int extra : {6, 12, 18, 24, 36, 60}) { if (okp) break; cc = r.ctop + extra; for (int ml : {1, 2, 4, 8, 16, 32, 61}) if (stripNO(PTr, ka, al, ml, cc)) { okp = true; mlo = ml; break; } }
            if (!okp) { regs.push_back({4, al, ka, 0, 1, r.ctop}); snprintf(buf, 400, "  ZONE class m=%d, k=%d (mod 6): YES for m<=2k%+d (k>=Mrow); NO for m>=Kr(k); in between see zone data", al, ka, r.ctop); lines.push_back(buf); continue; }
            Mrow = max(Mrow, mlo); regs.push_back({2, al, ka, cc, mlo, r.ctop});
            snprintf(buf, 400, "  m=%d, k=%d (mod 6), k>=%d, m>=2k%+lld : NOT 3-cordial (strip)%s ; YES for m<=2k%+d", al, ka, mlo, cc, cc > r.ctop + 6 ? " [irregular line(s) between]" : "", r.ctop); lines.push_back(buf);
        }
    }
    int minMrow = argc > 7 ? atoi(argv[7]) : 0;
    if (minMrow > Mrow) { Mrow = minMrow; fprintf(out, "(rows/columns extended to m,k < %d to reach the zone threshold m0 of gzone)\n", Mrow); }
    for (auto& s : lines) fprintf(out, "%s\n", s.c_str());
    auto provedNO = [&](int m, int k) { for (auto& g : regs) { if (m % 6 != g.al || k % 6 != g.ka) continue;
        if (g.kind == 0 && m >= g.mlo && k >= g.mlo) return true; if (g.kind == 1 && m >= g.mlo && k >= 2LL * m + g.cc) return true; if (g.kind == 2 && k >= g.mlo && m >= 2LL * k + g.cc) return true; } return false; };
    auto special = [&](int m, int k) { for (auto& g : regs) { if (m % 6 != g.al || k % 6 != g.ka) continue;
        if (g.kind == 5) return true; if (g.kind == 3 && k > 2LL * m + g.ctop) return true; if (g.kind == 4 && m > 2LL * k + g.ctop) return true;
        if (g.kind == 1 && k > 2LL * m + g.ctop && k < 2LL * m + g.cc) return true; if (g.kind == 2 && m > 2LL * k + g.ctop && m < 2LL * k + g.cc) return true; } return false; };
    // rows (m < Mrow) and columns (k < Mrow): exact with the periodicity theorem (K* = max(Kr, 2m+4n+3))
    fprintf(out, "rows m < %d and columns k < %d computed exactly (3-periodic from K*; Kr = 6mn+2m+6n^2+7n+3nt+6)\n", Mrow, Mrow);
    auto rowScan = [&](const Profile& Pr, const char* nm, bool col) {
        vector<string> outv(Mrow);
        parfor(1, Mrow - 1, [&](int m) {
            long long Kr = 6LL * m * n + 2LL * m + 6LL * n * n + 7LL * n + 3LL * n * t + 6, Ks = max(Kr, 2LL * m + 4LL * n + 3);
            vector<char> no(Ks + 6, 0); for (long long k = 1; k <= Ks + 5; k++) no[k] = !solveG(m, (int)k, Pr);
            for (long long k = 1; k <= Ks + 5; k++) { int mm = col ? (int)k : m, kk = col ? m : (int)k; if (provedNO(mm, kk) && !no[k]) { fprintf(stderr, "INCONSISTENT %s m=%d k=%lld\n", nm, m, k); exit(2); } }
            int first[3] = {-1, -1, -1};
            for (int r3 = 0; r3 < 3; r3++) { long long k = Ks + 5; while (k % 3 != r3) k--; if (!no[k]) continue; long long k0 = k; while (k0 - 3 >= 1 && no[k0 - 3]) k0 -= 3; first[r3] = (int)k0; }
            vector<long long> iso; for (long long k = 1; k <= Ks + 5; k++) { int mm = col ? (int)k : m, kk = col ? m : (int)k;
                if (no[k] && !(first[k % 3] >= 0 && k >= first[k % 3]) && !provedNO(mm, kk)) iso.push_back(k); }
            bool any = !iso.empty();
            for (int r3 = 0; r3 < 3; r3++) if (first[r3] >= 0) { bool expl = true; for (long long k = first[r3]; k <= Ks + 5; k += 3) { int mm = col ? (int)k : m, kk = col ? m : (int)k; if (!provedNO(mm, kk)) { expl = false; break; } } if (!expl) any = true; }
            if (!any) return;
            string s = string("  ") + nm + "=" + to_string(m) + ": NO for " + (col ? "m" : "k") + " in {"; char buf[80];
            for (auto k : iso) { snprintf(buf, 80, " %lld", k); s += buf; } s += " }";
            for (int r3 = 0; r3 < 3; r3++) if (first[r3] >= 0) { snprintf(buf, 80, "  U {%s>=%d, =%d (mod 3)}", col ? "m" : "k", first[r3], r3); s += buf; }
            snprintf(buf, 80, "   [K*=%lld]", Ks); s += buf; outv[m] = s; });
        for (int m = 1; m < Mrow; m++) if (!outv[m].empty()) fprintf(out, "%s\n", outv[m].c_str()); };
    rowScan(P, "row m", false); rowScan(PTr, "column k", true);
    // bounded box
    int Bu = 0; for (int al = 0; al < 6; al++) for (int ka = 0; ka < 6; ka++) { Side q = qsG[al % 3][ka], r = qsT[ka % 3][al];
        if (q.ok && r.ok) { Bu = max(Bu, (int)ceil(-(2.0 * r.ctop + q.ctop) / 3.0)); Bu = max(Bu, (int)ceil(-(2.0 * q.ctop + r.ctop) / 3.0)); } }
    int BB = max({Mrow + 6, Bu + 6, 60});
    vector<pair<int,int>> pts; for (int m = Mrow; m <= BB; m++) for (int k = Mrow; k <= BB; k++) if (!provedNO(m, k) && !special(m, k)) pts.push_back({m, k});
    vector<char> ok(pts.size()); parfor(0, (int)pts.size() - 1, [&](int i) { ok[i] = solveG(pts[i].first, pts[i].second, P); });
    fprintf(out, "box [%d,%d]^2 outside proved-NO regions and zones/irregular lines checked exactly; sporadic NO:", Mrow, BB);
    int sp = 0; for (size_t i = 0; i < pts.size(); i++) if (!ok[i]) { fprintf(out, " (%d,%d)", pts[i].first, pts[i].second); sp++; } fprintf(out, "%s\n", sp ? "" : " none");
    fprintf(out, "q-side (G) per (m%%3,k%%6): "); for (int b = 0; b < 3; b++) for (int k = 0; k < 6; k++) fprintf(out, "[%d,%d:%s c=%d M=%d]", b, k, qsG[b][k].ok ? "ok" : "--", qsG[b][k].ctop, qsG[b][k].M);
    fprintf(out, "\nq-side (G^T) per (k%%3,m%%6): "); for (int b = 0; b < 3; b++) for (int k = 0; k < 6; k++) fprintf(out, "[%d,%d:%s c=%d M=%d]", b, k, qsT[b][k].ok ? "ok" : "--", qsT[b][k].ctop, qsT[b][k].M);
    fprintf(out, "\nwitnesses verified on the real graph: %lld\nAll other (m,k) are 3-cordial.\n", (long long)verified);
    if (out != stdout) fclose(out);
}
