// ============================================================================
//  constructions.h  —  every explicit construction of the report, in one place
//
//  t = 1 (matching core):
//    constructE (m even)            Alaeiyan-Kaheni Thm 3.1        (report Thm 2)
//    constructO (n odd)             new                              (report Thm 3)
//    constructQ (n = 0 mod 4)       Alaeiyan-Kaheni Thm 4.3        (report Thm 4)
//    buildT1    chooses one of them (+ layer reversal); "" = Rosa case
//  circulant core Circ_n(t):
//    familyT (t|n, n/t odd, t|m)    report Lemma 5 + Thm 6
//    familyR (t=2, n=2 mod 4)       report Thm 7   (every m,k)
//    familyS (t=2, n=0 mod 4, k even) report Thm 8
//    buildCirc  chooses a proven construction for (m,n,t,k), or returns ""
// ============================================================================
#pragma once
#include "ala.h"

// ----------------------------- t = 1 ---------------------------------------
inline Labeling constructE(int m, int n, int k) {   // m even
    Labeling L = emptyLabeling(m, n, 1, k);
    for (int i = 0; i < n; ++i) L.b[i] = 2LL * i;
    for (int i = 0; i < n; ++i) L.c[i] = (ll)(k + 1) * n + i;
    for (int l = 0; l < k; ++l) L.d[l] = (ll)(k + 1 - l) * n - 1;
    for (int h = 0; 2 * h < m; ++h) {
        L.a[2 * h] = (ll)(k + 2 * h + 3) * n;
        L.a[2 * h + 1] = (ll)(k + 2 * h + 3) * n - 1;
    }
    return L;
}
inline Labeling constructO(int m, int n, int k) {   // n = 2s+1 odd
    Labeling L = emptyLabeling(m, n, 1, k);
    const int s = (n - 1) / 2;
    for (int i = 0; i < n; ++i) L.b[i] = i;
    for (int i = 0; i < n; ++i)
        L.c[i] = (i % 2 == 0) ? (ll)k * n + s + 1 + i / 2 : (ll)k * n + n + (i + 1) / 2;
    for (int j = 0; j < k; ++j) L.d[j] = (ll)(j + 1) * n + s;
    for (int j = 0; j < m; ++j) L.a[j] = (ll)(k + j + 2) * n;
    return L;
}
inline Labeling constructQ(int m, int n, int k) {   // n = 4K
    Labeling L = emptyLabeling(m, n, 1, k);
    const int K = n / 4, s = 2 * K - 1;
    auto pi = [&](int u) -> int {
        if (u == K) return n - 1;
        if (u == 2 * K) return 2 * K - 1;
        if (u == 3 * K) return 2 * K;
        if (u == n) return n;
        if (u < 2 * K) return 2 * u;
        return 2 * u - (n + 1);
    };
    auto rho = [&](int u) -> ll {
        if (u == K) return n + K;
        if (u == 3 * K) return -K;
        return u;
    };
    for (int i = 0; i < n; ++i) L.b[i] = i;
    for (int u = 1; u <= n; ++u) L.c[pi(u) - 1] = (ll)k * n + s + rho(u);
    for (int j = 0; j < k; ++j) L.d[j] = (ll)(j + 1) * n + s;
    for (int j = 0; j < m; ++j) L.a[j] = (ll)(k + j + 2) * n;
    return L;
}
inline std::string buildT1(int m, int n, int k, Labeling& L) {
    if (n % 2 == 1) { L = constructO(m, n, k); return "O"; }
    if (n % 4 == 0) { L = constructQ(m, n, k); return "Q"; }
    if (m % 2 == 0) { L = constructE(m, n, k); return "E"; }
    if (k % 2 == 0) { L = reverseLayers(constructE(k, n, m)); return "E'"; }
    return "";
}

// ------------------------- circulant, t >= 2 --------------------------------
inline Labeling familyT(int m, int n, int t, int k) {   // t|n, n/t odd, t|m
    Labeling L = emptyLabeling(m, n, t, k);
    const int r = n / t, h = (r - 1) / 2;
    auto psi = [&](int a) { return a % 2 == 0 ? a / 2 : (a + r) / 2; };
    for (int a = 0; a < r; ++a)
        for (int b = 0; b < t; ++b) L.b[t * a + b] = (ll)t * ((ll)r * b + psi(a));
    const ll X = (ll)k * n + 1 + (ll)t * h + (ll)n * (t - 1);
    for (int j = 0; j < n; ++j) L.c[j] = X + j;
    for (int l = 0; l < k; ++l) L.d[l] = X - 1 - (ll)n * l;
    int idx = 0;
    for (int p = 0; p < m / t; ++p)
        for (int e = 0; e < t; ++e) L.a[idx++] = (ll)(k + t + t * (p + 1)) * n - e;
    return L;
}
inline Labeling familyR(int m, int n, int k) {   // t = 2, n = 2 mod 4
    Labeling L = emptyLabeling(m, n, 2, k);
    const int h = (n - 2) / 4, r = n / 2;
    const ll x = (ll)n + h + 1 + (ll)r * (k - 1);
    const ll y = (ll)(k + 2) * n - h;
    for (int i = 0; i < n; ++i) L.b[i] = i;
    for (int l = 0; l < k; ++l) L.d[l] = (ll)n + h + (ll)r * l;
    for (int j = h + 1; j <= h + r; ++j) L.c[j] = x + (h + r - j);
    for (int j = 0; j <= h; ++j) L.c[j] = y + (h - j);
    for (int j = n - h; j <= n - 1; ++j) L.c[j] = y + (h + n - j);
    for (int j = 0; j < m; ++j) L.a[j] = (ll)(k + 3 + j) * n;
    return L;
}
inline Labeling familyS(int m, int n, int k) {   // t = 2, n = 0 mod 4, k even
    Labeling L = emptyLabeling(m, n, 2, k);
    const int h = n / 4;
    for (int i = 0; i < n; ++i) {
        ll b;
        if (i == n - 1) b = 2 * h - 1;
        else if (i <= h - 2) b = 2 * (h - 2 - i) + 1;
        else if (i <= 3 * h - 2) b = 2 * (3 * h - 2 - i);
        else b = 2 * (5 * h - 2 - i) + 1;
        L.b[i] = b;
    }
    const ll X = (ll)k * n + 1 + 2 * h;
    for (int j = 0; j < n; ++j) L.c[j] = X + 2LL * j;
    int idx = 0;
    for (int l = 0; l < k / 2; ++l)
        for (int e = 0; e < 2; ++e) L.d[idx++] = X - 1 - e - 2LL * n * l;
    for (int j = 0; j < m; ++j) L.a[j] = (ll)(k + 3 + j) * n;
    return L;
}
inline bool rosaNot(int m, int n, int t, int k) {
    return n % 4 == 2 && t % 2 == 1 && m % 2 == 1 && k % 2 == 1;
}
// a proven construction for the circulant core, or "" if none of the theorems applies
inline std::string buildCirc(int m, int n, int t, int k, Labeling& L) {
    if (t == 1) return buildT1(m, n, k, L);
    if (n % t == 0 && (n / t) % 2 == 1 && (m % t == 0 || k % t == 0)) {
        L = m % t == 0 ? familyT(m, n, t, k) : reverseLayers(familyT(k, n, t, m));
        return "T";
    }
    if (t == 2 && n % 4 == 2) { L = familyR(m, n, k); return "R"; }
    if (t == 2 && n % 4 == 0 && (m % 2 == 0 || k % 2 == 0)) {
        L = k % 2 == 0 ? familyS(m, n, k) : reverseLayers(familyS(k, n, m));
        return "S";
    }
    return "";
}
