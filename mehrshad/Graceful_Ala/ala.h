// ============================================================================
//  ala.h  —  Ala(m, G, k) with a circulant core, and an independent verifier
//
//  Vertices:  A = {a_0..a_{m-1}},  B = {b_0..b_{n-1}},  C = {c_0..c_{n-1}},
//             D = {d_0..d_{k-1}}.
//  Edges:     a_h b_i  (all h,i)            -- K_{m,n}
//             b_i c_{(i+s) mod n}, s in S    -- the core (circulant)
//             c_j d_l  (all j,l)            -- K_{n,k}
//  Default S = {0,1,...,t-1}:  t=1 perfect matching b_i c_i,
//                              t=2 the cycle C_{2n},  t=n-1 the crown.
//  q = |E| = n(m + t + k).
//
//  A labeling is graceful iff all labels are distinct in [0,q] and the q
//  edge differences are distinct (then they are exactly {1..q}).
// ============================================================================
#pragma once
#include <algorithm>
#include <cstdio>
#include <string>
#include <vector>

typedef long long ll;

struct Labeling {
    int m = 0, n = 0, t = 0, k = 0;
    std::vector<int> S;              // circulant shifts
    std::vector<ll> a, b, c, d;      // labels of the four layers
    ll q() const { return (ll)n * (m + (ll)S.size() + k); }
};

inline std::vector<int> consecutiveShifts(int t) {
    std::vector<int> S(t);
    for (int s = 0; s < t; ++s) S[s] = s;
    return S;
}

inline Labeling emptyLabeling(int m, int n, int t, int k) {
    Labeling L;
    L.m = m; L.n = n; L.t = t; L.k = k;
    L.S = consecutiveShifts(t);
    L.a.assign(m, -1); L.b.assign(n, -1); L.c.assign(n, -1); L.d.assign(k, -1);
    return L;
}

// Independent verifier: rebuilds every edge from scratch.
// Returns "" if graceful, otherwise a short reason.
inline std::string verifyGraceful(const Labeling& L) {
    const int m = L.m, n = L.n, k = L.k;
    const ll q = L.q();
    if ((int)L.a.size() != m || (int)L.b.size() != n || (int)L.c.size() != n ||
        (int)L.d.size() != k)
        return "wrong layer sizes";
    std::vector<char> usedLab(q + 1, 0), usedDif(q + 1, 0);
    auto takeLabel = [&](ll x) -> bool {
        if (x < 0 || x > q || usedLab[x]) return false;
        usedLab[x] = 1;
        return true;
    };
    for (ll x : L.a) if (!takeLabel(x)) return "label out of range or repeated (A)";
    for (ll x : L.b) if (!takeLabel(x)) return "label out of range or repeated (B)";
    for (ll x : L.c) if (!takeLabel(x)) return "label out of range or repeated (C)";
    for (ll x : L.d) if (!takeLabel(x)) return "label out of range or repeated (D)";
    ll edges = 0;
    auto takeDiff = [&](ll x, ll y) -> bool {
        ll e = x > y ? x - y : y - x;
        ++edges;
        if (e < 1 || e > q || usedDif[e]) return false;
        usedDif[e] = 1;
        return true;
    };
    for (int h = 0; h < m; ++h)
        for (int i = 0; i < n; ++i)
            if (!takeDiff(L.a[h], L.b[i])) return "repeated difference (A-B)";
    for (int i = 0; i < n; ++i)
        for (int s : L.S)
            if (!takeDiff(L.b[i], L.c[((i + s) % n + n) % n])) return "repeated difference (core)";
    for (int j = 0; j < n; ++j)
        for (int l = 0; l < k; ++l)
            if (!takeDiff(L.c[j], L.d[l])) return "repeated difference (C-D)";
    if (edges != q) return "edge count mismatch";
    for (ll e = 1; e <= q; ++e)
        if (!usedDif[e]) return "difference missing";
    return "";
}

inline void printVec(FILE* f, const char* name, const std::vector<ll>& v) {
    std::fprintf(f, "%s:", name);
    for (ll x : v) std::fprintf(f, " %lld", x);
    std::fprintf(f, "\n");
}

inline void printLabeling(FILE* f, const Labeling& L, const char* tag = "") {
    std::fprintf(f, "Ala(m=%d, n=%d, t=%d, k=%d)  q=%lld  %s\n", L.m, L.n, (int)L.S.size(),
                 L.k, L.q(), tag);
    printVec(f, "  A", L.a);
    printVec(f, "  B", L.b);
    printVec(f, "  C", L.c);
    printVec(f, "  D", L.d);
}

// Layer reversal: Ala(m, G, k) ~= Ala(k, G^T, m).  For the circulant core
// b_i ~ c_{i+s}, reversing (a<->d, b_i<->c_{-i}) maps shift set S to S again
// (c_{-i} ~ b_{-i-s}  <=>  new b'_{i} ~ new c'_{i+s}).  Given a graceful
// labeling of Ala(k, G, m), return one of Ala(m, G, k).
inline Labeling reverseLayers(const Labeling& R) {
    Labeling L;
    L.m = R.k; L.n = R.n; L.t = R.t; L.k = R.m; L.S = R.S;
    const int n = R.n;
    L.a = R.d; L.d = R.a;
    L.b.assign(n, 0); L.c.assign(n, 0);
    // new b_i := old c_{-i},  new c_j := old b_{-j}
    for (int i = 0; i < n; ++i) L.b[i] = R.c[(n - i) % n];
    for (int j = 0; j < n; ++j) L.c[j] = R.b[(n - j) % n];
    return L;
}
