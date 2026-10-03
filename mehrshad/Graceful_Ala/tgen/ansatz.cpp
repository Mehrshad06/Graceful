// ============================================================================
//  ansatz.cpp  —  exact-cover search for the C-layer of the "lower part"
//
//  Setting (A-extension ansatz):  b_i = beta(i) with {b_i} = {0..n-1},
//  one A-vertex on top (a = (k+t+1)n, so A-B = the top block), D fixed.
//  Then we need  core ∪ (C-D)  =  [1, (k+t)n]  exactly.
//  For each c_j the candidate labels x give a fixed "profile"
//      P_j(x) = { x - beta(i) : i in window(j) } ∪ { |x - d| : d in D },
//  and we need an exact cover of [1,(k+t)n] by one profile per j.
//
//  usage: ansatz n t k MODE [params] [--all] [--max N]
//     MODE cons  delta          D = {delta, ..., delta+k-1}
//     MODE ap    delta g        D = {delta + g*l}
//     MODE list  d0 d1 ...      D given explicitly (k values)
//     MODE scan                 try all consecutive D and all APs, print counts
//  B = identity (b_i = i) unless --beta rev (b_i = n-1-i).
// ============================================================================
#include "../ala.h"
#include <bitset>
#include <cstdlib>
#include <string>

typedef std::bitset<1024> BS;

struct Cover {
    int n, t, k;
    ll Q;                      // (k+t)n
    std::vector<int> beta;     // B labels
    std::vector<ll> D;
    std::vector<std::vector<std::pair<ll, BS>>> cand;   // per j
    std::vector<ll> c;         // chosen labels
    std::vector<char> usedJ;
    BS covered;
    long long sols = 0, maxSols = 1, nodes = 0, nodeLimit = 2000000000LL;
    bool storeAll = false;
    std::vector<std::vector<ll>> found;

    bool build() {
        Q = (ll)(k + t) * n;
        ll q = Q + n;   // with the single top A-vertex
        std::vector<char> taken(q + 1, 0);
        for (int i = 0; i < n; ++i) taken[beta[i]] = 1;
        taken[q] = 1;
        for (ll d : D) {
            if (d < 0 || d > q || taken[d]) return false;
            taken[d] = 1;
        }
        // D-A and D-B have no edges; D-D none. Check nothing else.
        cand.assign(n, {});
        for (int j = 0; j < n; ++j) {
            for (ll x = 0; x < q; ++x) {
                if (taken[x]) continue;
                BS s;
                bool ok = true;
                auto add = [&](ll v) {
                    if (v < 0) v = -v;
                    if (v < 1 || v > Q || s[v]) { ok = false; return; }
                    s[v] = 1;
                };
                for (int u = 0; u < t && ok; ++u) add(x - beta[((j - u) % n + n) % n]);
                for (ll d : D) { if (!ok) break; add(x - d); }
                if (ok) cand[j].push_back({x, s});
            }
        }
        return true;
    }
    bool stop() const { return (!storeAll && sols >= maxSols) || nodes > nodeLimit; }
    void rec(int placed) {
        if (stop()) return;
        ++nodes;
        if (placed == n) {
            ++sols;
            if ((long long)found.size() < maxSols) found.push_back(c);
            return;
        }
        ll v = 1;
        while (v <= Q && covered[v]) ++v;
        if (v > Q) return;
        for (int j = 0; j < n; ++j) {
            if (usedJ[j]) continue;
            for (auto& pr : cand[j]) {
                if (!pr.second[v]) continue;
                if ((pr.second & covered).any()) continue;
                bool dup = false;
                for (int jj = 0; jj < n; ++jj) if (usedJ[jj] && c[jj] == pr.first) { dup = true; break; }
                if (dup) continue;
                usedJ[j] = 1; c[j] = pr.first; covered |= pr.second;
                rec(placed + 1);
                covered ^= pr.second; usedJ[j] = 0; c[j] = -1;
                if (stop()) return;
            }
        }
    }
    long long solve() {
        c.assign(n, -1);
        usedJ.assign(n, 0);
        covered.reset();
        sols = 0; nodes = 0; found.clear();
        if (!build()) return 0;
        rec(0);
        return sols;
    }
    Labeling toLabeling(const std::vector<ll>& cc) const {
        Labeling L = emptyLabeling(1, n, t, k);
        L.a[0] = Q + n;
        for (int i = 0; i < n; ++i) L.b[i] = beta[i];
        for (int j = 0; j < n; ++j) L.c[j] = cc[j];
        for (int l = 0; l < k; ++l) L.d[l] = D[l];
        return L;
    }
};

int main(int argc, char** argv) {
    if (argc < 5) { std::printf("usage: ansatz n t k MODE ...\n"); return 1; }
    Cover C;
    C.n = std::atoi(argv[1]); C.t = std::atoi(argv[2]); C.k = std::atoi(argv[3]);
    std::string mode = argv[4];
    C.beta.resize(C.n);
    for (int i = 0; i < C.n; ++i) C.beta[i] = i;
    int a = 5;
    std::vector<ll> params;
    for (; a < argc && argv[a][0] != '-'; ++a) params.push_back(std::atoll(argv[a]));
    for (; a < argc; ++a) {
        std::string s = argv[a];
        if (s == "--all") { C.storeAll = true; C.maxSols = 1000000; }
        else if (s == "--max" && a + 1 < argc) C.maxSols = std::atoll(argv[++a]);
        else if (s == "--beta" && a + 1 < argc) {
            std::string b = argv[++a];
            if (b == "rev") for (int i = 0; i < C.n; ++i) C.beta[i] = C.n - 1 - i;
        } else if (s == "--nodes" && a + 1 < argc) C.nodeLimit = std::atoll(argv[++a]);
    }
    const int n = C.n, t = C.t, k = C.k;
    ll q = (ll)(k + t + 1) * n;
    if (mode == "scan") {
        C.maxSols = 1;
        std::printf("n=%d t=%d k=%d : consecutive D=[delta,delta+k):", n, t, k);
        for (ll delta = 0; delta + k - 1 < q; ++delta) {
            C.D.clear();
            for (int l = 0; l < k; ++l) C.D.push_back(delta + l);
            if (C.solve()) std::printf(" %lld", delta);
        }
        std::printf("\n");
        if (k >= 2) {
            std::printf("n=%d t=%d k=%d : AP D={delta+g*l} (g>=2):", n, t, k);
            for (ll g = 2; g <= q; ++g)
                for (ll delta = 0; delta + g * (k - 1) < q; ++delta) {
                    C.D.clear();
                    for (int l = 0; l < k; ++l) C.D.push_back(delta + g * l);
                    if (C.solve()) std::printf(" (%lld,%lld)", delta, g);
                }
            std::printf("\n");
        }
        return 0;
    }
    if (mode == "cons") for (int l = 0; l < k; ++l) C.D.push_back(params[0] + l);
    else if (mode == "ap") for (int l = 0; l < k; ++l) C.D.push_back(params[0] + params[1] * l);
    else if (mode == "list") C.D = params;
    long long s = C.solve();
    for (auto& cc : C.found) {
        Labeling L = C.toLabeling(cc);
        std::string why = verifyGraceful(L);
        printLabeling(stdout, L, why.empty() ? "[verified]" : ("[FAIL " + why + "]").c_str());
    }
    std::printf("solutions=%lld nodes=%lld\n", s, C.nodes);
    return 0;
}
