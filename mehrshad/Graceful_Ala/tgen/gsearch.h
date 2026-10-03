// ============================================================================
//  gsearch.h  —  exact "wavefront" search for graceful labelings of
//                Ala(m, Circ_n(S), k)   (S = {0..t-1} by default)
//
//  Wavefront: always realise the LARGEST still-missing difference d next.
//  It must come from an edge whose endpoints carry labels x and x+d, so we
//  branch over x and over the (few) edges that can host (x, x+d).
//  Symmetry breaking (all valid, see report):
//    * twins: the A-vertices are pairwise twins, so are the D-vertices;
//      only the first free twin is ever used for a new label;
//    * rotation of the core: the first B/C vertex to be labelled has index 0;
//    * complement f -> q-f: the first edge {0,q} is tried in one orientation.
//  Optional: some labels can be pre-fixed (ansatz search).
// ============================================================================
#pragma once
#include "../ala.h"
#include <chrono>
#include <cstdint>
#include <cstring>

struct GSearch {
    // graph
    int m, n, t, k, V;
    ll q;
    std::vector<int> S;
    std::vector<std::vector<int>> adj;
    std::vector<int> cls;            // 0=A 1=B 2=C 3=D
    std::vector<int> idx;            // index inside its class
    // state
    std::vector<ll> lab;             // -1 = free
    std::vector<int> who;            // label -> vertex or -1
    std::vector<char> usedD;         // difference used
    ll lo[4] = {0, 0, 0, 0}, hi[4] = {-1, -1, -1, -1};   // allowed label range per class (hi<0: q)
    std::vector<int> degLeft;        // unlabelled neighbours count (for pruning)
    int labelled = 0, bcLabelled = 0;
    // control
    bool useSym = true;
    bool countAll = false;
    long long maxSolutions = 1;
    long long solutions = 0;
    long long nodes = 0;
    double timeLimit = 1e18;
    bool timedOut = false;
    std::chrono::steady_clock::time_point t0;
    std::vector<Labeling> found;
    // assignment trail
    std::vector<int> trailV;
    std::vector<ll> trailD;

    int vA(int h) const { return h; }
    int vB(int i) const { return m + i; }
    int vC(int j) const { return m + n + j; }
    int vD(int l) const { return m + 2 * n + l; }

    GSearch(int m_, int n_, int k_, const std::vector<int>& S_)
        : m(m_), n(n_), t((int)S_.size()), k(k_), S(S_) {
        V = m + 2 * n + k;
        q = (ll)n * (m + t + k);
        adj.assign(V, {});
        cls.assign(V, 0);
        idx.assign(V, 0);
        for (int h = 0; h < m; ++h) cls[vA(h)] = 0, idx[vA(h)] = h;
        for (int i = 0; i < n; ++i) cls[vB(i)] = 1, idx[vB(i)] = i;
        for (int j = 0; j < n; ++j) cls[vC(j)] = 2, idx[vC(j)] = j;
        for (int l = 0; l < k; ++l) cls[vD(l)] = 3, idx[vD(l)] = l;
        auto addE = [&](int u, int v) { adj[u].push_back(v); adj[v].push_back(u); };
        for (int h = 0; h < m; ++h)
            for (int i = 0; i < n; ++i) addE(vA(h), vB(i));
        for (int i = 0; i < n; ++i)
            for (int s : S) addE(vB(i), vC(((i + s) % n + n) % n));
        for (int j = 0; j < n; ++j)
            for (int l = 0; l < k; ++l) addE(vC(j), vD(l));
        lab.assign(V, -1);
        who.assign(q + 1, -1);
        usedD.assign(q + 1, 0);
    }

    // try to label v with x; on success push to trail and return true
    bool assign(int v, ll x) {
        if (x < 0 || x > q || who[x] != -1 || lab[v] != -1) return false;
        if (x < lo[cls[v]] || (hi[cls[v]] >= 0 && x > hi[cls[v]])) return false;
        size_t mark = trailD.size();
        for (int w : adj[v]) {
            if (lab[w] < 0) continue;
            ll d = x > lab[w] ? x - lab[w] : lab[w] - x;
            if (d == 0 || usedD[d]) {
                while (trailD.size() > mark) { usedD[trailD.back()] = 0; trailD.pop_back(); }
                return false;
            }
            usedD[d] = 1;
            trailD.push_back(d);
        }
        trailD.push_back(-1 - (ll)mark);   // frame marker (encodes previous size)
        lab[v] = x;
        who[x] = v;
        trailV.push_back(v);
        ++labelled;
        if (cls[v] == 1 || cls[v] == 2) ++bcLabelled;
        return true;
    }
    void undo() {
        int v = trailV.back();
        trailV.pop_back();
        ll marker = trailD.back();
        trailD.pop_back();
        size_t mark = (size_t)(-1 - marker);
        while (trailD.size() > mark) { usedD[trailD.back()] = 0; trailD.pop_back(); }
        who[lab[v]] = -1;
        lab[v] = -1;
        --labelled;
        if (cls[v] == 1 || cls[v] == 2) --bcLabelled;
    }

    // symmetry filter for choosing a free vertex v to receive a new label
    bool allowedNew(int v) const {
        if (!useSym) return true;
        int c = cls[v];
        if (c == 0 || c == 3) {           // twins: only the first free one
            int base = c == 0 ? vA(0) : vD(0);
            for (int u = base; u < v; ++u)
                if (lab[u] < 0) return false;
            return true;
        }
        if (bcLabelled == 0) return idx[v] == 0;   // rotation
        return true;
    }

    Labeling current() const {
        Labeling L = emptyLabeling(m, n, t, k);
        L.S = S;
        for (int h = 0; h < m; ++h) L.a[h] = lab[vA(h)];
        for (int i = 0; i < n; ++i) L.b[i] = lab[vB(i)];
        for (int j = 0; j < n; ++j) L.c[j] = lab[vC(j)];
        for (int l = 0; l < k; ++l) L.d[l] = lab[vD(l)];
        return L;
    }

    bool stop() const { return timedOut || (!countAll && solutions >= maxSolutions); }

    void rec(ll dTop) {
        if (stop()) return;
        if ((++nodes & 0xFFFF) == 0) {
            double el = std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
            if (el > timeLimit) { timedOut = true; return; }
        }
        ll d = dTop;
        while (d >= 1 && usedD[d]) --d;
        if (d == 0) {
            if (labelled == V) {
                ++solutions;
                if ((long long)found.size() < maxSolutions) found.push_back(current());
            }
            return;
        }
        if (labelled == V) return;   // all labelled but a difference missing: impossible anyway
        bool first = (labelled == 0);
        for (ll x = 0; x + d <= q && !stop(); ++x) {
            ll y = x + d;
            int ux = who[x], uy = who[y];
            if (ux >= 0 && uy >= 0) continue;
            if (ux >= 0 || uy >= 0) {
                int u = ux >= 0 ? ux : uy;
                ll z = ux >= 0 ? y : x;
                for (int v : adj[u]) {
                    if (lab[v] >= 0 || !allowedNew(v)) continue;
                    if (assign(v, z)) { rec(d - 1); undo(); if (stop()) return; }
                }
            } else {
                for (int u = 0; u < V; ++u) {
                    if (lab[u] >= 0 || !allowedNew(u)) continue;
                    for (int v : adj[u]) {
                        if (lab[v] >= 0) continue;
                        if (first && useSym && v < u) continue;   // complement: one orientation
                        if (!assign(u, x)) continue;
                        if (allowedNew(v) && assign(v, y)) { rec(d - 1); undo(); }
                        undo();
                        if (stop()) return;
                    }
                }
            }
        }
    }

    // pre-fixed labels (ansatz); returns false if inconsistent
    bool fixLabel(int v, ll x) { return assign(v, x); }

    void run() {
        t0 = std::chrono::steady_clock::now();
        rec(q);
    }
};
