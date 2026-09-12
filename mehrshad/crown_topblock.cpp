// =============================================================================
//  crown_topblock.cpp  --  search the "top block + outlier" family.
//
//  Every verified labeling we have for larger n has the same silhouette: one
//  colour class consists of a RUN of N-1 consecutive labels at the top of the
//  range together with a single outlier.  This program searches exactly that
//  family for the crown graph Cr(N) = K_{N,N} - I  (n = N-1):
//
//        Y = T u {w},   T = { m-N+2, ..., m }   (N-1 consecutive),  w < m-N+2
//        X = { x_1 = 0 < x_2 < ... < x_N }
//
//  Then for every x the pairs x*T give the length-(N-1) interval
//        I_x = [ m-N+2-x , m-x ]
//  and x*w gives the single value |w-x|.  Gracefulness is equivalent to
//        multiset( U_x I_x  +  {|w-x|} )  covers [1,m], excess exactly N,
//  and the N excess pairs forming a perfect matching (stage 2, as elsewhere).
//
//  Since the intervals move upward as x decreases, the x's are chosen in
//  DECREASING order and the coverage grows from the bottom, which gives the
//  same "smallest uncovered value" pruning as crown_sumset.cpp.
//
//  build: g++ -O3 -march=native -std=c++20 -static crown_topblock.cpp -o crown_topblock
//  run  : ./crown_topblock <n> [--all] [--time SEC] [--quiet] [--w W]
// =============================================================================
#include <bits/stdc++.h>
using namespace std;

static int N, M, W;
static vector<int> cnt;                 // multiplicity of each difference 1..m
static int Xv[64], nx, excess, uncov;
static long long nodes = 0, found = 0, want = 1;
static bool quiet = false, stop_ = false, timedOut = false;
static double tlimit = 1e18;
static chrono::steady_clock::time_point t0;

// ---- stage 2 -----------------------------------------------------------------
static vector<int> mateX, mateY;
struct Grp { vector<pair<int,int> > pairs; int need; };
static vector<Grp> grps;
static bool matchDfs(size_t gi);
static bool pickFrom(size_t gi, int start, int c) {
    Grp &g = grps[gi];
    if (c == g.need) return matchDfs(gi + 1);
    for (int p = start; p < (int)g.pairs.size(); ++p) {
        int i = g.pairs[p].first, j = g.pairs[p].second;
        if (mateX[i] >= 0 || mateY[j] >= 0) continue;
        mateX[i] = j; mateY[j] = i;
        if (pickFrom(gi, p + 1, c + 1)) return true;
        mateX[i] = -1; mateY[j] = -1;
    }
    return false;
}
static bool matchDfs(size_t gi) { return gi == grps.size() ? true : pickFrom(gi, 0, 0); }

static bool solveMatching(const vector<int> &X, const vector<int> &Y) {
    vector<vector<pair<int,int> > > byD(M + 1);
    for (int i = 0; i < N; ++i) for (int j = 0; j < N; ++j)
        byD[abs(X[i] - Y[j])].push_back(make_pair(i, j));
    grps.clear();
    for (int d = 1; d <= M; ++d)
        if ((int)byD[d].size() > 1) { Grp g; g.pairs = byD[d]; g.need = (int)byD[d].size() - 1; grps.push_back(g); }
    sort(grps.begin(), grps.end(), [](const Grp &a, const Grp &b) { return a.pairs.size() < b.pairs.size(); });
    mateX.assign(N, -1); mateY.assign(N, -1);
    return matchDfs(0);
}

static bool verify(const vector<int> &X, const vector<int> &Y) {
    set<int> all(X.begin(), X.end()); all.insert(Y.begin(), Y.end());
    if ((int)all.size() != 2 * N || *all.begin() < 0 || *all.rbegin() > M) return false;
    vector<char> seen(M + 1, 0); int c = 0;
    for (int i = 0; i < N; ++i) for (int j = 0; j < N; ++j) if (i != j) {
        int d = abs(X[i] - Y[j]);
        if (d < 1 || d > M || seen[d]) return false;
        seen[d] = 1; ++c;
    }
    return c == M;
}

static void emit() {
    vector<int> Xs(Xv, Xv + N), Ys;
    for (int t = M - N + 2; t <= M; ++t) Ys.push_back(t);
    Ys.push_back(W);
    if (!solveMatching(Xs, Ys)) return;
    vector<int> X(N), Y(N);
    for (int i = 0; i < N; ++i) { X[i] = Xs[i]; Y[i] = Ys[mateX[i]]; }
    if (!verify(X, Y)) { fprintf(stderr, "INTERNAL verify failed\n"); exit(9); }
    ++found;
    if (quiet) return;
    sort(Xs.begin(), Xs.end());
    printf("--- n = %d (N = %d, m = %d)  w = %d  [VERIFIED] ---\n", N - 1, N, M, W);
    printf("   X = ["); for (int i = 0; i < N; ++i) printf("%s%d", i ? "," : "", Xs[i]); printf("]\n");
    printf("   gaps = ["); for (int i = 1; i < N; ++i) printf("%s%d", i > 1 ? "," : "", Xs[i] - Xs[i-1]); printf("]\n");
    printf("   Y = T u {w},  T = [%d..%d]\n", M - N + 2, M);
    fflush(stdout);
}

static int firstUncov(int from) { while (from <= M && cnt[from]) ++from; return from; }

// place x-values in decreasing order; nx placed so far, last one = prev
static void dfs(int prev, int sFrom) {
    if (stop_) return;
    if ((++nodes & 0x3FFFF) == 0 &&
        chrono::duration<double>(chrono::steady_clock::now() - t0).count() > tlimit) { stop_ = timedOut = true; return; }
    if (nx == N) {
        if (uncov == 0 && excess == N) { emit(); if (found >= want) stop_ = true; }
        return;
    }
    int rem = N - nx;
    if ((int)(N * N - nx * N) < uncov + (N - excess)) return;
    // Sweep bound: every future interval  I_{x'} = [m-N+2-x', m-x'] with x' < prev
    // starts at or above  F = m-N+3-prev.  Anything still uncovered BELOW F can
    // therefore only be supplied by one of the `rem` outlier values |w-x'|,
    // so at most `rem` such holes may remain.
    int F = M - N + 3 - prev;
    int holes = 0;
    for (int d = 1; d < F && d <= M; ++d) if (!cnt[d]) { if (++holes > rem) return; }
    int lo = 0;
    int hi = prev - 1;
    if (rem == 1) { lo = 0; hi = 0; }        // the last x must be 0 (label 0 is used)
    for (int x = hi; x >= lo; --x) {
        if (x == W) continue;
        if (x > M - N + 1) continue;         // must not collide with T
        if (rem > 1 && x == 0) continue;
        int de = 0, un = 0;
        int a = M - N + 2 - x, b = M - x;
        bool bad = false;
        for (int d = a; d <= b; ++d) { if (d < 1) { bad = true; break; } if (cnt[d]++) ++de; else ++un; }
        if (!bad) {
            int dw = abs(W - x);
            if (dw < 1 || dw > M) bad = true;
            else { if (cnt[dw]++) ++de; else ++un; }
        }
        if (!bad) {
            excess += de; uncov -= un; Xv[nx++] = x;
            if (excess <= N) dfs(x, sFrom);
            --nx; uncov += un; excess -= de;
            --cnt[abs(W - x)];
        }
        for (int d = a; d <= b; ++d) if (d >= 1 && d <= M) --cnt[d];
        if (stop_) return;
    }
}

int main(int argc, char **argv) {
    if (argc < 2) { fprintf(stderr, "usage: %s <n> [--all] [--time SEC] [--quiet] [--w W]\n", argv[0]); return 1; }
    int n = atoi(argv[1]); int fixw = -1;
    for (int i = 2; i < argc; ++i) { string s = argv[i];
        if (s == "--all") want = LLONG_MAX;
        else if (s == "--time") tlimit = atof(argv[++i]);
        else if (s == "--quiet") quiet = true;
        else if (s == "--w") fixw = atoi(argv[++i]); }
    N = n + 1; M = N * (N - 1);
    t0 = chrono::steady_clock::now();
    long long total = 0;
    for (int w = (fixw >= 0 ? fixw : 1); w <= (fixw >= 0 ? fixw : M - N + 1) && !stop_; ++w) {
        W = w;
        cnt.assign(M + 2, 0); nx = 0; excess = 0; uncov = M;
        dfs(M - N + 2, 1);
        total += nodes; nodes = 0;
    }
    double secs = chrono::duration<double>(chrono::steady_clock::now() - t0).count();
    printf("n = %2d  (N = %2d, m = %3d) : %lld top-block labeling%s%s  [%lld nodes, %.2fs]\n",
           n, N, M, found, found == 1 ? "" : "s",
           timedOut ? "  (TIMED OUT)" : (want == LLONG_MAX ? "  (exhaustive over w)" : ""), total, secs);
    return found ? 0 : 2;
}
