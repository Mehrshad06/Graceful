// ============================================================================
//  classify.cpp  —  status of Ala(m, Circ_n(t), k) for small parameters
//
//  For one instance (m,n,t,k) decides, in this order:
//    ROSA   : n = 2 mod 4, t odd, m,k odd       -> NOT graceful (proved)
//    T / R / S / t=1 (+ layer reversal)         -> graceful (explicit theorem, constructions.h)
//    KNOWN  : crown labelings n=7,8 (m=k=1) from mehrshad/found/
//    EXT    : a certificate file ext-ansatz for (n,t,k) [or (n,t,m) reversed]
//             exists  -> graceful for every m  (A-extension lemma)
//    SA     : simulated annealing finds a labeling (verified)
//    EXH    : exact search decides (found / NONE)
//    ?      : undecided within the time limits
//  The labeling (if any) is printed and independently verified.
//
//  usage: classify m n t k [saTime] [exTime]
// ============================================================================
#include "gsearch.h"
#include "../constructions.h"
#include <chrono>
#include <cmath>
#include <cstdlib>
#include <fstream>
#include <random>
#include <sstream>
#include <string>

// read an ext-ansatz certificate for (n,t,k): labels of Ala(1,G,k) with B={0..n-1}, a=q
bool readExt(int n, int t, int k, Labeling& L1) {
    std::ifstream f("sa_ext/" + std::to_string(n) + "_" + std::to_string(t) + "_" + std::to_string(k) + ".txt");
    if (!f) return false;
    std::string line;
    std::vector<std::vector<ll>> rows;
    bool ok = false;
    while (std::getline(f, line)) {
        if (line.find("FOUND") != std::string::npos) ok = true;
        size_t p = line.find(':');
        if (line.size() > 3 && line[0] == ' ' && p != std::string::npos && p < 5) {
            std::stringstream ss(line.substr(p + 1));
            std::vector<ll> v; ll x;
            while (ss >> x) v.push_back(x);
            rows.push_back(v);
        }
    }
    if (!ok || rows.size() != 4) return false;
    L1 = emptyLabeling(1, n, t, k);
    L1.a = rows[0]; L1.b = rows[1]; L1.c = rows[2]; L1.d = rows[3];
    return verifyGraceful(L1).empty();
}
Labeling extendA(const Labeling& L1, int m) {   // A-extension lemma
    Labeling L = L1;
    L.m = m;
    L.a.clear();
    for (int j = 0; j < m; ++j) L.a.push_back(L1.a[0] + (ll)j * L1.n);
    return L;
}

// ---------------- simulated annealing (general) ----------------
bool annealing(int m, int n, int t, int k, double tl, unsigned seed, Labeling& out) {
    const int V = m + 2 * n + k;
    const ll q = (ll)n * (m + t + k);
    std::vector<std::vector<int>> adj(V);
    auto addE = [&](int u, int v) { adj[u].push_back(v); adj[v].push_back(u); };
    for (int h = 0; h < m; ++h) for (int i = 0; i < n; ++i) addE(h, m + i);
    for (int i = 0; i < n; ++i) for (int s = 0; s < t; ++s) addE(m + i, m + n + (i + s) % n);
    for (int j = 0; j < n; ++j) for (int l = 0; l < k; ++l) addE(m + n + j, m + 2 * n + l);
    std::mt19937_64 rng(seed);
    std::vector<ll> lab(V);
    std::vector<int> who(q + 1, -1);
    std::vector<ll> pool;
    for (ll x = 0; x <= q; ++x) pool.push_back(x);
    std::shuffle(pool.begin(), pool.end(), rng);
    for (int v = 0; v < V; ++v) { lab[v] = pool[v]; who[pool[v]] = v; }
    std::vector<int> cnt(q + 1, 0);
    long long cost = 0;
    auto addD = [&](ll d, int sg) {
        if (sg > 0) { if (cnt[d] >= 1) ++cost; ++cnt[d]; } else { --cnt[d]; if (cnt[d] >= 1) --cost; }
    };
    for (int u = 0; u < V; ++u) for (int v : adj[u]) if (u < v) addD(std::llabs(lab[u] - lab[v]), 1);
    auto change = [&](int v, ll x) {
        for (int w : adj[v]) addD(std::llabs(lab[v] - lab[w]), -1);
        who[lab[v]] = -1; lab[v] = x; who[x] = v;
        for (int w : adj[v]) addD(std::llabs(lab[v] - lab[w]), 1);
    };
    auto swp = [&](int u, int v) {
        ll a = lab[u], b = lab[v];
        for (int w : adj[u]) addD(std::llabs(lab[u] - lab[w]), -1);
        for (int w : adj[v]) if (w != u) addD(std::llabs(lab[v] - lab[w]), -1);
        lab[u] = b; lab[v] = a; who[a] = v; who[b] = u;
        for (int w : adj[u]) addD(std::llabs(lab[u] - lab[w]), 1);
        for (int w : adj[v]) if (w != u) addD(std::llabs(lab[v] - lab[w]), 1);
    };
    std::uniform_real_distribution<double> U(0, 1);
    auto t0 = std::chrono::steady_clock::now();
    double T = 1.0;
    long long it = 0;
    while (cost > 0) {
        if ((++it & 1023) == 0) {
            if (std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count() > tl) break;
            T *= 0.9995; if (T < 0.05) T = 0.6;
        }
        long long before = cost;
        int v = rng() % V;
        if (rng() % 2 == 0) {
            ll x = (ll)(rng() % (q + 1));
            if (who[x] != -1) continue;
            ll old = lab[v];
            change(v, x);
            long long dc = cost - before;
            if (dc > 0 && U(rng) >= std::exp(-dc / T)) change(v, old);
        } else {
            int u = rng() % V;
            if (u == v) continue;
            swp(u, v);
            long long dc = cost - before;
            if (dc > 0 && U(rng) >= std::exp(-dc / T)) swp(u, v);
        }
    }
    if (cost) return false;
    out = emptyLabeling(m, n, t, k);
    for (int h = 0; h < m; ++h) out.a[h] = lab[h];
    for (int i = 0; i < n; ++i) out.b[i] = lab[m + i];
    for (int j = 0; j < n; ++j) out.c[j] = lab[m + n + j];
    for (int l = 0; l < k; ++l) out.d[l] = lab[m + 2 * n + l];
    return verifyGraceful(out).empty();
}

int main(int argc, char** argv) {
    int m = std::atoi(argv[1]), n = std::atoi(argv[2]), t = std::atoi(argv[3]), k = std::atoi(argv[4]);
    double saT = argc > 5 ? std::atof(argv[5]) : 20, exT = argc > 6 ? std::atof(argv[6]) : 120;
    std::string tag;
    Labeling L;
    bool have = false;
    if (rosaNot(m, n, t, k)) {
        std::printf("m=%d n=%d t=%d k=%d : NOT  [ROSA]\n", m, n, t, k);
        return 0;
    }
    tag = buildCirc(m, n, t, k, L);
    have = !tag.empty();
    // known labelings of the crown (t = n-1, m = k = 1) from mehrshad/found/ (circulant convention)
    if (!have && m == 1 && k == 1 && n == 7 && t == 6) {
        L = emptyLabeling(1, 7, 6, 1);
        L.a = {55}; L.b = {0, 16, 2, 4, 28, 38, 26}; L.c = {56, 41, 7, 49, 48, 40, 12}; L.d = {6};
        tag = "KNOWN"; have = true;
    }
    if (!have && m == 1 && k == 1 && n == 8 && t == 7) {
        L = emptyLabeling(1, 8, 7, 1);
        L.a = {72}; L.b = {0, 14, 63, 54, 45, 37, 8, 29}; L.c = {71, 70, 69, 68, 67, 66, 65, 44}; L.d = {21};
        tag = "KNOWN"; have = true;
    }
    Labeling L1;
    if (!have && readExt(n, t, k, L1)) { L = extendA(L1, m); tag = "EXT"; have = true; }
    if (!have && readExt(n, t, m, L1)) { L = reverseLayers(extendA(L1, k)); tag = "EXT'"; have = true; }
    if (!have) {
        for (unsigned seed = 1; seed <= 3 && !have; ++seed)
            if (annealing(m, n, t, k, saT, seed, L)) { tag = "SA"; have = true; }
    }
    if (!have) {
        GSearch G(m, n, k, consecutiveShifts(t));
        G.timeLimit = exT;
        G.run();
        if (G.solutions) { L = G.found[0]; tag = "EXH"; have = true; }
        else if (!G.timedOut) { std::printf("m=%d n=%d t=%d k=%d : NOT  [EXH]\n", m, n, t, k); return 0; }
    }
    if (!have) { std::printf("m=%d n=%d t=%d k=%d : ?  [open]\n", m, n, t, k); return 0; }
    std::string why = verifyGraceful(L);
    std::printf("m=%d n=%d t=%d k=%d : YES  [%s]%s\n", m, n, t, k, tag.c_str(), why.empty() ? "" : "  VERIFY FAILED");
    printLabeling(stdout, L, why.empty() ? "[verified]" : "[FAILED]");
    return 0;
}
