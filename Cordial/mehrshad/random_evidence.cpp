// random_evidence.cpp
// ---------------------------------------------------------------------------
// Evidence for the Core Lemma BEYOND the exhaustive n<=8 range: sample random
// t-regular bipartite cores for larger n and test whether a balanced B,C
// coloring with balanced core edges exists (core::coreLemma).
//
// A random t-regular bipartite graph is built as a union of t edge-disjoint
// random perfect matchings (retry on collision).
//
// usage: ./random_evidence [nmax] [samplesPerNt] [seed]
// ---------------------------------------------------------------------------
#include "core.hpp"
#include <cstdio>
#include <cstdlib>
#include <random>

static bool randomTRegular(int n, int t, std::mt19937& rng, core::Graph& G) {
    for (int attempt = 0; attempt < 200; ++attempt) {
        std::vector<uint32_t> rows(n, 0);
        std::array<int, 32> colDeg{};
        bool ok = true;
        for (int r = 0; r < t && ok; ++r) {
            // random perfect matching avoiding existing edges and full columns
            std::vector<int> cols(n); for (int i = 0; i < n; ++i) cols[i] = i;
            std::shuffle(cols.begin(), cols.end(), rng);
            // greedy assign row i -> some available column; fall back to retry
            std::vector<int> perm(n, -1);
            std::vector<char> used(n, false);
            std::function<bool(int)> assign = [&](int i) -> bool {
                if (i == n) return true;
                std::vector<int> order(n); for (int j = 0; j < n; ++j) order[j] = j;
                std::shuffle(order.begin(), order.end(), rng);
                for (int j : order) {
                    if (used[j]) continue;
                    if ((rows[i] >> j) & 1u) continue;  // edge already exists
                    used[j] = true; perm[i] = j;
                    if (assign(i + 1)) return true;
                    used[j] = false; perm[i] = -1;
                }
                return false;
            };
            if (!assign(0)) { ok = false; break; }
            for (int i = 0; i < n; ++i) rows[i] |= (1u << perm[i]);
        }
        if (!ok) continue;
        // verify t-regular
        std::array<int, 32> cd{};
        bool good = true;
        for (int i = 0; i < n; ++i) { if (__builtin_popcount(rows[i]) != t) { good = false; break; } for (int j = 0; j < n; ++j) if ((rows[i] >> j) & 1u) ++cd[j]; }
        if (good) for (int j = 0; j < n; ++j) if (cd[j] != t) { good = false; break; }
        if (!good) continue;
        G.n = n; G.t = t; G.rows = rows; return true;
    }
    return false;
}

int main(int argc, char** argv) {
    int nmax = argc >= 2 ? atoi(argv[1]) : 14;
    int samples = argc >= 3 ? atoi(argv[2]) : 30;
    unsigned seed = argc >= 4 ? (unsigned)atoi(argv[3]) : 12345u;
    std::mt19937 rng(seed);

    long long tested = 0, failed = 0, skipped = 0;
    std::string firstFail;
    for (int n = 9; n <= nmax; ++n) {
        for (int t = 1; t < n; ++t) {
            int okc = 0;
            for (int s = 0; s < samples; ++s) {
                core::Graph G;
                if (!randomTRegular(n, t, rng, G)) { ++skipped; continue; }
                ++tested;
                // modest permCap: usually the first balanced B coloring already works
                if (core::coreLemma(G, nullptr, nullptr, 300)) ++okc;
                else {
                    ++failed;
                    if (firstFail.empty()) { char b[128]; snprintf(b, sizeof b, "n=%d t=%d sample=%d", n, t, s); firstFail = b; }
                }
            }
            printf("n=%2d t=%2d : %d/%d random cores pass Core Lemma\n", n, t, okc, samples);
            fflush(stdout);
        }
    }
    printf("\nRANDOM CORE-LEMMA EVIDENCE: tested=%lld failed=%lld skipped=%lld\n", tested, failed, skipped);
    if (failed == 0) printf("ALL SAMPLED CORES (9<=n<=%d) PASS THE CORE LEMMA.\n", nmax);
    else printf("FIRST FAILURE: %s\n", firstFail.c_str());
    return failed == 0 ? 0 : 1;
}
