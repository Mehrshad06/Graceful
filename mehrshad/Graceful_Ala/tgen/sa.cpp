// ============================================================================
//  sa.cpp  —  simulated annealing for graceful labelings of Ala(m,Circ_n(t),k)
//
//  cost = sum over differences d of (cnt[d]-1)^+   (0  <=>  graceful)
//  moves: move a vertex to a free label / swap the labels of two vertices
//  mode --ext : A-extension ansatz (m = 1, a = q, B labels = {0..n-1});
//               then a hit proves Ala(m', G, k) graceful for EVERY m'.
//  Every hit is re-verified by verifyGraceful (independent).
//
//  usage: sa m n t k [--ext] [--time SEC] [--seed S]
// ============================================================================
#include "../ala.h"
#include <chrono>
#include <cmath>
#include <cstdlib>
#include <random>
#include <string>

int main(int argc, char** argv) {
    int m = std::atoi(argv[1]), n = std::atoi(argv[2]), t = std::atoi(argv[3]), k = std::atoi(argv[4]);
    bool ext = false;
    double tl = 30;
    unsigned seed = 12345;
    for (int a = 5; a < argc; ++a) {
        std::string s = argv[a];
        if (s == "--ext") ext = true;
        else if (s == "--time" && a + 1 < argc) tl = std::atof(argv[++a]);
        else if (s == "--seed" && a + 1 < argc) seed = (unsigned)std::atoi(argv[++a]);
    }
    if (ext) m = 1;
    const int V = m + 2 * n + k;
    const ll q = (ll)n * (m + t + k);
    std::vector<std::vector<int>> adj(V);
    auto vA = [&](int h) { return h; };
    auto vB = [&](int i) { return m + i; };
    auto vC = [&](int j) { return m + n + j; };
    auto vD = [&](int l) { return m + 2 * n + l; };
    auto addE = [&](int u, int v) { adj[u].push_back(v); adj[v].push_back(u); };
    for (int h = 0; h < m; ++h) for (int i = 0; i < n; ++i) addE(vA(h), vB(i));
    for (int i = 0; i < n; ++i) for (int s = 0; s < t; ++s) addE(vB(i), vC((i + s) % n));
    for (int j = 0; j < n; ++j) for (int l = 0; l < k; ++l) addE(vC(j), vD(l));
    // movable classes
    std::vector<char> fixedV(V, 0), isB(V, 0);
    for (int i = 0; i < n; ++i) isB[vB(i)] = 1;
    std::mt19937_64 rng(seed);
    std::vector<ll> lab(V, -1);
    std::vector<int> who(q + 1, -1);
    // initial labeling
    std::vector<ll> pool;
    if (ext) {
        lab[vA(0)] = q; who[q] = vA(0); fixedV[vA(0)] = 1;
        std::vector<int> perm(n);
        for (int i = 0; i < n; ++i) perm[i] = i;
        std::shuffle(perm.begin(), perm.end(), rng);
        for (int i = 0; i < n; ++i) { lab[vB(i)] = perm[i]; who[perm[i]] = vB(i); }
        for (ll x = n; x < q; ++x) pool.push_back(x);
    } else {
        for (ll x = 0; x <= q; ++x) pool.push_back(x);
    }
    std::shuffle(pool.begin(), pool.end(), rng);
    size_t pi = 0;
    for (int v = 0; v < V; ++v)
        if (lab[v] < 0) { lab[v] = pool[pi]; who[pool[pi]] = v; ++pi; }
    std::vector<int> cnt(q + 1, 0);
    long long cost = 0;
    auto addD = [&](ll d, int sgn) {
        if (sgn > 0) { if (cnt[d] >= 1) ++cost; ++cnt[d]; }
        else { --cnt[d]; if (cnt[d] >= 1) --cost; }
    };
    for (int u = 0; u < V; ++u) for (int v : adj[u]) if (u < v) addD(std::llabs(lab[u] - lab[v]), +1);
    cost += cnt[0] > 0 ? cnt[0] : 0;   // (label collisions impossible; d=0 never happens)
    // labels allowed for free (non-B) vertices in ext mode: [n, q-1]
    const ll lo = ext ? n : 0, hi = ext ? q - 1 : q;
    std::vector<int> movable;
    for (int v = 0; v < V; ++v) if (!fixedV[v]) movable.push_back(v);
    auto t0 = std::chrono::steady_clock::now();
    double T = 1.0;
    long long it = 0, best = cost;
    std::uniform_real_distribution<double> U(0, 1);
    auto changeLabel = [&](int v, ll x) {   // assumes x free
        for (int w : adj[v]) addD(std::llabs(lab[v] - lab[w]), -1);
        who[lab[v]] = -1; lab[v] = x; who[x] = v;
        for (int w : adj[v]) addD(std::llabs(lab[v] - lab[w]), +1);
    };
    auto swapLabels = [&](int u, int v) {
        ll a = lab[u], b = lab[v];
        for (int w : adj[u]) addD(std::llabs(lab[u] - lab[w]), -1);
        for (int w : adj[v]) if (w != u) addD(std::llabs(lab[v] - lab[w]), -1);
        lab[u] = b; lab[v] = a; who[a] = v; who[b] = u;
        for (int w : adj[u]) addD(std::llabs(lab[u] - lab[w]), +1);
        for (int w : adj[v]) if (w != u) addD(std::llabs(lab[v] - lab[w]), +1);
    };
    while (cost > 0) {
        if ((++it & 1023) == 0) {
            double el = std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
            if (el > tl) break;
            T *= 0.9995;
            if (T < 0.05) T = 0.6;   // reheat
        }
        long long before = cost;
        int v = movable[rng() % movable.size()];
        int mv = rng() % 2;
        if (mv == 0 && !(ext && isB[v])) {
            ll x = lo + (ll)(rng() % (hi - lo + 1));
            if (who[x] != -1) continue;
            ll old = lab[v];
            changeLabel(v, x);
            long long dc = cost - before;
            if (dc > 0 && U(rng) >= std::exp(-dc / T)) changeLabel(v, old);
        } else {
            int u = movable[rng() % movable.size()];
            if (u == v || (ext && isB[u] != isB[v])) continue;
            swapLabels(u, v);
            long long dc = cost - before;
            if (dc > 0 && U(rng) >= std::exp(-dc / T)) swapLabels(u, v);
        }
        if (cost < best) best = cost;
    }
    double el = std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
    if (cost == 0) {
        Labeling L = emptyLabeling(m, n, t, k);
        for (int h = 0; h < m; ++h) L.a[h] = lab[vA(h)];
        for (int i = 0; i < n; ++i) L.b[i] = lab[vB(i)];
        for (int j = 0; j < n; ++j) L.c[j] = lab[vC(j)];
        for (int l = 0; l < k; ++l) L.d[l] = lab[vD(l)];
        std::string why = verifyGraceful(L);
        printLabeling(stdout, L, why.empty() ? (ext ? "[verified, ext-ansatz]" : "[verified]") : ("[VERIFY FAILED " + why + "]").c_str());
        std::printf("m=%d n=%d t=%d k=%d : FOUND%s  %.2fs\n", m, n, t, k, ext ? " (ext)" : "", el);
    } else {
        std::printf("m=%d n=%d t=%d k=%d : not found%s (best cost %lld)  %.2fs\n", m, n, t, k, ext ? " (ext)" : "", best, el);
    }
    return 0;
}
