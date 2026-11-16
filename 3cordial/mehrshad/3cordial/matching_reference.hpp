// Exact, fast decision procedure for 3-equitable labeling of Ala(m, matching, k)  (t = 1).
//
// Encoding of a colour f in {0,1,2}:  sigma = +1 (f=0), 0 (f=1), -1 (f=2).
// Edge label |f(u)-f(v)| = 1  <=> exactly one endpoint has f=1  (cut of S = f^{-1}(1)).
// e0 - e2 = sum_{edges, both !=1} sigma*sigma'  +  #(edges with both endpoints =1).
//
// Per layer:  A: p = #1, a = #0 - #2 ;  B: q, b ;  C: r, c ;  D: s, d.
// Core (perfect matching b_i c_i):  mu = #(1,1) pairs,  L = n-q-r+mu  pairs with both != 1,
//   beta/gamma = sigma-sum of the B/C ends of those L pairs,  X = sum sigma*sigma' over them.
//
//   v1 = p+q+r+s,   v0-v2 = a+b+c+d
//   e1 = n(p+s) + (m+1)q + (k+1)r - 2 e(S),     e(S) = pq + rs + mu
//   e0-e2 = ab + cd + X + e(S)
#pragma once
#include <bits/stdc++.h>
using namespace std;

struct Witness {            // full parameter set of a solution
    int m, n, k;
    int p, q, r, s, a, b, c, d, mu, beta, gamma, X;
};

// Balanced targets: all (x1, x0-x2) with (x0,x1,x2) balanced and sum = T.
static vector<pair<int,int>> balancedTargets(long long T) {
    vector<pair<int,int>> v;
    long long R = T / 3;
    for (int i0 = 0; i0 <= 1; i0++) for (int i1 = 0; i1 <= 1; i1++) for (int i2 = 0; i2 <= 1; i2++)
        if (3 * R + i0 + i1 + i2 == T) v.push_back({(int)(R + i1), i0 - i2});
    return v;
}

struct CoreEntry { int q, r, mu, b, c; vector<int> Xs; };

// All achievable core configurations for a given n (independent of m,k).
static vector<CoreEntry> buildCore(int n) {
    vector<CoreEntry> out;
    for (int q = 0; q <= n; q++) for (int r = 0; r <= n; r++)
    for (int mu = max(0, q + r - n); mu <= min(q, r); mu++) {
        int L = n - q - r + mu, rho = r - mu, kap = q - mu;
        for (int b = -(n - q); b <= n - q; b += 2)
        for (int c = -(n - r); c <= n - r; c += 2) {
            vector<char> have(2 * n + 3, 0);
            for (int be = b - rho; be <= b + rho; be += 2) {
                if (abs(be) > L) continue;
                for (int ga = c - kap; ga <= c + kap; ga += 2) {
                    if (abs(ga) > L) continue;
                    int lo = abs(be + ga) - L, hi = L - abs(be - ga);
                    for (int X = lo; X <= hi; X += 4) have[X + n + 1] = 1;
                }
            }
            CoreEntry e{q, r, mu, b, c, {}};
            for (int X = -n - 1; X <= n + 1; X++) if (have[X + n + 1]) e.Xs.push_back(X);
            if (!e.Xs.empty()) out.push_back(e);
        }
    }
    return out;
}

// Recover beta,gamma for a chosen X (needed only to print a witness).
static bool coreBG(int n, int q, int r, int mu, int b, int c, int X, int& B, int& G) {
    int L = n - q - r + mu, rho = r - mu, kap = q - mu;
    for (int be = b - rho; be <= b + rho; be += 2) { if (abs(be) > L) continue;
        for (int ga = c - kap; ga <= c + kap; ga += 2) { if (abs(ga) > L) continue;
            int lo = abs(be + ga) - L, hi = L - abs(be - ga);
            if (X >= lo && X <= hi && ((X - lo) % 4 == 0)) { B = be; G = ga; return true; } } }
    return false;
}

static inline bool parOK(int v, int range) { return abs(v) <= range && ((v - range) % 2 == 0); }

// Decide (m,n,k); if yes and w != nullptr, fill witness.
static bool solveAla(int m, int n, int k, const vector<CoreEntry>& core, Witness* w) {
    long long N = m + 2LL * n + k, E = (long long)n * (m + k + 1);
    auto VT = balancedTargets(N), ET = balancedTargets(E);
    for (const auto& ce : core) {
        int q = ce.q, r = ce.r, mu = ce.mu, b = ce.b, c = ce.c;
        for (auto [v1, dl] : VT) {
            int W = v1 - q - r;
            if (W < 0 || W > m + k) continue;
            for (auto [e1, De] : ET) {
                long long num = (long long)n * W + (long long)(m + 1) * q + (long long)(k + 1) * r - 2LL * mu - e1;
                if (num < 0 || (num & 1)) continue;
                long long H = num / 2;                       // = pq + rs
                int plo, phi;
                if (q != r) {
                    long long t = H - (long long)r * W;
                    if (t % (q - r)) continue;
                    long long p = t / (q - r);
                    if (p < 0 || p > m) continue;
                    plo = phi = (int)p;
                } else {
                    if (H != (long long)r * W) continue;
                    plo = max(0, W - k); phi = min(m, W);
                }
                for (int p = plo; p <= phi; p++) {
                    int s = W - p;
                    if (s < 0 || s > k) continue;
                    long long eS = (long long)p * q + (long long)r * s + mu;
                    int sg = dl - b - c;                    // a + d = sg
                    for (int X : ce.Xs) {
                        long long G = De - eS - X;          // need ab + cd = G  <=> a(b-c) = G - c*sg
                        long long rhs = G - (long long)c * sg;
                        auto tryA = [&](long long a) -> bool {
                            if (a < -1000000000LL || a > 1000000000LL) return false;
                            long long d = sg - a;
                            if (!parOK((int)a, m - p) || !parOK((int)d, k - s)) return false;
                            if (w) {
                                *w = {m, n, k, p, q, r, s, (int)a, b, c, (int)d, mu, 0, 0, X};
                                coreBG(n, q, r, mu, b, c, X, w->beta, w->gamma);
                            }
                            return true;
                        };
                        if (b != c) {
                            if (rhs % (b - c)) continue;
                            if (tryA(rhs / (b - c))) return true;
                        } else {
                            if (rhs != 0) continue;
                            // a free: |a|<=m-p, |sg-a|<=k-s, parities
                            int lo = max(-(m - p), sg - (k - s)), hi = min(m - p, sg + (k - s));
                            for (int a = lo; a <= hi && a <= lo + 2; a++) if (tryA(a)) return true;
                        }
                    }
                }
            }
        }
    }
    return false;
}

// Build the explicit labeling from a witness. Returns label vectors for A,B,C,D
// where B[i] and C[i] are matched (b_i c_i edge).
struct Labeling { vector<int> A, B, C, D; };
static Labeling buildLabeling(const Witness& w) {
    int n = w.n, L = n - w.q - w.r + w.mu, rho = w.r - w.mu, kap = w.q - w.mu;
    Labeling Lb;
    auto layer = [](int size, int ones, int diff) {
        int z = (size - ones + diff) / 2, t = (size - ones - diff) / 2;
        vector<int> v; v.insert(v.end(), z, 0); v.insert(v.end(), ones, 1); v.insert(v.end(), t, 2); return v;
    };
    Lb.A = layer(w.m, w.p, w.a); Lb.D = layer(w.k, w.s, w.d);
    // core pairs
    int y0 = (n - w.q + w.b) / 2;                      // B zeros
    int z0 = (n - w.r + w.c) / 2;                      // C zeros
    int i = (w.b + rho - w.beta) / 2;                   // B zeros paired with C ones
    int j = (w.c + kap - w.gamma) / 2;                  // C zeros paired with B ones
    int be0 = (L + w.beta) / 2, ga0 = (L + w.gamma) / 2;
    int th = (w.X + L + w.beta + w.gamma) / 4;          // (0,0) pairs among the L pairs
    (void)y0; (void)z0;
    auto add = [&](int bc, int cc, int cnt) { for (int t = 0; t < cnt; t++) { Lb.B.push_back(bc); Lb.C.push_back(cc); } };
    add(1, 1, w.mu); add(0, 1, i); add(2, 1, rho - i); add(1, 0, j); add(1, 2, kap - j);
    add(0, 0, th); add(0, 2, be0 - th); add(2, 0, ga0 - th); add(2, 2, L - be0 - ga0 + th);
    return Lb;
}

// Direct check on the real graph.
static bool verifyLabeling(int m, int n, int k, const Labeling& Lb, array<int,3>* vc = nullptr, array<int,3>* ec = nullptr) {
    if ((int)Lb.A.size() != m || (int)Lb.B.size() != n || (int)Lb.C.size() != n || (int)Lb.D.size() != k) return false;
    array<int,3> V{0,0,0}; array<long long,3> Ecnt{0,0,0};
    for (int x : Lb.A) { if (x < 0 || x > 2) return false; V[x]++; }
    for (int x : Lb.B) { if (x < 0 || x > 2) return false; V[x]++; }
    for (int x : Lb.C) { if (x < 0 || x > 2) return false; V[x]++; }
    for (int x : Lb.D) { if (x < 0 || x > 2) return false; V[x]++; }
    for (int x : Lb.A) for (int y : Lb.B) Ecnt[abs(x - y)]++;
    for (int i = 0; i < n; i++) Ecnt[abs(Lb.B[i] - Lb.C[i])]++;
    for (int x : Lb.C) for (int y : Lb.D) Ecnt[abs(x - y)]++;
    auto bal = [](long long a, long long b, long long c) { return max({a,b,c}) - min({a,b,c}) <= 1; };
    if (vc) *vc = V; if (ec) *ec = {(int)Ecnt[0], (int)Ecnt[1], (int)Ecnt[2]};
    return bal(V[0], V[1], V[2]) && bal(Ecnt[0], Ecnt[1], Ecnt[2]);
}
