// =============================================================================
//  crown_sumset.cpp  --  the FAST solver.
//
//  Searches for SEPARATED graceful labelings of the crown graph
//  Cr(N) = K_{N,N} - I   (= the project's n-regular Ala graph, n = N-1).
//
//  THEORY (see ANALYSIS.md).  With  c = max Y,  a_i = x_i-(c+1),  b_j = c-y_j :
//        x_i - y_j = a_i + b_j + 1
//  so the labeling is graceful  <=>  { a_i+b_j : i != j } = {0,...,m-1},
//  m = N(N-1).  Since the number of pairs is N^2 = m + N, this says:
//
//     (*) every value of [0,m-1] is hit by the sumset A+B, the total
//         multiplicity excess is exactly N, and the N "excess" pairs can be
//         chosen to form a PERFECT MATCHING between A and B.
//
//  So the search splits into two independent, much smaller problems:
//     stage 1  find the SORTED SETS A,B  (this file's DFS)      <- the hard part
//     stage 2  choose the excess pairs as a perfect matching     <- tiny backtrack
//
//  Stage-1 DFS adds the 2N elements in non-decreasing value order.  If f is the
//  last value added, every future sum is >= f, so every sum < f must already be
//  covered; hence the next value v obeys   f <= v <= s ,  where s is the
//  smallest uncovered sum.  That makes the branching factor tiny.
//
//  build: g++ -O3 -march=native -std=c++20 -static crown_sumset.cpp -o crown_sumset
//  run  : ./crown_sumset <n> [--all] [--count K] [--time SEC] [--quiet]
// =============================================================================
#include <bits/stdc++.h>
using namespace std;

static int N, M;                        // M = m = N(N-1);  sums live in [0,M-1]
static int A[64], B[64], na, nb;
static vector<int> cover;               // multiplicity of each sum value
static int excess = 0, uncov = 0;
static long long nodes = 0;
static long long want = 1, found = 0;
static bool quiet = false, stop_ = false, timedOut = false;
static double tlimit = 1e18;
static chrono::steady_clock::time_point t0;

// ---------------- stage 2: excess pairs must form a perfect matching --------
static int mateA[64], mateB[64];
struct Grp { int val; vector<pair<int,int> > pairs; int need; };
static vector<Grp> grps;

static bool matchDfs(size_t gi);

static bool pickFrom(size_t gi, int start, int cnt) {
    Grp &g = grps[gi];
    if (cnt == g.need) return matchDfs(gi + 1);
    int P = (int)g.pairs.size();
    for (int p = start; p < P; ++p) {
        int i = g.pairs[p].first, j = g.pairs[p].second;
        if (mateA[i] >= 0 || mateB[j] >= 0) continue;
        mateA[i] = j; mateB[j] = i;
        if (pickFrom(gi, p + 1, cnt + 1)) return true;
        mateA[i] = -1; mateB[j] = -1;
    }
    return false;
}

static bool matchDfs(size_t gi) {
    if (gi == grps.size()) return true;
    return pickFrom(gi, 0, 0);
}

static bool buildMatching() {
    vector<vector<pair<int,int> > > byVal(M);
    for (int i = 0; i < N; ++i)
        for (int j = 0; j < N; ++j)
            byVal[A[i] + B[j]].push_back(make_pair(i, j));
    grps.clear();
    for (int v = 0; v < M; ++v)
        if ((int)byVal[v].size() > 1) {
            Grp g; g.val = v; g.pairs = byVal[v]; g.need = (int)byVal[v].size() - 1;
            grps.push_back(g);
        }
    sort(grps.begin(), grps.end(),
         [](const Grp &x, const Grp &y) { return x.pairs.size() < y.pairs.size(); });
    for (int i = 0; i < N; ++i) { mateA[i] = -1; mateB[i] = -1; }
    return matchDfs(0);
}

// ---------------- independent verification ----------------------------------
static bool verifyLabels(const vector<int> &X, const vector<int> &Y) {
    set<int> all(X.begin(), X.end());
    all.insert(Y.begin(), Y.end());
    if ((int)all.size() != 2 * N) return false;
    if (*all.begin() < 0 || *all.rbegin() > M) return false;
    vector<char> seen(M + 1, 0);
    int cnt = 0;
    for (int i = 0; i < N; ++i)
        for (int j = 0; j < N; ++j)
            if (i != j) {
                int d = abs(X[i] - Y[j]);
                if (d < 1 || d > M || seen[d]) return false;
                seen[d] = 1; ++cnt;
            }
    return cnt == M;
}

static void emit() {
    if (!buildMatching()) return;          // sets are fine but no valid matching
    vector<int> aa(N), bb(N);
    for (int i = 0; i < N; ++i) { aa[i] = A[i]; bb[i] = B[mateA[i]]; }
    int c = *max_element(bb.begin(), bb.end());
    vector<int> X(N), Y(N);
    for (int i = 0; i < N; ++i) { X[i] = c + 1 + aa[i]; Y[i] = c - bb[i]; }
    if (!verifyLabels(X, Y)) { fprintf(stderr, "INTERNAL: verification failed\n"); exit(9); }
    ++found;
    if (quiet) return;
    int n = N - 1;
    printf("--- n = %d  (N = %d, m = %d)  solution %lld  [VERIFIED] ---\n", n, N, M, found);
    printf("  a = ["); for (int i = 0; i < N; ++i) printf("%s%d", i ? "," : "", A[i]); printf("]\n");
    printf("  b = ["); for (int i = 0; i < N; ++i) printf("%s%d", i ? "," : "", B[i]); printf("]   (sorted sets)\n");
    printf("  X = ["); for (int i = 0; i < N; ++i) printf("%s%d", i ? "," : "", X[i]); printf("]\n");
    printf("  Y = ["); for (int i = 0; i < N; ++i) printf("%s%d", i ? "," : "", Y[i]); printf("]\n");
    printf("  legacy:  A = %d\n           u = [", X[0]);
    for (int i = 1; i < N; ++i) printf("%s%d", i > 1 ? "," : "", Y[i]);
    printf("]\n           v = [");
    for (int i = 1; i < N; ++i) printf("%s%d", i > 1 ? "," : "", X[i]);
    printf("]\n           B = %d\n", Y[0]);
    fflush(stdout);
}

static int smallestUncovered(int from) { while (from < M && cover[from]) ++from; return from; }

static void dfs(int f, int sFrom) {
    if (stop_) return;
    if ((++nodes & 0xFFFF) == 0 &&
        chrono::duration<double>(chrono::steady_clock::now() - t0).count() > tlimit) {
        stop_ = true; timedOut = true; return;
    }
    int s = smallestUncovered(sFrom);
    if (na == N && nb == N) {
        if (s == M && excess == N) { emit(); if (found >= want) stop_ = true; }
        return;
    }
    if (s < f) return;                                    // s could never be covered
    int remPairs = N * N - na * nb;
    if (uncov > remPairs - (N - excess)) return;          // capacity bound
    if (excess > N) return;

    int hi = (s == M ? M - 1 : s);
    for (int tag = 0; tag < 2; ++tag) {
        int *self = tag ? B : A;
        int cnt = tag ? nb : na;
        const int *oth = tag ? A : B;
        int ocnt = tag ? na : nb;
        if (cnt == N) continue;
        int lo = max(f, cnt ? self[cnt - 1] + 1 : 0);
        int omax = ocnt ? oth[ocnt - 1] : 0;
        for (int v = lo; v <= hi; ++v) {
            if (v + omax > M - 1) break;                  // all sums must be <= m-1
            int de = 0;
            for (int t = 0; t < ocnt; ++t) { if (cover[v + oth[t]]++) ++de; else --uncov; }
            excess += de; self[cnt] = v;
            if (tag) ++nb; else ++na;
            if (excess <= N) dfs(v, sFrom);
            if (tag) --nb; else --na;
            excess -= de;
            for (int t = 0; t < ocnt; ++t) if (--cover[v + oth[t]] == 0) ++uncov;
            if (stop_) return;
        }
    }
}

int main(int argc, char **argv) {
    if (argc < 2) { fprintf(stderr, "usage: %s <n> [--all] [--count K] [--time SEC] [--quiet]\n", argv[0]); return 1; }
    int n = atoi(argv[1]);
    for (int i = 2; i < argc; ++i) {
        string s = argv[i];
        if (s == "--all") want = LLONG_MAX;
        else if (s == "--count") want = atoll(argv[++i]);
        else if (s == "--time") tlimit = atof(argv[++i]);
        else if (s == "--quiet") quiet = true;
    }
    N = n + 1; M = N * (N - 1);
    long long num = (long long)N * ((long long)N * N - N - 1);
    if (num % 2) {
        printf("n = %2d  (N = %2d): no SEPARATED labeling can exist (identity S1 needs N even).\n", n, N);
        return 3;
    }
    cover.assign(M + 2, 0);
    t0 = chrono::steady_clock::now();
    A[0] = 0; na = 1; B[0] = 0; nb = 1; cover[0] = 1; uncov = M - 1;
    dfs(0, 0);
    double secs = chrono::duration<double>(chrono::steady_clock::now() - t0).count();
    printf("n = %2d  (N = %2d, m = %3d) : %lld separated labeling%s%s  [%lld nodes, %.2fs]\n",
           n, N, M, found, found == 1 ? "" : "s",
           timedOut ? "  (TIMED OUT)" : (want == LLONG_MAX ? "  (exhaustive)" : ""), nodes, secs);
    return found ? 0 : 2;
}
