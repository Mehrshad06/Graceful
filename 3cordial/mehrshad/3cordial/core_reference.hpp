// gcore.h -- 3-cordial (edge label |f(u)-f(v)|) labelings of Ala(m, G, k) for an
// ARBITRARY t-regular bipartite core G between B and C (|B| = |C| = n).
//
// Colour encoding: sigma = +1 (label 0), 0 (label 1), -1 (label 2);  S = f^{-1}(1).
//   A: p = #1, a = #0-#2 ;  B: q, b ;  C: r, c ;  D: s, d.
//   Core: mu = #core edges inside S,  X = sum sigma(u)sigma(v) over core edges with no end in S.
// Core profile  Pi(G) = { (q,b,r,c,mu,X) achievable by some labelling of B u C }.
//
// Characterisation (Theorem G1):  Ala(m,G,k) is 3-cordial  <=>  there are targets
// (v0,v1,v2), (e0,e1,e2) balanced, a profile element and (p,a),(s,d) with
//   p+q+r+s = v1,  a+b+c+d = v0-v2,
//   n(p+s) + (m+t)q + (k+t)r - 2(pq+rs+mu) = e1,
//   ab + cd + X + pq + rs + mu = e0-e2,
//   0<=p<=m, |a|<=m-p, a = m-p (mod 2), and the same for (s,d) with k.
#pragma once
#include <bits/stdc++.h>
using namespace std;

namespace gc {

struct Graph { int n = 0, t = 0; vector<uint32_t> rows; };   // rows[i] = C-neighbours of b_i

// ---------------- enumeration of t-regular bipartite graphs (side-preserving iso) ----------
struct Inv { vector<uint8_t> rp, cp; bool operator==(const Inv& o) const { return rp == o.rp && cp == o.cp; } };
struct InvH { size_t operator()(const Inv& s) const noexcept {
    size_t h = 1469598103934665603ULL;
    for (uint8_t x : s.rp) { h ^= x + 1; h *= 1099511628211ULL; }
    h ^= 0x9e3779b97f4a7c15ULL; h *= 1099511628211ULL;
    for (uint8_t x : s.cp) { h ^= x + 1; h *= 1099511628211ULL; } return h; } };
inline Inv makeInv(const vector<uint32_t>& rows, int n) {
    Inv inv;
    for (int i = 0; i < n; ++i) { vector<int> p; for (int j = 0; j < n; ++j) if (i != j) p.push_back(__builtin_popcount(rows[i] & rows[j])); sort(p.begin(), p.end()); for (int x : p) inv.rp.push_back(x); }
    sort(inv.rp.begin(), inv.rp.end());
    vector<uint32_t> cols(n, 0); for (int r = 0; r < n; ++r) for (int c = 0; c < n; ++c) if ((rows[r] >> c) & 1u) cols[c] |= (1u << r);
    for (int i = 0; i < n; ++i) { vector<int> p; for (int j = 0; j < n; ++j) if (i != j) p.push_back(__builtin_popcount(cols[i] & cols[j])); sort(p.begin(), p.end()); for (int x : p) inv.cp.push_back(x); }
    sort(inv.cp.begin(), inv.cp.end()); return inv; }
inline vector<vector<int>> rowProf(const vector<uint32_t>& rows, int n) {
    vector<vector<int>> prof(n); for (int i = 0; i < n; ++i) { vector<int> p; for (int j = 0; j < n; ++j) if (i != j) p.push_back(__builtin_popcount(rows[i] & rows[j])); sort(p.begin(), p.end()); prof[i] = move(p); } return prof; }
inline bool isoSP(const Graph& A, const Graph& B) {
    if (A.n != B.n || A.t != B.t) return false; int n = A.n;
    if (!(makeInv(A.rows, n) == makeInv(B.rows, n))) return false;
    auto pA = rowProf(A.rows, n), pB = rowProf(B.rows, n);
    vector<vector<int>> cand(n); for (int i = 0; i < n; ++i) { for (int j = 0; j < n; ++j) if (pA[i] == pB[j]) cand[i].push_back(j); if (cand[i].empty()) return false; }
    vector<int> ord(n); iota(ord.begin(), ord.end(), 0); sort(ord.begin(), ord.end(), [&](int x, int y) { return cand[x].size() != cand[y].size() ? cand[x].size() < cand[y].size() : x < y; });
    vector<int> mp(n, -1); vector<char> used(n, false);
    auto colsMatch = [&]() { vector<uint32_t> tc(n, 0); for (int c = 0; c < n; ++c) { uint32_t mk = 0; for (int r = 0; r < n; ++r) if ((A.rows[r] >> c) & 1u) mk |= (1u << mp[r]); tc[c] = mk; }
        vector<uint32_t> gcol(n, 0); for (int r = 0; r < n; ++r) for (int c = 0; c < n; ++c) if ((B.rows[r] >> c) & 1u) gcol[c] |= (1u << r);
        sort(tc.begin(), tc.end()); sort(gcol.begin(), gcol.end()); return tc == gcol; };
    function<bool(int)> dfs = [&](int d) -> bool { if (d == n) return colsMatch(); int r = ord[d];
        for (int q : cand[r]) { if (used[q]) continue; bool ok = true; for (int e = 0; e < d; ++e) { int o = ord[e]; if (__builtin_popcount(A.rows[r] & A.rows[o]) != __builtin_popcount(B.rows[q] & B.rows[mp[o]])) { ok = false; break; } } if (!ok) continue; mp[r] = q; used[q] = true; if (dfs(d + 1)) return true; used[q] = false; mp[r] = -1; } return false; };
    return dfs(0); }
inline vector<Graph> enumerate(int n, int t) {
    if (t > n / 2) { auto base = enumerate(n, n - t); uint32_t full = (n == 32) ? 0xffffffffu : ((1u << n) - 1u); vector<Graph> res;
        for (auto& G : base) { Graph H; H.n = n; H.t = t; H.rows.resize(n); for (int r = 0; r < n; ++r) H.rows[r] = full ^ G.rows[r]; res.push_back(move(H)); } return res; }
    vector<uint32_t> pats; function<void(int, int, uint32_t)> ch = [&](int s, int l, uint32_t m) { if (l == 0) { pats.push_back(m); return; } for (int c = s; c <= n - l; ++c) ch(c + 1, l - 1, m | (1u << c)); }; ch(0, t, 0); sort(pats.begin(), pats.end());
    unordered_map<Inv, vector<Graph>, InvH> buckets; vector<Graph> res; vector<uint32_t> rows(n, 0); array<int, 32> cd{};
    auto feas = [&](int used) { int rem = n - used, def = 0; for (int c = 0; c < n; ++c) { if (cd[c] > t) return false; if (cd[c] + rem < t) return false; def += t - cd[c]; } return def == rem * t; };
    function<void(int, int)> gen = [&](int r, int fp) { if (!feas(r)) return; if (r == n) { for (int c = 0; c < n; ++c) if (cd[c] != t) return; Graph cand{n, t, rows}; auto inv = makeInv(cand.rows, n); auto& reps = buckets[inv]; for (auto& rp : reps) if (isoSP(cand, rp)) return; reps.push_back(cand); res.push_back(move(cand)); return; }
        for (int pi = fp; pi < (int)pats.size(); ++pi) { uint32_t pat = pats[pi]; bool ok = true; for (int c = 0; c < n; ++c) if (((pat >> c) & 1u) && cd[c] >= t) { ok = false; break; } if (!ok) continue; rows[r] = pat; for (int c = 0; c < n; ++c) if ((pat >> c) & 1u) ++cd[c]; gen(r + 1, pi); for (int c = 0; c < n; ++c) if ((pat >> c) & 1u) --cd[c]; } };
    gen(0, 0); return res; }

inline Graph matchingGraph(int n) { Graph G; G.n = n; G.t = 1; G.rows.resize(n); for (int i = 0; i < n; i++) G.rows[i] = 1u << i; return G; }
inline Graph circulant(int n, const vector<int>& S) { Graph G; G.n = n; G.t = S.size(); G.rows.assign(n, 0); for (int i = 0; i < n; i++) for (int s : S) G.rows[i] |= 1u << ((i + s) % n); return G; }

// ---------------- core profile -------------------------------------------------------------
struct PT { int q, b, r, c, mu, X; };
inline bool operator<(const PT& x, const PT& y) { return tie(x.q, x.r, x.mu, x.b, x.c, x.X) < tie(y.q, y.r, y.mu, y.b, y.c, y.X); }
inline bool operator==(const PT& x, const PT& y) { return tie(x.q, x.r, x.mu, x.b, x.c, x.X) == tie(y.q, y.r, y.mu, y.b, y.c, y.X); }

struct Profile {
    int n = 0, t = 0;
    vector<PT> el;                                   // sorted, unique
    // groups by (q,r,mu): [start,end) into el
    struct Grp { int q, r, mu, lo, hi; };
    vector<Grp> grp;
    void buildGroups() {
        sort(el.begin(), el.end()); el.erase(unique(el.begin(), el.end()), el.end()); grp.clear();
        for (int i = 0; i < (int)el.size();) { int j = i; while (j < (int)el.size() && el[j].q == el[i].q && el[j].r == el[i].r && el[j].mu == el[i].mu) j++; grp.push_back({el[i].q, el[i].r, el[i].mu, i, j}); i = j; }
    }
};

// Minkowski DP over B vertices for a fixed C labelling.  Vertex i has (o_i, s_i):
// o_i = #neighbours labelled 1, s_i = sum sigma over its neighbours.
inline Profile computeProfile(const Graph& G) {
    int n = G.n, t = G.t, nt = n * t;
    const int DQ = n + 1, DB = 2 * n + 1, DM = nt + 1, DX = 2 * nt + 1;
    auto enc = [&](int q, int b, int mu, int X) { return ((q * DB + (b + n)) * DM + mu) * DX + (X + nt); };
    vector<int> stamp((size_t)DQ * DB * DM * DX, 0); int st = 0;
    map<vector<pair<int,int>>, vector<array<int,4>>> memo;
    set<tuple<int,int,int,int,int,int>> dummy; (void)dummy;
    unordered_set<uint64_t> seen;
    auto packAll = [&](int q, int b, int r, int c, int mu, int X) -> uint64_t {
        return ((((((uint64_t)q * 64 + (b + 32)) * 64 + r) * 64 + (c + 32)) * 4096 + mu) * 8192) + (X + 4096); };
    Profile P; P.n = n; P.t = t;
    int tot = 1; for (int i = 0; i < n; i++) tot *= 3;
    vector<int> cl(n);
    for (int code = 0; code < tot; code++) {
        int x = code, r = 0, c = 0; uint32_t one = 0, zer = 0, two = 0;
        for (int j = 0; j < n; j++) { cl[j] = x % 3; x /= 3; if (cl[j] == 1) { r++; one |= 1u << j; } else if (cl[j] == 0) { c++; zer |= 1u << j; } else { c--; two |= 1u << j; } }
        vector<pair<int,int>> key(n);
        for (int i = 0; i < n; i++) key[i] = {__builtin_popcount(G.rows[i] & one), __builtin_popcount(G.rows[i] & zer) - __builtin_popcount(G.rows[i] & two)};
        sort(key.begin(), key.end());
        auto it = memo.find(key);
        if (it == memo.end()) {
            vector<array<int,4>> cur{{0, 0, 0, 0}}, nxt;
            for (int i = 0; i < n; i++) {
                ++st; nxt.clear();
                for (auto& s : cur) {
                    array<int,4> cand[3] = {{s[0] + 1, s[1], s[2] + key[i].first, s[3]}, {s[0], s[1] + 1, s[2], s[3] + key[i].second}, {s[0], s[1] - 1, s[2], s[3] - key[i].second}};
                    for (auto& z : cand) { int e = enc(z[0], z[1], z[2], z[3]); if (stamp[e] != st) { stamp[e] = st; nxt.push_back(z); } }
                }
                swap(cur, nxt);
            }
            it = memo.emplace(key, cur).first;
        }
        for (auto& s : it->second) {
            uint64_t pk = packAll(s[0], s[1], r, c, s[2], s[3]);
            if (seen.insert(pk).second) P.el.push_back({s[0], s[1], r, c, s[2], s[3]});
        }
    }
    P.buildGroups();
    return P;
}

// Recover an explicit labelling of B and C realising a profile element (search).
inline bool realise(const Graph& G, const PT& e, vector<int>& Bl, vector<int>& Cl) {
    int n = G.n; int tot = 1; for (int i = 0; i < n; i++) tot *= 3;
    vector<int> cl(n);
    for (int code = 0; code < tot; code++) {
        int x = code, r = 0, c = 0; uint32_t one = 0, zer = 0, two = 0;
        for (int j = 0; j < n; j++) { cl[j] = x % 3; x /= 3; if (cl[j] == 1) { r++; one |= 1u << j; } else if (cl[j] == 0) { c++; zer |= 1u << j; } else { c--; two |= 1u << j; } }
        if (r != e.r || c != e.c) continue;
        vector<int> o(n), s(n);
        for (int i = 0; i < n; i++) { o[i] = __builtin_popcount(G.rows[i] & one); s[i] = __builtin_popcount(G.rows[i] & zer) - __builtin_popcount(G.rows[i] & two); }
        // DP with parents over B vertices
        vector<map<array<int,4>, pair<array<int,4>, int>>> L(n + 1);
        L[0][{0, 0, 0, 0}] = {{0, 0, 0, 0}, -1};
        for (int i = 0; i < n; i++) for (auto& kv : L[i]) {
            auto sv = kv.first;
            array<int,4> cand[3] = {{sv[0], sv[1] + 1, sv[2], sv[3] + s[i]}, {sv[0] + 1, sv[1], sv[2] + o[i], sv[3]}, {sv[0], sv[1] - 1, sv[2], sv[3] - s[i]}};
            for (int lab = 0; lab < 3; lab++) if (!L[i + 1].count(cand[lab])) L[i + 1][cand[lab]] = {sv, lab};
        }
        array<int,4> goal{e.q, e.b, e.mu, e.X};
        if (!L[n].count(goal)) continue;
        Bl.assign(n, 0); array<int,4> cur = goal;
        for (int i = n; i >= 1; i--) { auto pr = L[i][cur]; Bl[i - 1] = pr.second; cur = pr.first; }
        Cl = cl; return true;
    }
    return false;
}

// ---------------- solver (Theorem G1) ------------------------------------------------------
struct Witness { int m, n, k, t; int p, s, a, d; PT e; int v1, dl, e1, De; };

inline vector<pair<long long,int>> balancedTargets(long long T) {
    vector<pair<long long,int>> v; long long R = T / 3;
    for (int i0 = 0; i0 <= 1; i0++) for (int i1 = 0; i1 <= 1; i1++) for (int i2 = 0; i2 <= 1; i2++)
        if (3 * R + i0 + i1 + i2 == T) v.push_back({R + i1, i0 - i2});
    return v;
}
inline bool parOK(long long v, long long range) { return range >= 0 && llabs(v) <= range && (((v - range) % 2) + 2) % 2 == 0; }

// Try (m,k).  If onlyUniversalPred given, restrict to elements where pred(e) is true.
template <class Pred>
inline bool solveG(int m, int k, const Profile& P, Witness* w, Pred pred) {
    int n = P.n, t = P.t;
    long long N = m + 2LL * n + k, E = (long long)n * (m + k + t);
    auto VT = balancedTargets(N), ET = balancedTargets(E);
    for (auto [v1, dl] : VT) for (auto [e1, De] : ET) {
        for (const auto& g : P.grp) {
            int q = g.q, r = g.r, mu = g.mu;
            long long W = v1 - q - r; if (W < 0 || W > m + k) continue;
            long long num = (long long)n * W + (long long)(m + t) * q + (long long)(k + t) * r - 2LL * mu - e1;
            if (num < 0 || (num & 1)) continue;
            long long H = num / 2;
            long long plo, phi;
            if (q != r) { long long tt = H - (long long)r * W; if (tt % (q - r)) continue; long long p = tt / (q - r); plo = phi = p; }
            else { if (H != (long long)r * W) continue; plo = max(0LL, W - k); phi = min((long long)m, W); }
            plo = max(plo, max(0LL, W - k)); phi = min(phi, min((long long)m, W));
            if (plo > phi) continue;
            for (int i = g.lo; i < g.hi; i++) {
                const PT& e = P.el[i];
                if (!pred(e)) continue;
                int b = e.b, c = e.c, X = e.X;
                long long sg = dl - b - c;          // a + d
                // need a(b-c) + c*sg = De - eS - X,  eS = pq + r s + mu
                if (q != r) {
                    long long p = plo, s = W - p, eS = p * q + (long long)r * s + mu;
                    long long rhs = De - eS - X - (long long)c * sg;
                    if (b != c) { if (rhs % (b - c)) continue; long long a = rhs / (b - c), d = sg - a;
                        if (parOK(a, m - p) && parOK(d, k - s)) { if (w) *w = {m, n, k, t, (int)p, (int)s, (int)a, (int)d, e, (int)v1, dl, (int)e1, De}; return true; } }
                    else { if (rhs != 0) continue;
                        long long lo = max(-(m - p), sg - (k - s)), hi = min(m - p, sg + (k - s));
                        for (long long a = lo; a <= hi && a <= lo + 2; a++) if (parOK(a, m - p) && parOK(sg - a, k - s)) { if (w) *w = {m, n, k, t, (int)p, (int)s, (int)a, (int)(sg - a), e, (int)v1, dl, (int)e1, De}; return true; } }
                } else {
                    long long eS = H + mu;
                    long long rhs = De - eS - X - (long long)c * sg;
                    if (b != c) { if (rhs % (b - c)) continue; long long a = rhs / (b - c), d = sg - a;
                        // p in [plo,phi], p = m-a (mod 2), p <= m-|a|, k-(W-p) >= |d|, parity of d auto if (m+k-W) = sg mod 2
                        for (long long p = plo; p <= phi; p++) if (parOK(a, m - p) && parOK(d, k - (W - p))) { if (w) *w = {m, n, k, t, (int)p, (int)(W - p), (int)a, (int)d, e, (int)v1, dl, (int)e1, De}; return true; } }
                    else { if (rhs != 0) continue;
                        for (long long p = plo; p <= phi; p++) { long long s = W - p;
                            long long lo = max(-(m - p), sg - (k - s)), hi = min(m - p, sg + (k - s));
                            for (long long a = lo; a <= hi && a <= lo + 2; a++) if (parOK(a, m - p) && parOK(sg - a, k - s)) { if (w) *w = {m, n, k, t, (int)p, (int)s, (int)a, (int)(sg - a), e, (int)v1, dl, (int)e1, De}; return true; } } }
                }
            }
        }
    }
    return false;
}
inline bool solveG(int m, int k, const Profile& P, Witness* w = nullptr) { return solveG(m, k, P, w, [](const PT&) { return true; }); }

// ---------------- explicit labelling + direct check on the real graph ----------------------
struct Labeling { vector<int> A, B, C, D; };
inline vector<int> layerLab(int size, int ones, int diff) { int z = (size - ones + diff) / 2, tw = (size - ones - diff) / 2; vector<int> v; v.insert(v.end(), z, 0); v.insert(v.end(), ones, 1); v.insert(v.end(), tw, 2); return v; }
inline bool buildLabeling(const Graph& G, const Witness& w, Labeling& L) {
    if (!realise(G, w.e, L.B, L.C)) return false;
    L.A = layerLab(w.m, w.p, w.a); L.D = layerLab(w.k, w.s, w.d); return true;
}
inline bool verifyLabeling(const Graph& G, int m, int k, const Labeling& L, array<long long,3>* vc = nullptr, array<long long,3>* ec = nullptr) {
    int n = G.n;
    if ((int)L.A.size() != m || (int)L.B.size() != n || (int)L.C.size() != n || (int)L.D.size() != k) return false;
    array<long long,3> V{0,0,0}, Ecnt{0,0,0};
    for (auto* vec : {&L.A, &L.B, &L.C, &L.D}) for (int x : *vec) { if (x < 0 || x > 2) return false; V[x]++; }
    for (int x : L.A) for (int y : L.B) Ecnt[abs(x - y)]++;
    for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) if ((G.rows[i] >> j) & 1u) Ecnt[abs(L.B[i] - L.C[j])]++;
    for (int x : L.C) for (int y : L.D) Ecnt[abs(x - y)]++;
    auto bal = [](const array<long long,3>& a) { return max({a[0], a[1], a[2]}) - min({a[0], a[1], a[2]}) <= 1; };
    if (vc) *vc = V; if (ec) *ec = Ecnt;
    return bal(V) && bal(Ecnt);
}

inline string graphStr(const Graph& G) { string s; for (int i = 0; i < G.n; i++) { if (i) s += " "; for (int j = 0; j < G.n; j++) s += ((G.rows[i] >> j) & 1u) ? '1' : '0'; } return s; }

} // namespace gc

namespace gc {
// ---------------- explicit family F_q (Theorem G2) and its mirror; works for EVERY core G ----
// B: q ones, n-q twos; C: all 2; A: x0 zeros, p ones, x2 twos; D: w0 zeros, s ones, w2 twos.
//   x0 = (n v0 - e2)/q,  p = (K1 + q(m+t-n))/(2q),  x2 = m-p-x0,  s = v1-q-p,  w0 = v0-x0,  w2 = k-s-w0,
//   K1 = n v1 - e1.
struct FSol { bool ok = false, mirror = false; int q = 0; long long x0, p, x2, s, w0, w2; };
inline FSol tryF(long long m, long long k, int n, int t, bool mirror) {
    FSol f; if (mirror) swap(m, k);
    long long N = m + 2LL * n + k, E = (long long)n * (m + k + t), R = N / 3, RE = E / 3;
    vector<array<long long,3>> VT, ET;
    for (int i0 = 0; i0 <= 1; i0++) for (int i1 = 0; i1 <= 1; i1++) for (int i2 = 0; i2 <= 1; i2++) {
        if (3 * R + i0 + i1 + i2 == N) VT.push_back({R + i0, R + i1, R + i2});
        if (3 * RE + i0 + i1 + i2 == E) ET.push_back({RE + i0, RE + i1, RE + i2}); }
    for (auto& v : VT) for (auto& e : ET) for (int q = 1; q <= n; q++) {
        long long K1 = n * v[1] - e[1], Z0 = n * v[0] - e[2];
        if (Z0 % q) continue; long long x0 = Z0 / q;
        long long num = K1 + (long long)q * (m + t - n); if (num % (2 * q)) continue; long long p = num / (2 * q);
        long long x2 = m - p - x0, s = v[1] - q - p, w0 = v[0] - x0, w2 = k - s - w0;
        if (x0 < 0 || p < 0 || x2 < 0 || s < 0 || w0 < 0 || w2 < 0) continue;
        f.ok = true; f.mirror = mirror; f.q = q; f.x0 = x0; f.p = p; f.x2 = x2; f.s = s; f.w0 = w0; f.w2 = w2; return f;
    }
    return f;
}
inline Labeling labelF(const FSol& f, int n) {
    Labeling L; auto rep = [](vector<int>& v, long long cnt, int lab) { v.insert(v.end(), cnt, lab); };
    vector<int> A, B, C, D;
    rep(A, f.x0, 0); rep(A, f.p, 1); rep(A, f.x2, 2);
    rep(B, f.q, 1); rep(B, n - f.q, 2); rep(C, n, 2);
    rep(D, f.w0, 0); rep(D, f.s, 1); rep(D, f.w2, 2);
    if (!f.mirror) { L.A = A; L.B = B; L.C = C; L.D = D; }
    else { L.A = D; L.B = C; L.C = B; L.D = A; }   // mirror: A<->D, B<->C  (valid for G^T; B is all 2 so any core works)
    return L;
}
// Large-graph prediction (Theorem G10).  Returns 'Y' (YES by F / mirror F), 'N' (proved NO),
// 'P' (proved NO: parity), '1' (one-sided zone), '2' (both-sided 2-adic zone).
inline long long v2(long long x) { long long c = 0; while (x % 2 == 0) { x /= 2; c++; } return c; }
inline int badParity(int n, int t) {  // pi* : -1 none, 0 (K1 odd), 1 (2-adic)
    long long T3 = (long long)n * (2 * n - t); if (T3 % 3) return -1; long long K1 = T3 / 3;
    if (K1 <= 0) return -1;
    if (K1 % 2) return 0;
    long long pw = 1LL << v2(K1); return pw > n ? 1 : -1;
}
inline bool classZ(long long m, long long k, int n, int t) { long long N = m + 2LL * n + k, E = (long long)n * (m + k + t); return N % 3 == 0 && E % 3 == 0; }
}
namespace gc {
// enumeration cached on disk: graphs/g_n{n}_t{t}.txt (one core per line, rows as 0/1 strings)
inline vector<Graph> enumerateCached(int n, int t) {
    char fn[128]; snprintf(fn, 128, "graphs/g_n%d_t%d.txt", n, t);
    ifstream in(fn); vector<Graph> res;
    if (in) { string line; while (getline(in, line)) { if (line.empty()) continue; istringstream ss(line); Graph G; G.n = n; G.t = t; string r;
            while (ss >> r) { uint32_t mk = 0; for (int j = 0; j < n; j++) if (r[j] == '1') mk |= 1u << j; G.rows.push_back(mk); } res.push_back(G); }
        if (!res.empty()) return res; }
    res = enumerate(n, t);
    FILE* f = fopen(fn, "w"); if (f) { for (auto& G : res) fprintf(f, "%s\n", graphStr(G).c_str()); fclose(f); }
    return res;
}
}
