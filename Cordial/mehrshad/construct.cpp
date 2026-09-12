// construct.cpp
// ---------------------------------------------------------------------------
// Explicit 3-cordial (Z_3-cordial) labeling of Ala(m, Gmatch, v), the Ala graph
// with a PERFECT-MATCHING central core (t = 1), for ALL positive m, n, v.
//
// KEY REDUCTION (why this is an exact method, not a heuristic):
//   For the matching core the graph is completely determined, up to the choice
//   of labeling, by four color-count objects:
//       alpha = color counts of A   (sum = m)
//       delta = color counts of D   (sum = v)
//       P[x][y] = # of matched pairs (b_i, c_i) with (f(b_i),f(c_i)) = (x,y)
//                                     (sum = n)
//   Because E_AB and E_CD are COMPLETE bipartite, their induced edge-color
//   counts depend only on the count vectors:
//       edgecolors(E_AB) = conv(alpha, beta),   beta  = row sums of P  (= B counts)
//       edgecolors(E_CD) = conv(gamma, delta),  gamma = col sums of P  (= C counts)
//   where conv(x,y)[s] = sum_i x[i]*y[(s-i) mod 3].
//   The matching contributes edge colors  match(P)[s] = sum_{x+y=s} P[x][y].
//   So 3-cordiality  <=>  exist alpha, delta, P (nonneg, correct sums) with
//       (V) alpha+beta+gamma+delta  balanced within 1,
//       (E) conv(alpha,beta)+match(P)+conv(gamma,delta)  balanced within 1.
//   This is a tiny finite system; we solve it and then MATERIALIZE a concrete
//   labeling and re-check it edge-by-edge with the independent verifier.
//
// CONSTRUCTION used to prove feasibility for every m,n,v:
//   Write n = 3Q + R.  Take P0 = Q on the diagonal (pairs (0,0),(1,1),(2,2)),
//   which alone gives beta = gamma = match = (Q,Q,Q) -- perfectly balanced, and
//   makes conv(alpha,beta) and conv(gamma,delta) balanced whenever alpha,delta
//   are. The R in {0,1,2} leftover pairs plus the choice of alpha,delta (as
//   balanced-within-1 vectors) form a small patch that restores global balance.
//   The solver below searches exactly this space; --test confirms it succeeds
//   for every instance in a wide range.
// ---------------------------------------------------------------------------
#include "ala_cordial.hpp"

#include <array>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <functional>
#include <string>
#include <vector>

using std::array;
using std::vector;

using Vec3 = array<int, 3>;
using Mat3 = array<array<int, 3>, 3>;

static bool balanced3(const Vec3& c) {
    int lo = c[0], hi = c[0];
    for (int x : c) { lo = x < lo ? x : lo; hi = x > hi ? x : hi; }
    return hi - lo <= 1;
}

static Vec3 conv(const Vec3& x, const Vec3& y) {
    Vec3 r{0, 0, 0};
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            r[(i + j) % 3] += x[i] * y[j];
    return r;
}

// Candidate count vectors of a given sum that are balanced within 1.
static vector<Vec3> balancedVectors(int sum) {
    const int base = sum / 3, r = sum % 3;
    vector<Vec3> out;
    if (r == 0) {
        out.push_back({base, base, base});
    } else if (r == 1) {
        for (int i = 0; i < 3; ++i) {
            Vec3 x{base, base, base};
            ++x[i];
            out.push_back(x);
        }
    } else { // r == 2
        for (int low = 0; low < 3; ++low) {
            Vec3 x{base, base, base};
            for (int i = 0; i < 3; ++i) if (i != low) ++x[i];
            out.push_back(x);
        }
    }
    return out;
}

// ALL compositions of `sum` into 3 nonnegative parts (fallback search).
static vector<Vec3> allCompositions(int sum) {
    vector<Vec3> out;
    for (int a = 0; a <= sum; ++a)
        for (int b = 0; b <= sum - a; ++b)
            out.push_back({a, b, sum - a - b});
    return out;
}

// All 3x3 nonneg integer matrices with total R, listed as "extra pair" patches.
static void enumerateExtra(int R, vector<Mat3>& out) {
    out.clear();
    // R <= 2 in the intended construction, but support any small R by recursion.
    vector<int> cells; // flatten choices
    Mat3 cur{};
    for (auto& row : cur) row = {0, 0, 0};
    std::function<void(int, int)> rec = [&](int idx, int left) {
        if (idx == 9) {
            if (left == 0) out.push_back(cur);
            return;
        }
        int x = idx / 3, y = idx % 3;
        for (int c = 0; c <= left; ++c) {
            cur[x][y] = c;
            rec(idx + 1, left - c);
        }
        cur[x][y] = 0;
    };
    rec(0, R);
}

struct Model {
    Vec3 alpha{}, delta{};
    Mat3 P{};
    bool ok = false;
};

static Vec3 rowSums(const Mat3& P) {
    Vec3 b{0, 0, 0};
    for (int x = 0; x < 3; ++x)
        for (int y = 0; y < 3; ++y) b[x] += P[x][y];
    return b;
}
static Vec3 colSums(const Mat3& P) {
    Vec3 g{0, 0, 0};
    for (int x = 0; x < 3; ++x)
        for (int y = 0; y < 3; ++y) g[y] += P[x][y];
    return g;
}
static Vec3 matchColors(const Mat3& P) {
    Vec3 e{0, 0, 0};
    for (int x = 0; x < 3; ++x)
        for (int y = 0; y < 3; ++y) e[(x + y) % 3] += P[x][y];
    return e;
}

// Solve the reduced count model. `full` widens alpha/delta to all compositions.
static Model solveModel(int m, int n, int v, bool full) {
    const int Q = n / 3, R = n % 3;

    vector<Mat3> extras;
    enumerateExtra(R, extras);

    vector<Vec3> candA = full ? allCompositions(m) : balancedVectors(m);
    vector<Vec3> candD = full ? allCompositions(v) : balancedVectors(v);

    for (const auto& E : extras) {
        Mat3 P = E;
        for (int d = 0; d < 3; ++d) P[d][d] += Q; // base diagonal blocks
        const Vec3 beta = rowSums(P);
        const Vec3 gamma = colSums(P);
        const Vec3 mc = matchColors(P);
        for (const auto& alpha : candA) {
            const Vec3 eab = conv(alpha, beta);
            for (const auto& delta : candD) {
                Vec3 V{0, 0, 0};
                for (int i = 0; i < 3; ++i) V[i] = alpha[i] + beta[i] + gamma[i] + delta[i];
                if (!balanced3(V)) continue;
                const Vec3 ecd = conv(gamma, delta);
                Vec3 Ee{0, 0, 0};
                for (int i = 0; i < 3; ++i) Ee[i] = eab[i] + mc[i] + ecd[i];
                if (!balanced3(Ee)) continue;
                Model out;
                out.alpha = alpha;
                out.delta = delta;
                out.P = P;
                out.ok = true;
                return out;
            }
        }
    }
    return Model{};
}

// Turn count vectors + pair matrix into a concrete labeling (sorted realization).
static ala::Labeling materialize(int m, int n, int v, const Model& M) {
    ala::Labeling L;
    L.m = m; L.n = n; L.v = v;
    L.g = ala::matchingCore(n);
    for (int col = 0; col < 3; ++col)
        for (int i = 0; i < M.alpha[col]; ++i) L.A.push_back(col);
    for (int col = 0; col < 3; ++col)
        for (int i = 0; i < M.delta[col]; ++i) L.D.push_back(col);
    // Pairs: b_i = x, c_i = y, listing P[x][y] copies. Index i shared by matching.
    L.B.reserve(n);
    L.C.reserve(n);
    for (int x = 0; x < 3; ++x)
        for (int y = 0; y < 3; ++y)
            for (int k = 0; k < M.P[x][y]; ++k) { L.B.push_back(x); L.C.push_back(y); }
    return L;
}

// Full pipeline: build a verified 3-cordial labeling for Ala(m,Gmatch,v).
static bool buildLabeling(int m, int n, int v, ala::Labeling& out, std::string& err) {
    Model M = solveModel(m, n, v, /*full=*/false);
    if (!M.ok) M = solveModel(m, n, v, /*full=*/true); // rare fallback
    if (!M.ok) { err = "reduced model infeasible"; return false; }
    out = materialize(m, n, v, M);
    ala::CheckResult r = ala::verify(out);
    if (!r.ok) { err = "materialized labeling failed verifier: " + r.reason; return false; }
    return true;
}

static void printLabeling(int m, int n, int v, const ala::Labeling& L) {
    ala::CheckResult r = ala::verify(L);
    printf("Ala(m=%d, Gmatch, v=%d) with n=%d   (t=1)\n", m, v, n);
    printf("  |V| = m+2n+v = %d,  |E| = n(m+1+v) = %lld\n",
           m + 2 * n + v, (long long)n * (m + 1 + v));
    printf("  A: ");
    for (int x : L.A) printf("%d", x);
    printf("\n  B: ");
    for (int x : L.B) printf("%d", x);
    printf("\n  C: ");
    for (int x : L.C) printf("%d", x);
    printf("\n  D: ");
    for (int x : L.D) printf("%d", x);
    printf("\n  vertex classes [#0,#1,#2] = [%lld,%lld,%lld]\n",
           r.vertexCounts[0], r.vertexCounts[1], r.vertexCounts[2]);
    printf("  edge   classes [#0,#1,#2] = [%lld,%lld,%lld]\n",
           r.edgeCounts[0], r.edgeCounts[1], r.edgeCounts[2]);
    printf("  VERDICT: %s\n", r.ok ? "3-CORDIAL (verified)" : ("FAILED: " + r.reason).c_str());
}

int main(int argc, char** argv) {
    if (argc >= 2 && std::strcmp(argv[1], "--show") == 0) {
        if (argc != 5) { fprintf(stderr, "usage: --show m n v\n"); return 2; }
        int m = atoi(argv[2]), n = atoi(argv[3]), v = atoi(argv[4]);
        if (m < 1 || n < 1 || v < 1) { fprintf(stderr, "m,n,v must be >= 1\n"); return 2; }
        ala::Labeling L;
        std::string err;
        if (!buildLabeling(m, n, v, L, err)) {
            printf("Ala(%d,Gmatch,%d) n=%d : NO LABELING (%s)\n", m, n, v, err.c_str());
            return 1;
        }
        printLabeling(m, n, v, L);
        return 0;
    }

    if (argc >= 2 && std::strcmp(argv[1], "--test") == 0) {
        int hi = (argc >= 3) ? atoi(argv[2]) : 40;
        long long total = 0, ok = 0;
        int usedFallback = 0;
        std::string firstFail;
        for (int m = 1; m <= hi; ++m)
            for (int n = 1; n <= hi; ++n)
                for (int v = 1; v <= hi; ++v) {
                    ++total;
                    Model M = solveModel(m, n, v, false);
                    bool viaFallback = false;
                    if (!M.ok) { M = solveModel(m, n, v, true); viaFallback = true; }
                    if (!M.ok) {
                        if (firstFail.empty())
                            firstFail = "m=" + std::to_string(m) + " n=" + std::to_string(n) +
                                        " v=" + std::to_string(v) + " (model infeasible)";
                        continue;
                    }
                    ala::Labeling L = materialize(m, n, v, M);
                    ala::CheckResult r = ala::verify(L);
                    if (r.ok) { ++ok; if (viaFallback) ++usedFallback; }
                    else if (firstFail.empty())
                        firstFail = "m=" + std::to_string(m) + " n=" + std::to_string(n) +
                                    " v=" + std::to_string(v) + " (" + r.reason + ")";
                }
        printf("range 1..%d  instances=%lld  verified 3-cordial=%lld  needed-fallback=%d\n",
               hi, total, ok, usedFallback);
        if (ok == total) printf("ALL VERIFIED 3-CORDIAL.\n");
        else printf("FIRST FAILURE: %s\n", firstFail.c_str());
        return ok == total ? 0 : 1;
    }

    if (argc >= 2 && std::strcmp(argv[1], "--classes") == 0) {
        // One representative per residue class (m,n,v mod 3), using {3,4,5}.
        // The reduced balance condition depends ONLY on these residues, so this
        // is a complete finite certificate for all positive m,n,v.
        printf("m%%3 n%%3 v%%3 |  m  n  v | alpha   delta   | P rows (b\\c)      "
               "| Vclasses      Eclasses\n");
        int reps[3] = {3, 4, 5};
        bool allok = true;
        for (int mi = 0; mi < 3; ++mi)
            for (int ni = 0; ni < 3; ++ni)
                for (int vi = 0; vi < 3; ++vi) {
                    int m = reps[mi], n = reps[ni], v = reps[vi];
                    Model M = solveModel(m, n, v, false);
                    ala::Labeling L = materialize(m, n, v, M);
                    ala::CheckResult r = ala::verify(L);
                    allok &= r.ok;
                    printf(" %d   %d   %d  | %2d %2d %2d | %d%d%d     %d%d%d     | "
                           "[%d%d%d;%d%d%d;%d%d%d] | [%lld,%lld,%lld]  [%lld,%lld,%lld] %s\n",
                           m % 3, n % 3, v % 3, m, n, v,
                           M.alpha[0], M.alpha[1], M.alpha[2],
                           M.delta[0], M.delta[1], M.delta[2],
                           M.P[0][0], M.P[0][1], M.P[0][2],
                           M.P[1][0], M.P[1][1], M.P[1][2],
                           M.P[2][0], M.P[2][1], M.P[2][2],
                           r.vertexCounts[0], r.vertexCounts[1], r.vertexCounts[2],
                           r.edgeCounts[0], r.edgeCounts[1], r.edgeCounts[2],
                           r.ok ? "OK" : "FAIL");
                }
        printf("%s\n", allok ? "ALL 27 RESIDUE CLASSES VERIFIED." : "SOME CLASS FAILED.");
        return allok ? 0 : 1;
    }

    fprintf(stderr,
            "Ala(m,Gmatch,v) 3-cordial constructor\n"
            "  construct --show m n v     print & verify one explicit labeling\n"
            "  construct --test [hi]      verify the construction for all 1<=m,n,v<=hi\n"
            "  construct --classes        print the 27 residue-class certificate table\n");
    return 2;
}
