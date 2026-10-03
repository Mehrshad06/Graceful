// ============================================================================
//  runs.cpp  —  exact-cover search in the "runs" family
//
//  b_i = i, one A-vertex on top (A-extension => every m).
//  The indices of C are cut into s = n/r runs: consecutive segments of the
//  orbit u0, u0+e, u0+2e, ... (mod n)   (needs gcd(e,n) = 1).
//  Run rho gets labels x_rho, x_rho+g, ..., x_rho+g(r-1)   (x_rho searched).
//  D = { delta + sD*l : l < k }   (delta scanned, sD given).
//  An exact cover of [1,(k+t)n] by the run profiles is searched.
//
//  usage: runs n t k r e g sD [--all] [--first]
//  prints every (u0, delta) that admits a solution (and the x_rho's).
// ============================================================================
#include "../ala.h"
#include <bitset>
#include <cstdlib>
#include <numeric>
#include <string>

typedef std::bitset<2048> BS;

int n, t, k, r, e, g, sD, s;
ll Q, q;
std::vector<std::vector<int>> runIdx;
std::vector<ll> D;
std::vector<std::vector<std::pair<ll, BS>>> cand;
std::vector<ll> xs;
std::vector<char> usedRun;
BS covered;
long long sols;
bool firstOnly = true;

bool profile(int rho, ll x, BS& out, std::vector<char>& taken) {
    out.reset();
    for (int i = 0; i < r; ++i) {
        ll c = x + (ll)g * i;
        if (c < 0 || c >= q || taken[c]) return false;
    }
    for (int i = 0; i < r; ++i) {
        ll c = x + (ll)g * i;
        int j = runIdx[rho][i];
        for (int u = 0; u < t; ++u) {
            ll v = std::llabs(c - (ll)(((j - u) % n + n) % n));
            if (v < 1 || v > Q || out[v]) return false;
            out[v] = 1;
        }
        for (ll d : D) {
            ll v = std::llabs(c - d);
            if (v < 1 || v > Q || out[v]) return false;
            out[v] = 1;
        }
    }
    return true;
}

// label overlap between runs is checked through label sets
std::vector<std::pair<ll, ll>> usedIntervals;
bool labelsClash(ll x) {
    for (int i = 0; i < r; ++i) {
        ll c = x + (ll)g * i;
        for (int p = 0; p < s; ++p)
            if (usedRun[p]) {
                ll d = c - xs[p];
                if (d >= 0 && d % g == 0 && d / g < r) return true;
            }
    }
    return false;
}

void rec(int placed) {
    if (firstOnly && sols) return;
    if (placed == s) { ++sols; return; }
    ll v = 1;
    while (v <= Q && covered[v]) ++v;
    for (int p = 0; p < s; ++p) {
        if (usedRun[p]) continue;
        for (auto& pr : cand[p]) {
            if (!pr.second[v] || (pr.second & covered).any()) continue;
            if (labelsClash(pr.first)) continue;
            usedRun[p] = 1; xs[p] = pr.first; covered |= pr.second;
            rec(placed + 1);
            covered ^= pr.second; usedRun[p] = 0;
            if (firstOnly && sols) return;
        }
    }
}

int main(int argc, char** argv) {
    if (argc < 8) { std::printf("usage: runs n t k r e g sD [--all]\n"); return 1; }
    n = std::atoi(argv[1]); t = std::atoi(argv[2]); k = std::atoi(argv[3]); r = std::atoi(argv[4]);
    e = std::atoi(argv[5]); g = std::atoi(argv[6]); sD = std::atoi(argv[7]);
    for (int a = 8; a < argc; ++a) if (std::string(argv[a]) == "--all") firstOnly = false;
    if (n % r || std::gcd(((e % n) + n) % n, n) != 1) { std::printf("bad r/e\n"); return 1; }
    s = n / r;
    Q = (ll)(k + t) * n;
    q = Q + n;
    int hits = 0;
    for (int u0 = 0; u0 < n; ++u0) {
        runIdx.assign(s, {});
        int cur = u0;
        for (int p = 0; p < s; ++p)
            for (int i = 0; i < r; ++i) { runIdx[p].push_back(cur); cur = ((cur + e) % n + n) % n; }
        for (ll delta = n; delta + (ll)sD * (k - 1) < q; ++delta) {
            D.clear();
            for (int l = 0; l < k; ++l) D.push_back(delta + (ll)sD * l);
            std::vector<char> taken(q + 1, 0);
            for (int i = 0; i < n; ++i) taken[i] = 1;
            taken[q] = 1;
            for (ll d : D) taken[d] = 1;
            cand.assign(s, {});
            for (int p = 0; p < s; ++p)
                for (ll x = n; x < q; ++x) {
                    BS b;
                    if (profile(p, x, b, taken)) cand[p].push_back({x, b});
                }
            xs.assign(s, -1); usedRun.assign(s, 0); covered.reset(); sols = 0;
            rec(0);
            if (sols) {
                ++hits;
                // rebuild one labeling to verify
                firstOnly = true; sols = 0; xs.assign(s, -1); usedRun.assign(s, 0); covered.reset();
                rec(0);
                std::printf("u0=%d delta=%lld (delta-n=%lld) :", u0, delta, delta - n);
                for (int p = 0; p < s; ++p) std::printf(" x%d=%lld", p, xs[p]);
                std::printf("\n");
            }
        }
        if (u0 >= r) break;   // runs are rotations of each other beyond one period
    }
    std::printf("n=%d t=%d k=%d r=%d e=%d g=%d sD=%d : %d hits\n", n, t, k, r, e, g, sD, hits);
    return 0;
}
