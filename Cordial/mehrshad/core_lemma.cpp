// core_lemma.cpp  -- CORE LEMMA test (see core.hpp).
//
// For every t-regular bipartite core G (up to side-preserving isomorphism),
// verify there is a balanced 3-coloring of B and C whose induced core edge
// colors are balanced within 1.  Usage: ./core_lemma [NMAX]
#include "core.hpp"
#include <cstdio>
#include <cstdlib>
#include <string>

int main(int argc, char** argv) {
    int NMAX = argc >= 2 ? atoi(argv[1]) : 8;
    long long tested = 0, failed = 0;
    std::string firstFail;
    for (int n = 2; n <= NMAX; ++n) {
        for (int t = 1; t < n; ++t) {
            auto graphs = core::enumerate(n, t);
            for (size_t gi = 0; gi < graphs.size(); ++gi) {
                ++tested;
                if (!core::coreLemma(graphs[gi], nullptr, nullptr)) {
                    ++failed;
                    if (firstFail.empty()) { char b[128]; snprintf(b, sizeof b, "n=%d t=%d class=%zu", n, t, gi + 1); firstFail = b; }
                }
            }
            printf("n=%d t=%d : %zu classes done (cumulative fails=%lld)\n", n, t, graphs.size(), failed);
            fflush(stdout);
        }
    }
    printf("\nCORE LEMMA: tested %lld graph classes, failures=%lld\n", tested, failed);
    if (failed == 0) printf("ALL PASS: every t-regular core admits balanced B,C with balanced core edges.\n");
    else printf("FIRST FAILURE: %s\n", firstFail.c_str());
    return failed == 0 ? 0 : 1;
}
