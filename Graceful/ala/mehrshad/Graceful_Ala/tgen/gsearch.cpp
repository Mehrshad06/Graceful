// ============================================================================
//  gsearch.cpp  —  driver for the exact wavefront search (gsearch.h)
//
//  usage:  gsearch m n t k [--all] [--max N] [--time SEC] [--nosym]
//                          [--fix X=i:label ...]   (X in A,B,C,D)
//  prints one (or all) graceful labelings, each re-verified independently,
//  or "NONE (exhaustive)" / "UNKNOWN (timeout)".
// ============================================================================
#include "gsearch.h"
#include <cstdlib>
#include <string>

int main(int argc, char** argv) {
    if (argc < 5) {
        std::printf("usage: gsearch m n t k [--all] [--max N] [--time SEC] [--nosym] [--fix B=0:5 ...]\n");
        return 1;
    }
    int m = std::atoi(argv[1]), n = std::atoi(argv[2]), t = std::atoi(argv[3]), k = std::atoi(argv[4]);
    GSearch G(m, n, k, consecutiveShifts(t));
    std::vector<std::pair<int, ll>> fixes;
    for (int a = 5; a < argc; ++a) {
        std::string s = argv[a];
        if (s == "--all") { G.countAll = true; G.maxSolutions = 20; }
        else if (s == "--max" && a + 1 < argc) G.maxSolutions = std::atoll(argv[++a]);
        else if (s == "--time" && a + 1 < argc) G.timeLimit = std::atof(argv[++a]);
        else if (s == "--nosym") G.useSym = false;
        else if (s == "--range" && a + 3 < argc) {   // --range X lo hi
            char X = argv[a + 1][0];
            int c = X == 'A' ? 0 : X == 'B' ? 1 : X == 'C' ? 2 : 3;
            G.lo[c] = std::atoll(argv[a + 2]);
            G.hi[c] = std::atoll(argv[a + 3]);
            a += 3;
        }
        else if (s == "--fix" && a + 1 < argc) {
            std::string f = argv[++a];   // X=i:label
            char X = f[0];
            size_t p = f.find(':');
            int i = std::atoi(f.substr(2, p - 2).c_str());
            ll x = std::atoll(f.substr(p + 1).c_str());
            int v = X == 'A' ? G.vA(i) : X == 'B' ? G.vB(i) : X == 'C' ? G.vC(i) : G.vD(i);
            fixes.push_back({v, x});
        }
    }
    for (auto& f : fixes)
        if (!G.fixLabel(f.first, f.second)) { std::printf("inconsistent fixed labels\n"); return 1; }
    G.run();
    double el = std::chrono::duration<double>(std::chrono::steady_clock::now() - G.t0).count();
    for (auto& L : G.found) {
        std::string why = verifyGraceful(L);
        printLabeling(stdout, L, why.empty() ? "[verified]" : ("[VERIFY FAILED: " + why + "]").c_str());
    }
    if (G.solutions == 0)
        std::printf("m=%d n=%d t=%d k=%d q=%lld : %s  nodes=%lld  %.2fs\n", m, n, t, k, G.q,
                    G.timedOut ? "UNKNOWN (timeout)" : "NONE (exhaustive)", G.nodes, el);
    else
        std::printf("m=%d n=%d t=%d k=%d q=%lld : solutions=%lld%s  nodes=%lld  %.2fs\n", m, n, t, k, G.q,
                    G.solutions, G.countAll ? (G.timedOut ? " (partial count)" : " (up to symmetry)") : "",
                    G.nodes, el);
    return 0;
}
