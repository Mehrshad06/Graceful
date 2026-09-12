// core.hpp
// ---------------------------------------------------------------------------
// t-regular bipartite core: enumeration (up to side-preserving isomorphism)
// and the "Core Lemma" search -- a balanced 3-coloring of B and C whose induced
// core edge colors are balanced within 1. Shared by core_lemma.cpp and
// construct_general.cpp.
// ---------------------------------------------------------------------------
#pragma once
#include <algorithm>
#include <array>
#include <cstdint>
#include <functional>
#include <numeric>
#include <unordered_map>
#include <vector>

namespace core {
using std::array;
using std::vector;
using std::function;
using std::pair;
using std::unordered_map;

struct Graph {
    int n = 0, t = 0;
    vector<uint32_t> rows; // rows[i] = C-neighbours of b_i as a bitmask
};

struct Inv { vector<uint8_t> rp, cp;
    bool operator==(const Inv& o) const { return rp == o.rp && cp == o.cp; } };
struct InvH { size_t operator()(const Inv& s) const noexcept {
    size_t h = 1469598103934665603ULL;
    for (uint8_t x : s.rp) { h ^= x + 1; h *= 1099511628211ULL; }
    h ^= 0x9e3779b97f4a7c15ULL; h *= 1099511628211ULL;
    for (uint8_t x : s.cp) { h ^= x + 1; h *= 1099511628211ULL; } return h; } };

inline Inv makeInv(const vector<uint32_t>& rows, int n) {
    Inv inv;
    for (int i = 0; i < n; ++i) { vector<int> p; for (int j = 0; j < n; ++j) if (i != j) p.push_back(__builtin_popcount(rows[i] & rows[j])); std::sort(p.begin(), p.end()); for (int x : p) inv.rp.push_back(x); }
    std::sort(inv.rp.begin(), inv.rp.end());
    vector<uint32_t> cols(n, 0); for (int r = 0; r < n; ++r) for (int c = 0; c < n; ++c) if ((rows[r] >> c) & 1u) cols[c] |= (1u << r);
    for (int i = 0; i < n; ++i) { vector<int> p; for (int j = 0; j < n; ++j) if (i != j) p.push_back(__builtin_popcount(cols[i] & cols[j])); std::sort(p.begin(), p.end()); for (int x : p) inv.cp.push_back(x); }
    std::sort(inv.cp.begin(), inv.cp.end()); return inv; }
inline vector<vector<int>> rowProf(const vector<uint32_t>& rows, int n) {
    vector<vector<int>> prof(n); for (int i = 0; i < n; ++i) { vector<int> p; for (int j = 0; j < n; ++j) if (i != j) p.push_back(__builtin_popcount(rows[i] & rows[j])); std::sort(p.begin(), p.end()); prof[i] = std::move(p); } return prof; }
inline bool isoSP(const Graph& A, const Graph& B) {
    if (A.n != B.n || A.t != B.t) return false; int n = A.n;
    if (!(makeInv(A.rows, n) == makeInv(B.rows, n))) return false;
    auto pA = rowProf(A.rows, n), pB = rowProf(B.rows, n);
    vector<vector<int>> cand(n); for (int i = 0; i < n; ++i) { for (int j = 0; j < n; ++j) if (pA[i] == pB[j]) cand[i].push_back(j); if (cand[i].empty()) return false; }
    vector<int> ord(n); std::iota(ord.begin(), ord.end(), 0); std::sort(ord.begin(), ord.end(), [&](int x, int y) { return cand[x].size() != cand[y].size() ? cand[x].size() < cand[y].size() : x < y; });
    vector<int> mp(n, -1); vector<char> used(n, false);
    auto colsMatch = [&]() { vector<uint32_t> tc(n, 0); for (int c = 0; c < n; ++c) { uint32_t mk = 0; for (int r = 0; r < n; ++r) if ((A.rows[r] >> c) & 1u) mk |= (1u << mp[r]); tc[c] = mk; }
        vector<uint32_t> gc(n, 0); for (int r = 0; r < n; ++r) for (int c = 0; c < n; ++c) if ((B.rows[r] >> c) & 1u) gc[c] |= (1u << r);
        std::sort(tc.begin(), tc.end()); std::sort(gc.begin(), gc.end()); return tc == gc; };
    function<bool(int)> dfs = [&](int d) -> bool { if (d == n) return colsMatch(); int r = ord[d];
        for (int q : cand[r]) { if (used[q]) continue; bool ok = true; for (int e = 0; e < d; ++e) { int o = ord[e]; if (__builtin_popcount(A.rows[r] & A.rows[o]) != __builtin_popcount(B.rows[q] & B.rows[mp[o]])) { ok = false; break; } } if (!ok) continue; mp[r] = q; used[q] = true; if (dfs(d + 1)) return true; used[q] = false; mp[r] = -1; } return false; };
    return dfs(0); }

inline vector<Graph> enumerate(int n, int t) {
    if (t > n / 2) { auto base = enumerate(n, n - t); uint32_t full = (1u << n) - 1u; vector<Graph> res;
        for (auto& G : base) { Graph H; H.n = n; H.t = t; H.rows.resize(n); for (int r = 0; r < n; ++r) H.rows[r] = full ^ G.rows[r]; res.push_back(std::move(H)); } return res; }
    vector<uint32_t> pats; function<void(int, int, uint32_t)> ch = [&](int s, int l, uint32_t m) { if (l == 0) { pats.push_back(m); return; } for (int c = s; c <= n - l; ++c) ch(c + 1, l - 1, m | (1u << c)); }; ch(0, t, 0); std::sort(pats.begin(), pats.end());
    unordered_map<Inv, vector<Graph>, InvH> buckets; vector<Graph> res; vector<uint32_t> rows(n, 0); array<int, 16> cd{};
    auto feas = [&](int used) { int rem = n - used, def = 0; for (int c = 0; c < n; ++c) { if (cd[c] > t) return false; if (cd[c] + rem < t) return false; def += t - cd[c]; } return def == rem * t; };
    function<void(int, int)> gen = [&](int r, int fp) { if (!feas(r)) return; if (r == n) { for (int c = 0; c < n; ++c) if (cd[c] != t) return; Graph cand{n, t, rows}; auto inv = makeInv(cand.rows, n); auto& reps = buckets[inv]; for (auto& rp : reps) if (isoSP(cand, rp)) return; reps.push_back(cand); res.push_back(std::move(cand)); return; }
        for (int pi = fp; pi < (int)pats.size(); ++pi) { uint32_t pat = pats[pi]; bool ok = true; for (int c = 0; c < n; ++c) if (((pat >> c) & 1u) && cd[c] >= t) { ok = false; break; } if (!ok) continue; rows[r] = pat; for (int c = 0; c < n; ++c) if ((pat >> c) & 1u) ++cd[c]; gen(r + 1, pi); for (int c = 0; c < n; ++c) if ((pat >> c) & 1u) --cd[c]; } };
    gen(0, 0); return res; }

inline bool bal3(int a, int b, int c) { int lo = std::min({a, b, c}), hi = std::max({a, b, c}); return hi - lo <= 1; }

inline vector<array<int,3>> balColorings(int n) {
    vector<array<int,3>> out; int base = n / 3, r = n % 3;
    auto push = [&](int a, int b, int c) { out.push_back({a, b, c}); };
    if (r == 0) push(base, base, base);
    else if (r == 1) { push(base+1,base,base); push(base,base+1,base); push(base,base,base+1); }
    else { push(base+1,base+1,base); push(base+1,base,base+1); push(base,base+1,base+1); }
    return out; }

// Given G and a concrete B coloring, DP over C to reach balanced C + balanced core.
inline bool solveGivenB(const Graph& G, const vector<int>& bcol, vector<int>* cout) {
    int n = G.n, t = G.t, nt = n * t;
    vector<array<int,3>> nb(n, {0,0,0});
    for (int i = 0; i < n; ++i) { uint32_t m = G.rows[i]; while (m) { int j = __builtin_ctz(m); m &= m - 1; nb[j][bcol[i]]++; } }
    auto enc = [&](int c0, int c1, int e0, int e1) { return (((long long)c0 * (n+1) + c1) * (nt+1) + e0) * (nt+1) + e1; };
    vector<unordered_map<long long, pair<long long,int>>> layer(n + 1);
    layer[0][enc(0,0,0,0)] = {-1, -1};
    for (int j = 0; j < n; ++j) {
        for (auto& kv : layer[j]) {
            long long key = kv.first, v = key;
            int e1 = v % (nt+1); v /= (nt+1); int e0 = v % (nt+1); v /= (nt+1); int c1 = v % (n+1); v /= (n+1); int c0 = v;
            for (int y = 0; y < 3; ++y) {
                int d0 = 0, d1 = 0; for (int x = 0; x < 3; ++x) { int cnt = nb[j][x]; int s = (x + y) % 3; if (s == 0) d0 += cnt; else if (s == 1) d1 += cnt; }
                int nc0 = c0 + (y==0), nc1 = c1 + (y==1), ne0 = e0 + d0, ne1 = e1 + d1;
                if (nc0 > n || nc1 > n || ne0 > nt || ne1 > nt) continue;
                long long nk = enc(nc0, nc1, ne0, ne1);
                if (layer[j+1].find(nk) == layer[j+1].end()) layer[j+1][nk] = {key, y};
            }
        }
    }
    for (auto& kv : layer[n]) {
        long long key = kv.first, v = key;
        int e1 = v % (nt+1); v /= (nt+1); int e0 = v % (nt+1); v /= (nt+1); int c1 = v % (n+1); v /= (n+1); int c0 = v;
        int c2 = n - c0 - c1, e2 = nt - e0 - e1;
        if (c2 < 0 || e2 < 0) continue;
        if (!bal3(c0, c1, c2)) continue;
        if (!bal3(e0, e1, e2)) continue;
        if (cout) { cout->assign(n, 0); long long cur = key; for (int j = n - 1; j >= 0; --j) { auto pr = layer[j+1][cur]; (*cout)[j] = pr.second; cur = pr.first; } }
        return true;
    }
    return false;
}

// Search balanced B colorings (many permutations) for a Core-Lemma solution.
inline bool coreLemma(const Graph& G, vector<int>* bout, vector<int>* cout, int permCap = 20000) {
    int n = G.n;
    for (auto& bc : balColorings(n)) {
        vector<int> perm; perm.reserve(n);
        for (int col = 0; col < 3; ++col) for (int r = 0; r < bc[col]; ++r) perm.push_back(col);
        std::sort(perm.begin(), perm.end());
        int guard = 0;
        do {
            if (solveGivenB(G, perm, cout)) { if (bout) *bout = perm; return true; }
            if (++guard >= permCap) break;
        } while (std::next_permutation(perm.begin(), perm.end()));
    }
    return false;
}

} // namespace core
