// =============================================================================
//  crown_sep.cpp  —  exhaustive search for SEPARATED ("alpha-like") graceful
//                    labelings of the crown graph Cr(N) = K_{N,N} - I  (n = N-1)
//
//  A labeling is *separated* when one side lies entirely above the other,
//  max Y < min X.  Setting  c = max Y,  a_i = x_i-(c+1),  b_j = c-y_j  gives
//      x_i - y_j = a_i + b_j + 1
//  so gracefulness  <=>   { a_i + b_j : i != j } = { 0,1,...,m-1 },  m = N(N-1),
//  i.e. the m cross sums are DISTINCT and <= m-1.
//
//  Exact structural facts used as pruning oracles (all proved in ANALYSIS.md):
//     (S1)  sum(a) + sum(b) = N(N^2-N-1)/2        => N must be EVEN
//     (S2)  max(a) + max(b) = m-1, attained at DIFFERENT indices
//           (hence min Y = 0, max X = m: the labels span the whole range)
//     (S3)  #{i: a_i<K} * #{j: b_j<K} >= K   for every K   (sums must cover [0,K))
//  Canonical form (complete for Aut = S_N x Z_2):
//     a_0 = 0,  b_1 = 0,  a_2 < a_3 < ... < a_{N-1}
//
//  build: g++ -O3 -march=native -std=c++20 -static crown_sep.cpp -o crown_sep
//  run  : ./crown_sep <n> [--all] [--quiet] [--time SEC]
// =============================================================================
#include <bits/stdc++.h>
using namespace std;

static int N, M, KMAX;
static long long TSUM;
static int A[128], B[128];
static vector<char> usedS;
static long long nodes = 0, found = 0;
static bool allMode = false, quiet = false, stop_ = false, timedOut = false;
static double tlimit = 1e18;
static chrono::steady_clock::time_point t0;
static int cntA[4096], cntB[4096];      // cntA[K] = #assigned a <= K-1

struct Slot { int part, idx; };
static vector<Slot> order;

static inline void bump(int part, int v, int s) {
    int *c = part ? cntB : cntA;
    for (int K = v + 1; K <= KMAX; ++K) c[K] += s;
}
static inline bool lowPrune(int remA, int remB) {
    for (int K = 1; K <= KMAX; ++K) {
        long long best = (long long)(cntA[K] + remA) * (cntB[K] + remB);
        if (best < K) return true;
    }
    return false;
}

static void emit() {
    ++found;
    if (quiet) return;
    int maxa = 0, maxb = 0;
    for (int i = 0; i < N; ++i) { maxa = max(maxa, A[i]); maxb = max(maxb, B[i]); }
    int c = maxb;
    printf("  n=%d  X = [", N-1);
    for (int i = 0; i < N; ++i) printf("%s%d", i?", ":"", c+1+A[i]);
    printf("]\n        Y = [");
    for (int j = 0; j < N; ++j) printf("%s%d", j?", ":"", c-B[j]);
    printf("]\n        a = [");
    for (int i = 0; i < N; ++i) printf("%s%d", i?", ":"", A[i]);
    printf("]   b = [");
    for (int j = 0; j < N; ++j) printf("%s%d", j?", ":"", B[j]);
    printf("]\n");
}

static void dfs(size_t step, long long partial, int maxa, int maxb) {
    if (stop_) return;
    if ((++nodes & 0x3FFFF) == 0 &&
        chrono::duration<double>(chrono::steady_clock::now()-t0).count() > tlimit) { stop_ = timedOut = true; return; }
    if (step == order.size()) {
        if (partial == TSUM && maxa + maxb == M-1) { emit(); if (!allMode) stop_ = true; }
        return;
    }
    int part = order[step].part, idx = order[step].idx;
    int *self = part ? B : A;
    const int *oth = part ? A : B;

    int remA = 0, remB = 0;
    for (size_t s = step+1; s < order.size(); ++s) (order[s].part ? remB : remA)++;
    int rem = remA + remB;
    long long lo_rest = (long long)rem*(rem-1)/2;
    long long hi_rest = 0; for (int t = 0; t < rem; ++t) hi_rest += (M-1-t);

    int lo = (part == 0 && idx >= 3) ? A[idx-1] + 1 : 0;
    int hi = M-1 - (part ? maxa : maxb);          // (S2): max a + max b <= m-1

    int add[128];
    for (int lab = lo; lab <= hi; ++lab) {
        if (partial + lab + lo_rest > TSUM) break;
        if (partial + lab + hi_rest < TSUM) continue;
        int cnt = 0; bool ok = true;
        for (int j = 0; j < N; ++j) {
            if (j == idx) continue;
            int o = oth[j]; if (o < 0) continue;
            int s = lab + o;
            if (s > M-1 || usedS[s]) { ok = false; break; }
            usedS[s] = 1; add[cnt++] = s;
        }
        if (ok) {
            self[idx] = lab; bump(part, lab, +1);
            int na = part ? maxa : max(maxa, lab), nb = part ? max(maxb, lab) : maxb;
            if (!lowPrune(remA, remB)) dfs(step+1, partial + lab, na, nb);
            bump(part, lab, -1); self[idx] = -1;
        }
        for (int t = 0; t < cnt; ++t) usedS[add[t]] = 0;
        if (stop_) return;
    }
}

int main(int argc, char **argv) {
    if (argc < 2) { fprintf(stderr,"usage: %s <n> [--all] [--quiet] [--time SEC]\n", argv[0]); return 1; }
    int n = atoi(argv[1]);
    for (int i = 2; i < argc; ++i) { string s = argv[i];
        if (s=="--all") allMode = true; else if (s=="--quiet") quiet = true;
        else if (s=="--time") tlimit = atof(argv[++i]); }
    N = n+1; M = N*(N-1);
    long long num = (long long)N*((long long)N*N - N - 1);
    if (num % 2) { printf("n = %2d  (N = %2d): NO separated labeling exists "
                          "(sum identity S1 forces N even).\n", n, N); return 3; }
    TSUM = num/2; KMAX = min(M, 6*N);
    usedS.assign(M+1, 0);
    memset(cntA,0,sizeof cntA); memset(cntB,0,sizeof cntB);
    for (int i = 0; i < N; ++i) A[i] = B[i] = -1;
    order.clear(); order.push_back({0,0}); order.push_back({1,1});
    for (int k = 2; k < N; ++k) { order.push_back({0,k}); order.push_back({1,k}); }
    order.push_back({0,1}); order.push_back({1,0});

    t0 = chrono::steady_clock::now();
    A[0] = 0; bump(0,0,+1); B[1] = 0; bump(1,0,+1); usedS[0] = 1;
    dfs(2, 0, 0, 0);
    double secs = chrono::duration<double>(chrono::steady_clock::now()-t0).count();
    printf("n = %2d  (N = %2d, m = %3d, S1 = %lld) : %lld separated labeling%s%s  [%lld nodes, %.2fs]\n",
           n, N, M, TSUM, found, found==1?"":"s", timedOut?"  (TIMED OUT - not exhaustive)":"  (exhaustive)",
           nodes, secs);
    return found ? 0 : 2;
}
