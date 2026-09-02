// ============================================================================
//  enumerate_all.cpp   —   author: mehrshad
//
//  Exhaustively enumerates ALL graceful labelings of the crown-core Ala graph
//
//        A                       (top apex,  degree n)
//        u_0 u_1 ... u_{n-1}      (B-layer)
//        v_0 v_1 ... v_{n-1}      (C-layer)
//        B                       (bottom apex, degree n)
//
//  Edges:  A–u_i (all i),  B–v_j (all j),  u_i–v_j  for i != j   (crown).
//  |V| = 2n+2,  m = |E| = n^2 + n,  the graph is n-regular.
//
//  A graceful labeling is an injection f : V -> {0,...,m} whose m induced
//  edge differences |f(x)-f(y)| are exactly {1,...,m}.
//
//  Canonical form (matches the counts 54 / 138 / 114 for n = 3 / 4 / 5):
//     * A   = 0            (WLOG: some vertex is 0, some neighbour is m; a
//     * u_0 = m             top/bottom + index symmetry sends 0->A, m->u_0)
//     * v_1 < v_2 < ... < v_{n-1}   (breaks the S_{n-1} index symmetry that
//                                    fixes A and u_0)
//
//  Why this is fast:
//     * bitmask (uint64) sets for used labels and used differences -> O(1)
//       membership and update;  requires m <= 63, i.e. n <= 7.
//     * search order  u_1..u_{n-1}, v_0..v_{n-1}, B  is chosen so that every
//       newly placed vertex already has ALL of its crown neighbours placed,
//       so each placement is validated against the full set of its edges at
//       once and dead branches die immediately.
//
//  Build:  g++ -O3 -march=native -std=c++20 enumerate_all.cpp -o enumerate_all
//  Run:    ./enumerate_all <n> [--quiet]
//          writes every labeling to  output/<n>.txt  and prints the count.
// ============================================================================
#include <bits/stdc++.h>
using namespace std;

static int n, m;                       // m = n^2 + n
static uint64_t usedLab, usedDiff;     // bit i set  <=>  label / difference i used
static vector<int> U, Vv;              // U[i]=label of u_i, Vv[j]=label of v_j
static int A_lab, B_lab;
static long long answers = 0;
static bool quiet = false;
static bool firstOnly = false;
static volatile bool found = false;
static ofstream fout;

static inline bool markDiffs(const vector<int>& nb, int x, uint64_t& added) {
    // try to add all differences |x - nb| ; on any clash undo and return false
    added = 0;
    for (int y : nb) {
        int d = abs(x - y);
        uint64_t b = 1ULL << d;
        if ((usedDiff & b) || (added & b)) { usedDiff &= ~added; return false; }
        added |= b;
    }
    usedDiff |= added;
    return true;
}

static vector<int> capU, capV; static int capA, capB;
static void writeSolution() {
    ++answers;
    if (firstOnly) { found = true; capU = U; capV = Vv; capA = A_lab; capB = B_lab; }
    if (quiet) return;
    fout << "-------------------- answer " << answers << " --------------------\n";
    fout << "A  = " << A_lab << "\n u:";
    for (int i = 0; i < n; ++i) fout << ' ' << U[i];
    fout << "\n v:";
    for (int j = 0; j < n; ++j) fout << ' ' << Vv[j];
    fout << "\nB  = " << B_lab << "\n";
}

// neighbour label-lists that are already placed when a vertex is visited
static vector<int> nbU(int i)  { // placed neighbours of u_i  = {A}
    return {A_lab};
}
static vector<int> nbV(int j) {  // placed neighbours of v_j = all u_i with i != j
    vector<int> r; r.reserve(n - 1);
    for (int i = 0; i < n; ++i) if (i != j) r.push_back(U[i]);
    return r;
}

// Placement stages, in order:  u_1..u_{n-1}, v_0..v_{n-1}, B
static void placeB();
static void placeV(int j);

static void placeU(int i) {
    if (found) return;
    if (i == n) { placeV(0); return; }
    vector<int> nb = nbU(i);                 // just {A_lab = 0}
    for (int x = 1; x <= m; ++x) {
        uint64_t b = 1ULL << x;
        if (usedLab & b) continue;
        uint64_t added;
        if (!markDiffs(nb, x, added)) continue;
        usedLab |= b; U[i] = x;
        placeU(i + 1);
        usedLab &= ~b; usedDiff &= ~added; U[i] = -1;
    }
}

static void placeV(int j) {
    if (found) return;
    if (j == n) { placeB(); return; }
    vector<int> nb = nbV(j);
    int lo = (j >= 2) ? Vv[j - 1] : -1;      // symmetry: v_1 < v_2 < ... < v_{n-1}
    for (int x = 0; x <= m; ++x) {
        if (x <= lo) continue;               // enforce increasing v_1..v_{n-1}
        uint64_t b = 1ULL << x;
        if (usedLab & b) continue;
        uint64_t added;
        if (!markDiffs(nb, x, added)) continue;
        usedLab |= b; Vv[j] = x;
        placeV(j + 1);
        usedLab &= ~b; usedDiff &= ~added; Vv[j] = -1;
    }
}

static void placeB() {
    vector<int> nb(Vv.begin(), Vv.end());    // B ~ all v_j
    for (int x = 0; x <= m; ++x) {
        uint64_t b = 1ULL << x;
        if (usedLab & b) continue;
        uint64_t added;
        if (!markDiffs(nb, x, added)) continue;
        // all m differences placed and distinct  =>  graceful
        B_lab = x; usedLab |= b;
        writeSolution();
        usedLab &= ~b; usedDiff &= ~added; B_lab = -1;
        if (found) return;
    }
}

int main(int argc, char** argv) {
    if (argc < 2) { fprintf(stderr, "usage: %s <n> [--quiet]\n", argv[0]); return 1; }
    n = atoi(argv[1]);
    for (int k = 2; k < argc; ++k) if (string(argv[k]) == "--quiet") quiet = true;
        else if (string(argv[k]) == "--first") { firstOnly = true; quiet = true; }
    m = n * n + n;
    if (m > 63) { fprintf(stderr, "n too large for 64-bit bitmask (need m<=63, so n<=7)\n"); return 1; }

    U.assign(n, -1); Vv.assign(n, -1);
    A_lab = 0; U[0] = m;
    usedLab = (1ULL << 0) | (1ULL << m);
    usedDiff = (1ULL << m);                  // the fixed A–u_0 edge realises diff m

    if (!quiet) {
        filesystem::create_directories("output");
        fout.open("output/" + to_string(n) + ".txt");
        fout << "All graceful labelings of the crown-core Ala graph, n = " << n
             << "  (m = " << m << " edges)\n"
             << "canonical form: A=0, u_0=m, v_1<...<v_{n-1}\n\n";
    }

    auto t0 = chrono::steady_clock::now();
    placeU(1);
    auto t1 = chrono::steady_clock::now();

    if (!quiet) { fout << "\nTOTAL: " << answers << " labelings\n"; fout.close(); }
    double secs = chrono::duration<double>(t1 - t0).count();
    if (firstOnly) {
        if (answers) {
            printf("n = %d : FIRST graceful labeling found (%.3f s)\n", n, secs);
            printf("  A = %d\n  u:", capA);
            for (int i = 0; i < n; ++i) printf(" %d", capU[i]);
            printf("\n  v:");
            for (int j = 0; j < n; ++j) printf(" %d", capV[j]);
            printf("\n  B = %d\n", capB);
        } else printf("n = %d : NO graceful labeling (searched all, %.3f s)\n", n, secs);
    } else
        printf("n = %d :  %lld graceful labelings  (%.3f s)\n", n, answers, secs);
    return 0;
}
