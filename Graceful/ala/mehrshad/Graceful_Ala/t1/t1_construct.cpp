// ============================================================================
//  t1_construct.cpp  —  t = 1 (perfect-matching core): the complete picture
//
//  Ala(m, G_match, k) is graceful  <=>  NOT ( n = 2 mod 4  and  m, k odd ).
//
//  Constructions (see ../constructions.h), all verified edge-by-edge:
//    E  (m even, any n,k)   Alaeiyan-Kaheni Thm 3.1        (report Thm 2)
//    E' (k even)            E applied to Ala(k,G,m), then layer reversal
//    O  (n odd, any m,k)    NEW, this work                  (report Thm 3)
//    Q  (n = 0 mod 4)       Alaeiyan-Kaheni Thm 4.3        (report Thm 4)
//  NOT: Rosa (Eulerian with q = 2 mod 4)                    (report Thm 1)
//
//  usage:  t1_construct [Nmax Mmax]         (default 60 40)
//  writes: ../results/t1_summary.txt, ../results/t1_labelings.txt
// ============================================================================
#include "../constructions.h"
#include <cstdlib>

int main(int argc, char** argv) {
    int Nmax = argc > 1 ? std::atoi(argv[1]) : 60;
    int Mmax = argc > 2 ? std::atoi(argv[2]) : 40;
    FILE* fs = std::fopen("../results/t1_summary.txt", "w");
    FILE* fl = std::fopen("../results/t1_labelings.txt", "w");
    if (!fs || !fl) { std::printf("cannot open ../results/\n"); return 1; }
    std::fprintf(fs, "t = 1 (perfect matching core), 1 <= n <= %d, 1 <= m,k <= %d\n", Nmax, Mmax);
    std::fprintf(fs, "Claim: graceful <=> NOT (n = 2 mod 4 and m,k odd)\n\n");
    std::fprintf(fl, "Explicit graceful labelings, t = 1, n <= 12, m,k <= 4 (tag = construction)\n\n");

    long long ok = 0, bad = 0, nots = 0;
    long long perCons[4] = {0, 0, 0, 0};
    long long fullE = 0, fullO = 0, fullQ = 0, fullBad = 0;   // each construction on its whole domain
    for (int n = 1; n <= Nmax; ++n)
        for (int m = 1; m <= Mmax; ++m)
            for (int k = 1; k <= Mmax; ++k) {
                Labeling L;
                std::string tag = buildT1(m, n, k, L);
                if (tag.empty()) {
                    if (!rosaNot(m, n, 1, k)) { ++bad; std::fprintf(fs, "NO CONSTRUCTION m=%d n=%d k=%d\n", m, n, k); }
                    ++nots;
                    continue;
                }
                std::string why = verifyGraceful(L);
                if (!why.empty()) {
                    ++bad;
                    std::fprintf(fs, "FAIL %s m=%d n=%d k=%d : %s\n", tag.c_str(), m, n, k, why.c_str());
                } else {
                    ++ok;
                    int id = tag == "E" ? 0 : tag == "E'" ? 1 : tag == "O" ? 2 : 3;
                    ++perCons[id];
                    if (n <= 12 && m <= 4 && k <= 4) printLabeling(fl, L, ("[" + tag + "]").c_str());
                }
                if (m % 2 == 0) { if (verifyGraceful(constructE(m, n, k)).empty()) ++fullE; else ++fullBad; }
                if (n % 2 == 1) { if (verifyGraceful(constructO(m, n, k)).empty()) ++fullO; else ++fullBad; }
                if (n % 4 == 0) { if (verifyGraceful(constructQ(m, n, k)).empty()) ++fullQ; else ++fullBad; }
            }
    std::fprintf(fs, "graceful (constructed and verified): %lld\n", ok);
    std::fprintf(fs, "   by E: %lld   by E': %lld   by O: %lld   by Q: %lld\n", perCons[0], perCons[1],
                 perCons[2], perCons[3]);
    std::fprintf(fs, "not graceful (Rosa: n=2 mod 4, m,k odd): %lld\n", nots);
    std::fprintf(fs, "failures / uncovered: %lld\n", bad);
    std::fprintf(fs, "\nEach construction on its whole domain: E %lld ok, O %lld ok, Q %lld ok, failures %lld\n",
                 fullE, fullO, fullQ, fullBad);
    std::fclose(fs);
    std::fclose(fl);
    std::printf("graceful=%lld  rosaNOT=%lld  failures=%lld | full-domain E=%lld O=%lld Q=%lld bad=%lld\n", ok,
                nots, bad, fullE, fullO, fullQ, fullBad);
    return bad || fullBad ? 1 : 0;
}
