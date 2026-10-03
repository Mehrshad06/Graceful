// ============================================================================
//  corelemma.cpp  —  search for the "core lemma" permutations
//
//  Find permutations beta, gamma of {0..n-1} such that the n*t numbers
//        gamma((i+s) mod n) - g*beta(i),    i in Z_n, s = 0..t-1
//  are pairwise distinct and form an interval of length t*n.
//  (Then b_i = g*beta(i), c_j = X + gamma(j), D = AP of step n, A = blocks of
//   g consecutive labels gives a graceful Ala(m, Circ_n(t), k) for g | m.)
//
//  usage: corelemma n t g [--count] [--max N]
// ============================================================================
#include <cstdio>
#include <cstdlib>
#include <string>
#include <vector>

int n, t, g, gC = 1;   // values gC*gamma - g*beta
long long L;               // interval start
std::vector<int> beta, gam, usedB, usedG;
std::vector<char> usedV;   // value - L
long long sols = 0, maxSols = 1, nodes = 0;
bool countMode = false;
bool identG = false;   // --idg : force gamma = identity (or identity with swap)
int swA = -1, swB = -1;
int gTarget(int j) { return j == swA ? swB : j == swB ? swA : j; }

bool placeVal(long long v, std::vector<long long>& st) {
    long long o = v - L;
    if (o < 0 || o >= (long long)t * n || usedV[o]) return false;
    usedV[o] = 1; st.push_back(o);
    return true;
}

// step i: choose gamma(i+t-1) (if new, i.e. i+t-1 < n) and beta(i)
void rec(int i) {
    if (!countMode && sols >= maxSols) return;
    ++nodes;
    if (i == n) {
        ++sols;
        if (sols <= maxSols) {
            std::printf("beta :"); for (int x : beta) std::printf(" %d", x);
            std::printf("\ngamma:"); for (int x : gam) std::printf(" %d", x);
            std::printf("\n");
        }
        return;
    }
    int jn = i + t - 1;   // newly needed C index
    std::vector<int> gchoices;
    if (jn < n) { for (int v = 0; v < n; ++v) if (!usedG[v] && (!identG || v == gTarget(jn))) gchoices.push_back(v); }
    else gchoices.push_back(-1);
    for (int gv : gchoices) {
        if (gv >= 0) { gam[jn] = gv; usedG[gv] = 1; }
        for (int bv = 0; bv < n; ++bv) {
            if (usedB[bv]) continue;
            std::vector<long long> st;
            bool ok = true;
            for (int s = 0; s < t && ok; ++s) ok = placeVal((long long)gC * gam[(i + s) % n] - (long long)g * bv, st);
            if (ok) { usedB[bv] = 1; beta[i] = bv; rec(i + 1); usedB[bv] = 0; }
            for (long long o : st) usedV[o] = 0;
            if (!countMode && sols >= maxSols) break;
        }
        if (gv >= 0) { usedG[gv] = 0; gam[jn] = -1; }
        if (!countMode && sols >= maxSols) return;
    }
}

// choose gamma(0..t-2) first, then run
void pre(int j) {
    if (!countMode && sols >= maxSols) return;
    if (j == t - 1) { rec(0); return; }
    for (int v = 0; v < n; ++v) {
        if (usedG[v]) continue;
        if (identG && v != gTarget(j)) continue;
        usedG[v] = 1; gam[j] = v;
        pre(j + 1);
        usedG[v] = 0; gam[j] = -1;
    }
}

int main(int argc, char** argv) {
    n = std::atoi(argv[1]); t = std::atoi(argv[2]); g = std::atoi(argv[3]);
    for (int a = 4; a < argc; ++a) {
        std::string s = argv[a];
        if (s == "--count") countMode = true;
        else if (s == "--idg") identG = true;
        else if (s == "--gswap" && a + 2 < argc) { identG = true; swA = std::atoi(argv[++a]); swB = std::atoi(argv[++a]); }
        else if (s == "--gc" && a + 1 < argc) gC = std::atoi(argv[++a]);
        else if (s == "--max" && a + 1 < argc) maxSols = std::atoll(argv[++a]);
    }
    // sum condition: t*(1-g)*n(n-1)/2 = t*n*L + t*n*(t*n-1)/2
    long long num = (long long)(gC - g) * (n - 1) - ((long long)t * n - 1);
    if (num % 2 != 0) { std::printf("n=%d t=%d g=%d : sum condition fails (no solution)\n", n, t, g); return 0; }
    L = num / 2;
    beta.assign(n, -1); gam.assign(n, -1); usedB.assign(n, 0); usedG.assign(n, 0);
    usedV.assign((size_t)t * n, 0);
    pre(0);
    std::printf("n=%d t=%d g=%d : %s%lld solutions  (L=%lld, nodes=%lld)\n", n, t, g,
                countMode ? "" : "found ", sols, L, nodes);
    return 0;
}
