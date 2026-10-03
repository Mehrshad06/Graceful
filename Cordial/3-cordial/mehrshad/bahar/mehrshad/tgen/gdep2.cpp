// gdep2 n t M [zoneLo zoneHi] -- where does the answer depend on the core G?
// Lists every G-dependent point (m,k) in [1,M]^2 with the minority cores, and (optionally) counts
// G-dependent points of the zone classes (class Z with a bad parity) in the window [zoneLo,zoneHi]^2.
#include "gcore.h"
#include <thread>
#include <atomic>
using namespace gc;
int main(int argc, char** argv) {
    int n = atoi(argv[1]), t = atoi(argv[2]), M = atoi(argv[3]); int zl = argc > 5 ? atoi(argv[4]) : 0, zh = argc > 5 ? atoi(argv[5]) : 0;
    auto Gs = enumerateCached(n, t); int C = Gs.size(); vector<Profile> Ps(C);
    { atomic<int> nx(0); vector<thread> th; for (int T = 0; T < 28; T++) th.emplace_back([&] { for (;;) { int i = nx++; if (i >= C) break; Ps[i] = computeProfile(Gs[i]); } }); for (auto& x : th) x.join(); }
    auto scan = [&](vector<pair<int,int>> pts, bool print) {
        vector<string> pat(pts.size()); atomic<int> nx(0); vector<thread> th;
        for (int T = 0; T < 28; T++) th.emplace_back([&] { for (;;) { int i = nx++; if (i >= (int)pts.size()) break; string s; for (int g = 0; g < C; g++) s += solveG(pts[i].first, pts[i].second, Ps[g]) ? 'Y' : 'n'; pat[i] = s; } });
        for (auto& x : th) x.join();
        int dep = 0; map<int, int> coreHits;
        for (size_t i = 0; i < pts.size(); i++) { int y = count(pat[i].begin(), pat[i].end(), 'Y'); if (y == 0 || y == C) continue; dep++;
            char minor = (y <= C - y) ? 'Y' : 'n'; string who; for (int g = 0; g < C; g++) if (pat[i][g] == minor) { coreHits[g + 1]++; if (who.size() < 60) who += "G" + to_string(g + 1) + " "; }
            if (print) printf("  (%d,%d): %s only for %s(%d of %d cores)\n", pts[i].first, pts[i].second, minor == 'Y' ? "YES" : "NO", who.c_str(), minor == 'Y' ? y : C - y, C); }
        printf("  -> %d G-dependent points; cores involved (core:count):", dep); for (auto& [g, c] : coreHits) printf(" G%d:%d", g, c); printf("\n"); return dep; };
    printf("n=%d t=%d, %d cores; box [1,%d]^2\n", n, t, C, M);
    vector<pair<int,int>> pts; for (int m = 1; m <= M; m++) for (int k = 1; k <= M; k++) pts.push_back({m, k}); scan(pts, true);
    if (zh > 0) { vector<pair<int,int>> zp; int pb = badParity(n, t);
        for (int m = zl; m <= zh; m++) for (int k = zl; k <= zh; k++) if (classZ(m, k, n, t) && pb >= 0 && ((((m + t - n) & 1) == pb) || (((k + t - n) & 1) == pb))) zp.push_back({m, k});
        printf("zone classes, window [%d,%d]^2: %zu points\n", zl, zh, zp.size()); scan(zp, false); }
    for (int g = 0; g < C; g++) if (g < 3) printf("G%d = [%s]\n", g + 1, graphStr(Gs[g]).c_str());
}
