// ala_cordial.hpp
// ---------------------------------------------------------------------------
// Shared definitions for 3-cordial (Z_3-cordial) labelings of the Ala graph.
//
// Ala(m, G_BC, v):
//   A = {a_0..a_{m-1}}, B = {b_0..b_{n-1}}, C = {c_0..c_{n-1}}, D = {d_0..d_{v-1}}
//   E_AB : complete bipartite between A and B          (m*n edges)
//   E_BC : the t-regular bipartite core G_BC           (n*t edges)
//   E_CD : complete bipartite between C and D          (n*v edges)
//   |V| = m + 2n + v ,  |E| = n(m + t + v).
//
// A 3-cordial (Z_3-cordial) labeling is f : V -> {0,1,2} with induced edge
// label f*(uv) = (f(u)+f(v)) mod 3 such that BOTH the three vertex-color
// classes and the three edge-color classes differ pairwise by at most 1.
//
// This header gives a fully explicit, structure-aware verifier that rebuilds
// every edge of the concrete graph. It is deliberately simple and independent
// of any solver, so it can serve as an impartial referee.
// ---------------------------------------------------------------------------
#pragma once
#include <array>
#include <cstdint>
#include <string>
#include <vector>

namespace ala {

// A t-regular bipartite core on B={0..n-1}, C={0..n-1}.
// rows[i] = sorted list of C-neighbours of b_i.
struct Core {
    int n = 0;
    int t = 0;
    std::vector<std::vector<int>> rows;
};

// The perfect-matching core Gmatch: b_i ~ c_i. (t = 1)
inline Core matchingCore(int n) {
    Core g;
    g.n = n;
    g.t = 1;
    g.rows.assign(n, {});
    for (int i = 0; i < n; ++i) g.rows[i] = {i};
    return g;
}

// A concrete labeling of one Ala instance.
struct Labeling {
    int m = 0, n = 0, v = 0;
    Core g;
    std::vector<int> A, B, C, D; // each entry in {0,1,2}
};

struct CheckResult {
    bool ok = false;
    std::array<long long, 3> vertexCounts{0, 0, 0};
    std::array<long long, 3> edgeCounts{0, 0, 0};
    long long vertices = 0, edges = 0;
    std::string reason;
};

inline bool balanced(const std::array<long long, 3>& c) {
    long long lo = c[0], hi = c[0];
    for (long long x : c) { lo = x < lo ? x : lo; hi = x > hi ? x : hi; }
    return hi - lo <= 1;
}

// Rebuild every edge of the concrete Ala graph and tally vertex/edge classes.
inline CheckResult verify(const Labeling& L) {
    CheckResult r;
    const int m = L.m, n = L.n, v = L.v;

    auto in3 = [](int x) { return x >= 0 && x <= 2; };
    if ((int)L.A.size() != m || (int)L.B.size() != n ||
        (int)L.C.size() != n || (int)L.D.size() != v) {
        r.reason = "labeling size mismatch";
        return r;
    }
    for (int x : L.A) if (!in3(x)) { r.reason = "A label out of range"; return r; }
    for (int x : L.B) if (!in3(x)) { r.reason = "B label out of range"; return r; }
    for (int x : L.C) if (!in3(x)) { r.reason = "C label out of range"; return r; }
    for (int x : L.D) if (!in3(x)) { r.reason = "D label out of range"; return r; }
    if (L.g.n != n) { r.reason = "core size mismatch"; return r; }

    // Vertex classes.
    for (int x : L.A) ++r.vertexCounts[x];
    for (int x : L.B) ++r.vertexCounts[x];
    for (int x : L.C) ++r.vertexCounts[x];
    for (int x : L.D) ++r.vertexCounts[x];
    r.vertices = (long long)m + 2 * n + v;

    // Edge classes: E_AB (complete), E_BC (core), E_CD (complete).
    for (int a = 0; a < m; ++a)
        for (int b = 0; b < n; ++b)
            ++r.edgeCounts[(L.A[a] + L.B[b]) % 3];

    long long coreEdges = 0;
    for (int b = 0; b < n; ++b)
        for (int c : L.g.rows[b]) {
            ++r.edgeCounts[(L.B[b] + L.C[c]) % 3];
            ++coreEdges;
        }

    for (int c = 0; c < n; ++c)
        for (int d = 0; d < v; ++d)
            ++r.edgeCounts[(L.C[c] + L.D[d]) % 3];

    r.edges = (long long)m * n + coreEdges + (long long)n * v;

    if (!balanced(r.vertexCounts)) { r.reason = "vertex classes unbalanced"; return r; }
    if (!balanced(r.edgeCounts)) { r.reason = "edge classes unbalanced"; return r; }

    r.ok = true;
    r.reason = "3-cordial";
    return r;
}

} // namespace ala
