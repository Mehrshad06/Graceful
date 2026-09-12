// =============================================================================
//  crown_wave.cpp  --  general solver for graceful labelings of the crown graph
//                      Cr(N) = K_{N,N} - I     (= this project's Ala graph, n=N-1)
//
//  IDEA ("wavefront" / outside-in).  Decide the status of the labels from both
//  ends of [0,m] towards the middle:  at step t the labels of
//        [0,t]  and  [m-t,m]
//  are decided (each is either UNUSED, in class X, or in class Y).  Every label
//  still undecided lies in (t, m-t), so every difference  d >= m-t  is already
//  completely determined.  Hence we may demand, at every single step,
//
//        every d in {m-t, ..., m} is realised by >= 1 opposite-class pair
//
//  which prunes the tree extremely hard, and
//
//        (total pair multiplicity excess) <= N ,
//
//  because the N pairs x_i y_i that are NOT edges of the crown are exactly the
//  N "excess" pairs.  Which pairs those are is decided at the very end by a
//  small perfect-matching backtrack (stage 2), exactly as in crown_sumset.cpp.
//
//  WLOG (Aut = S_N x Z_2, plus the complementation z -> m-z):
//        label 0 is used and lies in X ,  label m is used and lies in Y.
//  (0 and m must be adjacent, so they are in opposite classes.)
//
//  build: g++ -O3 -march=native -std=c++20 -static crown_wave.cpp -o crown_wave
//  run  : ./crown_wave <n> [--all] [--count K] [--time SEC] [--quiet]
// =============================================================================
#include <bits/stdc++.h>
using namespace std;

static int N, M;
static vector<signed char> tag;         // -1 unused, 0 = X, 1 = Y ; index = label
static vector<int> cntD;                // multiplicity of each difference
static vector<int> Xs, Ys;              // labels currently in each class
static int excess = 0;
// ---- HEURISTIC restriction (see conjectures.py) -----------------------------
// Every one of the 310 known graceful labelings has interleaving depth <= 2 and
// satisfies  #(X-labels above tau) + #(Y-labels at or below tau) <= 4  for
// tau = m/2.  --cross D restricts the search to that subfamily.  This is NOT
// sound: with --cross the search can find labelings faster but a result of 0
// proves nothing.
static int crossCnt = 0, crossMax = INT_MAX, tau = -1;
// --mid K : at most K used labels strictly inside the middle half (m/4, 3m/4).
// Observed maxima among all 310 known labelings: n=3:4, n=4:4, n=5:6, n=7:6, n=8:5.
static int midCnt = 0, midMax = INT_MAX;
static inline bool inMid(int lab) { return 4*lab > M && 4*lab < 3*M; }
static long long nodes = 0, want = 1, found = 0, totalNodes = 0;
static bool quiet = false, stop_ = false, timedOut = false;
static double tlimit = 1e18;
static chrono::steady_clock::time_point t0;
static bool randMode = false, firstUsed = false, useSym = true, countAll = false;
static long long matchCount = 0;
static FILE *fout = nullptr;
static int allMatch = 0;
// ---- work splitting for embarrassingly-parallel exhaustive runs -------------
static int splitDepth = 0, splitR = 0, splitM = 1;
static long long splitCounter = 0;
static double bias = 0.75;
static int ordA[3] = {-1,0,1}, ordB[3] = {-1,0,1};
static long long budget = LLONG_MAX;
static mt19937_64 rng;

// ---------------- stage 2: the N excess pairs must be a perfect matching -----
static vector<int> mateX, mateY;
struct Grp { vector<pair<int,int> > pairs; int need; };
static vector<Grp> grps;
static bool matchDfs(size_t gi);
static bool pickFrom(size_t gi, int start, int cnt) {
    Grp &g = grps[gi];
    if (cnt == g.need) return matchDfs(gi + 1);
    int P = (int)g.pairs.size();
    for (int p = start; p < P; ++p) {
        int i = g.pairs[p].first, j = g.pairs[p].second;
        if (mateX[i] >= 0 || mateY[j] >= 0) continue;
        mateX[i] = j; mateY[j] = i;
        if (pickFrom(gi, p + 1, cnt + 1)) return true;
        mateX[i] = -1; mateY[j] = -1;
    }
    return false;
}
static void writeSol();
static bool matchDfs(size_t gi) {
    if (gi == grps.size()) {
        ++matchCount;
        if (fout) writeSol();
        return !(countAll || fout);
    }
    return pickFrom(gi, 0, 0);
}

static vector<int> Xs_, Ys_;
static bool buildMatching() {
    matchCount = 0;
    vector<vector<pair<int,int> > > byD(M + 1);
    for (int i = 0; i < N; ++i)
        for (int j = 0; j < N; ++j)
            byD[abs(Xs[i] - Ys[j])].push_back(make_pair(i, j));
    grps.clear();
    for (int d = 1; d <= M; ++d)
        if ((int)byD[d].size() > 1) { Grp g; g.pairs = byD[d]; g.need = (int)byD[d].size() - 1; grps.push_back(g); }
    sort(grps.begin(), grps.end(), [](const Grp &a, const Grp &b) { return a.pairs.size() < b.pairs.size(); });
    mateX.assign(N, -1); mateY.assign(N, -1);
    return matchDfs(0);
}

static bool verifyLabels(const vector<int> &X, const vector<int> &Y);
static void writeSol() {
    vector<int> X(N), Y(N);
    for (int i = 0; i < N; ++i) { X[i] = Xs[i]; Y[i] = Ys[mateX[i]]; }
    if (!verifyLabels(X, Y)) { fprintf(stderr, "INTERNAL: verify failed while writing\n"); exit(9); }
    // put into the canonical form  A = 0, u_0 = m, v_1 < ... < v_{n-1}
    // (i.e. crown index 0 carries label 0 in X, index 1 carries label m in Y,
    //  and indices 2..N-1 are sorted by their X label)
    {
        int i0 = 0, j0 = 1;
        for (int i = 0; i < N; ++i) { if (X[i] == 0) i0 = i; if (Y[i] == M) j0 = i; }
        swap(X[0], X[i0]); swap(Y[0], Y[i0]);
        if (j0 == 0) j0 = i0;
        swap(X[1], X[j0]); swap(Y[1], Y[j0]);
        vector<int> idx(N - 2);
        for (int k = 0; k < N - 2; ++k) idx[k] = k + 2;
        sort(idx.begin(), idx.end(), [&](int a, int b) { return X[a] < X[b]; });
        vector<int> nX(X), nY(Y);
        for (int k = 0; k < N - 2; ++k) { nX[k + 2] = X[idx[k]]; nY[k + 2] = Y[idx[k]]; }
        X = nX; Y = nY;
    }
    ++found;
    fprintf(fout, "-------------------- answer %lld --------------------\n", found);
    fprintf(fout, "A  = %d\n u:", X[0]);
    for (int i = 1; i < N; ++i) fprintf(fout, " %d", Y[i]);
    fprintf(fout, "\n v:");
    for (int i = 1; i < N; ++i) fprintf(fout, " %d", X[i]);
    fprintf(fout, "\nB  = %d\n", Y[0]);
}

static bool verifyLabels(const vector<int> &X, const vector<int> &Y) {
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
    if (fout) { buildMatching(); return; }
    bool got = buildMatching();
    if (countAll) {                     // count every graceful labeling of this
        found += matchCount;            // label-set/class configuration
        return;
    }
    if (!got) return;
    vector<int> X(N), Y(N);
    for (int i = 0; i < N; ++i) { X[i] = Xs[i]; Y[i] = Ys[mateX[i]]; }
    if (!verifyLabels(X, Y)) { fprintf(stderr, "INTERNAL: verification failed\n"); exit(9); }
    ++found;
    if (quiet) return;
    int n = N - 1;
    printf("--- n = %d  (N = %d, m = %d)  solution %lld  [VERIFIED] ---\n", n, N, M, found);
    printf("  X = ["); for (int i = 0; i < N; ++i) printf("%s%d", i ? "," : "", X[i]); printf("]\n");
    printf("  Y = ["); for (int i = 0; i < N; ++i) printf("%s%d", i ? "," : "", Y[i]); printf("]\n");
    printf("  legacy:  A = %d\n           u = [", X[0]);
    for (int i = 1; i < N; ++i) printf("%s%d", i > 1 ? "," : "", Y[i]);
    printf("]\n           v = [");
    for (int i = 1; i < N; ++i) printf("%s%d", i > 1 ? "," : "", X[i]);
    printf("]\n           B = %d\n", Y[0]);
    fflush(stdout);
}

// add / remove a decided label -----------------------------------------------
static int addLabel(int lab, int cls) {
    tag[lab] = (signed char)cls;
    if ((cls == 0 && lab > tau) || (cls == 1 && lab <= tau)) ++crossCnt;
    if (inMid(lab)) ++midCnt;
    vector<int> &own = cls ? Ys : Xs;
    const vector<int> &oth = cls ? Xs : Ys;
    int de = 0;
    for (size_t k = 0; k < oth.size(); ++k) { int d = abs(lab - oth[k]); if (cntD[d]++) ++de; }
    own.push_back(lab);
    excess += de;
    return de;
}
static void delLabel(int lab, int cls, int de) {
    if ((cls == 0 && lab > tau) || (cls == 1 && lab <= tau)) --crossCnt;
    if (inMid(lab)) --midCnt;
    vector<int> &own = cls ? Ys : Xs;
    own.pop_back();
    const vector<int> &oth = cls ? Xs : Ys;
    for (size_t k = 0; k < oth.size(); ++k) --cntD[abs(lab - oth[k])];
    excess -= de;
    tag[lab] = -1;
}

static void search(int t);

// after deciding labels [0,t] and [m-t,m]: all d >= m-t must be covered
static inline bool topCovered(int t) { return cntD[M - t] != 0; }

static void step(int t, int lab1, int lab2, int c1);   // fwd decl

static void search(int t) {
    if (stop_) return;
    if (++nodes > budget) { stop_ = timedOut = true; return; }
    if ((nodes & 0xFFFF) == 0 &&
        chrono::duration<double>(chrono::steady_clock::now() - t0).count() > tlimit) { stop_ = timedOut = true; return; }

    if (splitM > 1 && t == splitDepth) {
        if ((splitCounter++ % splitM) != splitR) return;
    }
    int lo = t, hi = M - t;
    if (lo > hi) {                                   // every label decided
        if ((int)Xs.size() == N && (int)Ys.size() == N && excess == N) {
            bool ok = true;
            for (int d = 1; d <= M && ok; ++d) if (cntD[d] == 0) ok = false;
            if (ok) { emit(); if (found >= want) stop_ = true; }
        }
        return;
    }
    int slots = hi - lo + 1;                         // undecided labels left
    int need = (N - (int)Xs.size()) + (N - (int)Ys.size());
    if (need > slots || need < 0) return;
    if ((int)Xs.size() > N || (int)Ys.size() > N) return;
    if (excess > N) return;
    if (crossCnt > crossMax) return;                 // heuristic restriction
    if (midCnt > midMax) return;                     // heuristic restriction

    if (lo == hi) {                                  // single middle label
        for (int c = -1; c <= 1; ++c) {
            if (c >= 0 && (int)(c ? Ys.size() : Xs.size()) == N) continue;
            int de = 0;
            if (c >= 0) de = addLabel(lo, c);
            if (excess <= N) search(t + 1);
            if (c >= 0) delLabel(lo, c, de);
            if (stop_) return;
        }
        return;
    }
    const bool mustCover = (cntD[M - t] == 0);
    // decide label lo and label hi (3 x 3 combinations)
    int ord1[3] = {ordA[0], ordA[1], ordA[2]}, ord2[3] = {ordB[0], ordB[1], ordB[2]};
    if (randMode) {
        if ((rng() % 1000) >= (uint64_t)(bias * 1000)) shuffle(ord1, ord1 + 3, rng);
        if ((rng() % 1000) >= (uint64_t)(bias * 1000)) shuffle(ord2, ord2 + 3, rng);
    }
    for (int q1 = 0; q1 < 3; ++q1) {
        int c1 = ord1[q1];
        if (c1 >= 0 && (int)(c1 ? Ys.size() : Xs.size()) == N) continue;
        int de1 = 0;
        if (c1 >= 0) de1 = addLabel(lo, c1);
        if (excess <= N) {
            for (int q2 = 0; q2 < 3; ++q2) {
                int c2 = ord2[q2];
                if (mustCover && c1 != 0 && c2 != 1) continue;
                if (c2 >= 0 && (int)(c2 ? Ys.size() : Xs.size()) == N) continue;
                // symmetry break: the complementation z -> m-z is a symmetry of the
                // canonical setup, so at the OUTERMOST step that uses a label we may
                // insist the low label is the used one.
                if (useSym && !firstUsed && c1 < 0 && c2 >= 0) continue;
                int de2 = 0;
                if (c2 >= 0) de2 = addLabel(hi, c2);
                bool wasFirst = firstUsed;
                if (c1 >= 0 || c2 >= 0) firstUsed = true;
                if (excess <= N && topCovered(t)) search(t + 1);
                firstUsed = wasFirst;
                if (c2 >= 0) delLabel(hi, c2, de2);
                if (stop_) break;
            }
        }
        if (c1 >= 0) delLabel(lo, c1, de1);
        if (stop_) return;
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
        else if (s == "--rand") { randMode = true; rng.seed(strtoull(argv[++i], 0, 10)); }
        else if (s == "--budget") budget = atoll(argv[++i]);
        else if (s == "--nosym") useSym = false;
        else if (s == "--cross") crossMax = atoi(argv[++i]);
        else if (s == "--mid") midMax = atoi(argv[++i]);
        else if (s == "--tau") tau = atoi(argv[++i]);
        else if (s == "--bias") bias = atof(argv[++i]);
        else if (s == "--countall") { countAll = true; want = LLONG_MAX; useSym = false; quiet = true; }
        else if (s == "--out") {
            string dir = argv[++i];
            string path = dir + "/" + to_string(n) + ".txt";
            fout = fopen(path.c_str(), "w");
            if (!fout) { fprintf(stderr, "cannot open %s\n", path.c_str()); return 1; }
            want = LLONG_MAX; useSym = false; quiet = true;
        }
        else if (s == "--split") { splitDepth = atoi(argv[++i]); splitR = atoi(argv[++i]); splitM = atoi(argv[++i]); }
        else if (s == "--order") {
            string o = argv[++i];
            for (int k = 0; k < 3; ++k) ordA[k] = ordB[k] = (o[k]=='u' ? -1 : (o[k]=='x' ? 0 : 1));
        }
    }
    N = n + 1; M = N * (N - 1);
    if (tau < 0) tau = M / 2;
    tag.assign(M + 1, -1); cntD.assign(M + 2, 0);
    t0 = chrono::steady_clock::now();

    if (!randMode) {
        addLabel(0, 0); addLabel(M, 1);
        search(1);
    } else {
        long long perTry = (budget == LLONG_MAX ? 3000000LL : budget);
        for (long long attempt = 0; found < want; ++attempt) {
            if (chrono::duration<double>(chrono::steady_clock::now() - t0).count() > tlimit) { timedOut = true; break; }
            tag.assign(M + 1, -1); cntD.assign(M + 2, 0);
            Xs.clear(); Ys.clear(); excess = 0; crossCnt = 0; midCnt = 0; firstUsed = false;
            stop_ = false; timedOut = false; nodes = 0; budget = perTry;
            addLabel(0, 0); addLabel(M, 1);
            search(1);
            totalNodes += nodes;
        }
        nodes = totalNodes;
    }

    if (fout) fclose(fout);
    double secs = chrono::duration<double>(chrono::steady_clock::now() - t0).count();
    printf("n = %2d  (N = %2d, m = %3d) : %lld labeling%s%s  [%lld nodes, %.2fs]\n",
           n, N, M, found, found == 1 ? "" : "s",
           timedOut ? "  (TIMED OUT)" : (want == LLONG_MAX ? "  (exhaustive)" : ""), nodes, secs);
    return found ? 0 : 2;
}
