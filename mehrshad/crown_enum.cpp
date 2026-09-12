// =============================================================================
//  crown_enum.cpp  —  exhaustive enumeration of graceful labelings of
//                     the crown graph  Cr(N) = K_{N,N} - I
//
//  Cr(N) is exactly the "Ala" graph of this project with n = N-1:
//        A , u_0..u_{n-1} , v_0..v_{n-1} , B      (n-regular, 2n+2 vertices)
//     == K_{n+1,n+1} minus a perfect matching     (see ANALYSIS.md §1)
//
//  Correspondence (index 0 of the crown = the pair (A,B)):
//        x_0 = A , y_0 = B ,  x_{i+1} = v_i , y_{i+1} = u_i     (0<=i<n)
//
//  m = |E| = N(N-1) = n^2+n.
//
//  Canonical form (one representative per Aut(Cr(N)) = S_N x Z_2 orbit):
//        x_0 = 0 ,  y_1 = m ,  x_2 < x_3 < ... < x_{N-1}
//  which in the legacy naming is exactly  A = 0, u_0 = m, v_1 < ... < v_{n-1}.
//
//  build: g++ -O3 -march=native -std=c++20 -static crown_enum.cpp -o crown_enum
//  run  : ./crown_enum <n> [--quiet] [--first] [--out DIR]
//         (argument is the legacy n; internally N = n+1)
// =============================================================================
#include <bits/stdc++.h>
using namespace std;

static int N, M;                 // N = n+1 ,  M = m = N(N-1)
static int X[64], Y[64];         // vertex labels, -1 = unassigned
static vector<char> usedL, usedD;

static long long solCount = 0, nodes = 0;
static bool quietMode = false, firstOnly = false, stopNow = false;
static FILE *fout = nullptr;

// ---- assignment order ------------------------------------------------------
// (X,0) (Y,1) (X,2) (Y,2) (X,3) (Y,3) ... (X,N-1) (Y,N-1) (X,1) (Y,0)
// every step after the second adds ~k edges  =>  dense early pruning
struct Slot { int part, idx; };  // part 0 = X, 1 = Y
static vector<Slot> order;

// ---- low/high counting prune ----------------------------------------------
static int KMAX;
static int lowCnt[512], highCnt[512];

static inline void bumpCounters(int v, int s) {
    for (int K = v + 1; K <= KMAX; ++K) lowCnt[K] += s;
    for (int K = M - v + 1; K <= KMAX; ++K) highCnt[K] += s;
}

// need  L*H >= K  where L = #final labels <= K-1, H = #final labels >= M-K+1
static inline bool prune(int remaining) {
    for (int K = 1; K <= KMAX; ++K) {
        long long L = lowCnt[K], H = highCnt[K], T = L + H + remaining;
        long long a = T / 2;
        if (a < L) a = L;
        if (a > L + remaining) a = L + remaining;
        long long best = a * (T - a);
        long long a2 = a + 1;
        if (a2 <= L + remaining) best = max(best, a2 * (T - a2));
        if (best < K) return true;      // infeasible
    }
    return false;
}

// ---------------------------------------------------------------------------
static void report() {
    ++solCount;
    if (!fout) return;
    int n = N - 1;
    fprintf(fout, "-------------------- answer %lld --------------------\n", solCount);
    fprintf(fout, "A  = %d\n u:", X[0]);
    for (int i = 0; i < n; ++i) fprintf(fout, " %d", Y[i + 1]);
    fprintf(fout, "\n v:");
    for (int i = 0; i < n; ++i) fprintf(fout, " %d", X[i + 1]);
    fprintf(fout, "\nB  = %d\n", Y[0]);
}

static void dfs(size_t step) {
    if (stopNow) return;
    ++nodes;
    if (step == order.size()) { report(); if (firstOnly) stopNow = true; return; }

    int part = order[step].part, idx = order[step].idx;
    int *self  = part ? Y : X;
    const int *other = part ? X : Y;

    // canonical: x_2 < x_3 < ... < x_{N-1}
    int lo = 0;
    if (part == 0 && idx >= 3) lo = X[idx - 1] + 1;

    int remaining = (int)(order.size() - step) - 1;
    int addBuf[64];

    for (int lab = lo; lab <= M; ++lab) {
        if (usedL[lab]) continue;
        int cnt = 0; bool ok = true;
        for (int j = 0; j < N; ++j) {
            if (j == idx) continue;                 // the missing matching edge
            int o = other[j];
            if (o < 0) continue;                    // not placed yet
            int d = lab > o ? lab - o : o - lab;
            if (usedD[d]) { ok = false; break; }
            usedD[d] = 1; addBuf[cnt++] = d;
        }
        if (ok) {
            self[idx] = lab; usedL[lab] = 1; bumpCounters(lab, +1);
            if (!prune(remaining)) dfs(step + 1);
            bumpCounters(lab, -1); usedL[lab] = 0; self[idx] = -1;
            if (stopNow) { for (int t = 0; t < cnt; ++t) usedD[addBuf[t]] = 0; return; }
        }
        for (int t = 0; t < cnt; ++t) usedD[addBuf[t]] = 0;
    }
}

int main(int argc, char **argv) {
    if (argc < 2) { fprintf(stderr, "usage: %s <n> [--quiet] [--first] [--out DIR]\n", argv[0]); return 1; }
    int n = atoi(argv[1]);
    string dir = "out";
    for (int i = 2; i < argc; ++i) {
        string a = argv[i];
        if (a == "--quiet") quietMode = true;
        else if (a == "--first") firstOnly = true;
        else if (a == "--out" && i + 1 < argc) dir = argv[++i];
    }
    if (n < 2) { fprintf(stderr, "need n >= 2\n"); return 1; }
    N = n + 1; M = N * (N - 1);
    KMAX = min(M / 2, 6 * N);

    usedL.assign(M + 1, 0); usedD.assign(M + 1, 0);
    for (int i = 0; i < N; ++i) X[i] = Y[i] = -1;

    order.clear();
    order.push_back({0, 0});
    order.push_back({1, 1});
    for (int k = 2; k < N; ++k) { order.push_back({0, k}); order.push_back({1, k}); }
    order.push_back({0, 1});
    order.push_back({1, 0});

    if (!quietMode) {
        string path = dir + "/" + to_string(n) + ".txt";
        fout = fopen(path.c_str(), "w");
        if (!fout) { fprintf(stderr, "cannot open %s\n", path.c_str()); return 1; }
        fprintf(fout, "All graceful labelings of the crown-core Ala graph, n = %d  (m = %d edges)\n", n, M);
        fprintf(fout, "equivalently the crown graph K_{%d,%d} - I\n", N, N);
        fprintf(fout, "canonical form: A=0, u_0=m, v_1<...<v_{n-1}\n\n");
    }

    auto t0 = chrono::steady_clock::now();
    // anchors: X[0] = 0, Y[1] = M  (the edge realising difference m)
    X[0] = 0; usedL[0] = 1; bumpCounters(0, +1);
    Y[1] = M; usedL[M] = 1; bumpCounters(M, +1); usedD[M] = 1;
    dfs(2);
    auto t1 = chrono::steady_clock::now();
    double secs = chrono::duration<double>(t1 - t0).count();

    if (fout) fclose(fout);
    printf("n = %2d  (N = %2d, m = %3d) : %lld graceful labelings   [%lld nodes, %.3fs]\n",
           n, N, M, solCount, nodes, secs);
    return 0;
}
