// =============================================================================
//  crown_find.cpp  —  fast search for ONE graceful labeling of the crown graph
//                     Cr(N) = K_{N,N} - I   (= the project's Ala graph, n=N-1)
//
//  Randomised-restart backtracking with
//     * dense assignment order (each new vertex closes ~k edges at once),
//     * incremental duplicate-difference pruning,
//     * the "top-K difference" counting bound  L_K * H_K >= K,
//     * random value ordering + node budget + restarts.
//
//  build: g++ -O3 -march=native -std=c++20 -static crown_find.cpp -o crown_find
//  run  : ./crown_find <n> [--seed S] [--budget NODES] [--tries T] [--time SEC]
//                          [--sorted] [--json FILE]
// =============================================================================
#include <bits/stdc++.h>
using namespace std;

static int N, M;
static int X[128], Y[128];
static vector<char> usedL, usedD;
static long long nodes = 0, budget = 0;
static bool sortedCanon = false, done = false;
static mt19937_64 rng;

struct Slot { int part, idx; };
static vector<Slot> order;

static int KMAX;
static int lowCnt[2048], highCnt[2048];

static inline void bump(int v, int s) {
    for (int K = v + 1; K <= KMAX; ++K) lowCnt[K] += s;
    for (int K = M - v + 1; K <= KMAX; ++K) highCnt[K] += s;
}
static inline bool prune(int rem) {
    for (int K = 1; K <= KMAX; ++K) {
        long long L = lowCnt[K], H = highCnt[K], T = L + H + rem;
        long long a = T / 2; if (a < L) a = L; if (a > L + rem) a = L + rem;
        long long best = a * (T - a), a2 = a + 1;
        if (a2 <= L + rem) best = max(best, a2 * (T - a2));
        if (best < K) return true;
    }
    return false;
}

static vector<int> cand;                  // scratch, reused per depth
static bool dfs(size_t step) {
    if (done) return true;
    if (++nodes > budget) return false;
    if (step == order.size()) { done = true; return true; }

    int part = order[step].part, idx = order[step].idx;
    int *self = part ? Y : X;
    const int *other = part ? X : Y;
    int lo = (sortedCanon && part == 0 && idx >= 3) ? X[idx - 1] + 1 : 0;
    int rem = (int)(order.size() - step) - 1;

    static thread_local vector<int> buf;
    buf.clear();
    for (int lab = lo; lab <= M; ++lab) if (!usedL[lab]) buf.push_back(lab);
    if (!sortedCanon) shuffle(buf.begin(), buf.end(), rng);
    else {  // keep order legal but jitter the starting region
        // sorted-canonical needs increasing x's; randomise by a random rotation of blocks
    }

    int add[128];
    for (int lab : buf) {
        int cnt = 0; bool ok = true;
        for (int j = 0; j < N; ++j) {
            if (j == idx) continue;
            int o = other[j]; if (o < 0) continue;
            int d = lab > o ? lab - o : o - lab;
            if (usedD[d]) { ok = false; break; }
            usedD[d] = 1; add[cnt++] = d;
        }
        if (ok) {
            self[idx] = lab; usedL[lab] = 1; bump(lab, +1);
            if (!prune(rem) && dfs(step + 1)) { for (int t=0;t<cnt;++t) usedD[add[t]]=0; return true; }
            bump(lab, -1); usedL[lab] = 0; self[idx] = -1;
            if (nodes > budget) { for (int t=0;t<cnt;++t) usedD[add[t]]=0; return false; }
        }
        for (int t = 0; t < cnt; ++t) usedD[add[t]] = 0;
    }
    return false;
}

static bool verify() {
    int n = N - 1;
    vector<int> lab; for (int i=0;i<N;++i){lab.push_back(X[i]);lab.push_back(Y[i]);}
    sort(lab.begin(), lab.end());
    for (size_t i=1;i<lab.size();++i) if (lab[i]==lab[i-1]) return false;
    if (lab.front()<0 || lab.back()>M) return false;
    vector<char> seen(M+1,0); int cnt=0;
    for (int i=0;i<N;++i) for (int j=0;j<N;++j) if (i!=j) {
        int d = abs(X[i]-Y[j]); if (d<1||d>M||seen[d]) return false; seen[d]=1; ++cnt;
    }
    (void)n; return cnt == M;
}

int main(int argc, char **argv) {
    if (argc < 2) { fprintf(stderr,"usage: %s <n> [--seed S] [--budget N] [--tries T] [--time SEC] [--sorted] [--json F]\n",argv[0]); return 1; }
    int n = atoi(argv[1]);
    uint64_t seed = 12345; long long bud = 20000000; int tries = 1000000; double tlim = 60.0;
    string jsonf;
    for (int i=2;i<argc;++i){ string a=argv[i];
        if (a=="--seed") seed = strtoull(argv[++i],0,10);
        else if (a=="--budget") bud = atoll(argv[++i]);
        else if (a=="--tries") tries = atoi(argv[++i]);
        else if (a=="--time") tlim = atof(argv[++i]);
        else if (a=="--sorted") sortedCanon = true;
        else if (a=="--json") jsonf = argv[++i];
    }
    N = n+1; M = N*(N-1); KMAX = min(M/2, 6*N);
    usedL.assign(M+1,0); usedD.assign(M+1,0);

    order.clear(); order.push_back({0,0}); order.push_back({1,1});
    for (int k=2;k<N;++k){ order.push_back({0,k}); order.push_back({1,k}); }
    order.push_back({0,1}); order.push_back({1,0});

    auto t0 = chrono::steady_clock::now();
    long long total = 0;
    for (int t = 0; t < tries && !done; ++t) {
        rng.seed(seed + 0x9E3779B97F4A7C15ULL * (uint64_t)t);
        for (int i=0;i<N;++i) X[i]=Y[i]=-1;
        fill(usedL.begin(), usedL.end(), 0);
        fill(usedD.begin(), usedD.end(), 0);
        memset(lowCnt,0,sizeof lowCnt); memset(highCnt,0,sizeof highCnt);
        nodes = 0; budget = bud;
        X[0]=0; usedL[0]=1; bump(0,+1);
        Y[1]=M; usedL[M]=1; bump(M,+1); usedD[M]=1;
        dfs(2);
        total += nodes;
        if (chrono::duration<double>(chrono::steady_clock::now()-t0).count() > tlim) break;
    }
    double secs = chrono::duration<double>(chrono::steady_clock::now()-t0).count();

    if (done && verify()) {
        printf("n = %d  (N = %d, m = %d)  GRACEFUL  [%lld nodes, %.2fs]\n", n, N, M, total, secs);
        printf("A  = %d\n u:", X[0]);
        for (int i=0;i<n;++i) printf(" %d", Y[i+1]);
        printf("\n v:");
        for (int i=0;i<n;++i) printf(" %d", X[i+1]);
        printf("\nB  = %d\n", Y[0]);
        printf("crown form  X = ["); for(int i=0;i<N;++i) printf("%s%d", i?", ":"", X[i]);
        printf("]\ncrown form  Y = ["); for(int i=0;i<N;++i) printf("%s%d", i?", ":"", Y[i]); printf("]\n");
        if (!jsonf.empty()) {
            FILE*f=fopen(jsonf.c_str(),"w");
            fprintf(f,"{\"n\":%d,\"N\":%d,\"m\":%d,\"X\":[",n,N,M);
            for(int i=0;i<N;++i) fprintf(f,"%s%d",i?",":"",X[i]);
            fprintf(f,"],\"Y\":[");
            for(int i=0;i<N;++i) fprintf(f,"%s%d",i?",":"",Y[i]);
            fprintf(f,"]}\n"); fclose(f);
        }
        return 0;
    }
    printf("n = %d  (N = %d, m = %d)  no labeling found  [%lld nodes, %.2fs]\n", n, N, M, total, secs);
    return 2;
}
