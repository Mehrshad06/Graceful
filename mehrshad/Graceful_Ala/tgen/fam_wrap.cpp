// ============================================================================
//  fam_wrap.cpp  —  "AP + boundary" family
//     b_i = i  (i < n),  one A-vertex on top  (A-extension gives every m)
//     non-wrap C:  c_j = mu + g*j        for j in [t-1, n-1]
//     D = {delta, delta+1, ..., delta+k-1}           (consecutive)
//     wrap C:      c_0..c_{t-2} free   (searched)
//  For every (mu, delta) the wrap labels are searched exhaustively.
//  usage: fam_wrap n t k g [--all]
// ============================================================================
#include "../ala.h"
#include <cstdlib>
#include <string>

int n, t, k, g;
ll Q, q;
std::vector<char> usedL, usedD;
Labeling L;
long long found = 0;
bool all = false;

// assign label x to wrap vertex j (checks against everything already placed)
bool tryAssign(int j, ll x, std::vector<ll>& diffs) {
    if (x < 0 || x > q || usedL[x]) return false;
    diffs.clear();
    for (int s = 0; s < t; ++s) diffs.push_back(std::llabs(x - L.b[((j - s) % n + n) % n]));
    for (ll d : L.d) diffs.push_back(std::llabs(x - d));
    for (size_t a = 0; a < diffs.size(); ++a) {
        ll e = diffs[a];
        if (e < 1 || e > Q || usedD[e]) return false;
        for (size_t b = 0; b < a; ++b) if (diffs[b] == e) return false;
    }
    return true;
}

void recWrap(int j, ll mu, ll delta) {
    if (!all && found > 0) return;
    if (j == t - 1) {
        if (verifyGraceful(L).empty()) {
            ++found;
            std::printf("  mu=%lld delta=%lld  wrap:", mu, delta);
            for (int w = 0; w < t - 1; ++w) std::printf(" c%d=%lld", w, L.c[w]);
            std::printf("   [mu-(k+1)n=%lld, delta-n=%lld]\n", mu - (ll)(k + 1) * n, delta - n);
        }
        return;
    }
    std::vector<ll> diffs;
    for (ll x = 0; x < q; ++x) {
        if (!tryAssign(j, x, diffs)) continue;
        L.c[j] = x; usedL[x] = 1;
        for (ll e : diffs) usedD[e] = 1;
        recWrap(j + 1, mu, delta);
        for (ll e : diffs) usedD[e] = 0;
        usedL[x] = 0; L.c[j] = -1;
    }
}

int main(int argc, char** argv) {
    n = std::atoi(argv[1]); t = std::atoi(argv[2]); k = std::atoi(argv[3]); g = std::atoi(argv[4]);
    all = argc > 5 && std::string(argv[5]) == "--all";
    Q = (ll)(k + t) * n;
    q = Q + n;
    std::printf("n=%d t=%d k=%d g=%d\n", n, t, k, g);
    for (ll mu = 0; mu < q; ++mu)
        for (ll delta = 0; delta + k - 1 < q; ++delta) {
            L = emptyLabeling(1, n, t, k);
            L.a[0] = q;
            for (int i = 0; i < n; ++i) L.b[i] = i;
            for (int l = 0; l < k; ++l) L.d[l] = delta + l;
            bool ok = true;
            for (int j = t - 1; j < n; ++j) { L.c[j] = mu + (ll)g * j; if (L.c[j] > q) ok = false; }
            if (!ok) continue;
            usedL.assign(q + 1, 0); usedD.assign(Q + 1, 0);
            auto take = [&](ll x) { if (x < 0 || x > q || usedL[x]) ok = false; else usedL[x] = 1; };
            take(q);
            for (int i = 0; i < n; ++i) take(L.b[i]);
            for (ll d : L.d) take(d);
            for (int j = t - 1; j < n; ++j) take(L.c[j]);
            if (!ok) continue;
            // differences of the fixed part (core + C-D of non-wrap vertices)
            for (int j = t - 1; j < n && ok; ++j) {
                for (int s = 0; s < t && ok; ++s) {
                    ll e = std::llabs(L.c[j] - L.b[j - s]);
                    if (e < 1 || e > Q || usedD[e]) ok = false; else usedD[e] = 1;
                }
                for (ll d : L.d) {
                    if (!ok) break;
                    ll e = std::llabs(L.c[j] - d);
                    if (e < 1 || e > Q || usedD[e]) ok = false; else usedD[e] = 1;
                }
            }
            if (!ok) continue;
            recWrap(0, mu, delta);
            if (!all && found > 0) return 0;
        }
    std::printf("  total=%lld\n", found);
    return 0;
}
