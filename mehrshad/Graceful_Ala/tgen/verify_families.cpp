// ============================================================================
//  verify_families.cpp  —  verifies the circulant constructions T, R, S
//
//    T : t | n, n/t odd, (t | m or t | k)       report Thm 6
//    R : t = 2, n = 2 mod 4, every m,k          report Thm 7
//    S : t = 2, n = 0 mod 4, m or k even        report Thm 8
//  Every labeling is rebuilt edge by edge by verifyGraceful (ala.h).
//
//  usage:  verify_families [NT MKT NR KR MR]
//          defaults: T on n<=45, m,k<=12;  R,S on n<=100, k<=24, m<=12
//  writes: ../results/tgen_families.txt       (counts)
//          ../results/tgen_labelings.txt      (explicit labelings, small cases)
// ============================================================================
#include "../constructions.h"
#include <cstdlib>

int main(int argc, char** argv) {
    int NT = argc > 1 ? std::atoi(argv[1]) : 45, MKT = argc > 2 ? std::atoi(argv[2]) : 12;
    int NR = argc > 3 ? std::atoi(argv[3]) : 100, KR = argc > 4 ? std::atoi(argv[4]) : 24;
    int MR = argc > 5 ? std::atoi(argv[5]) : 12;
    FILE* fs = std::fopen("../results/tgen_families.txt", "w");
    FILE* fl = std::fopen("../results/tgen_labelings.txt", "w");
    if (!fs || !fl) { std::printf("cannot open ../results/\n"); return 1; }
    std::fprintf(fl, "Explicit graceful labelings of Ala(m, Circ_n(t), k) from Theorems T, R, S\n");
    std::fprintf(fl, "(core: b_i ~ c_{i+s mod n}, s = 0..t-1).  Small cases only.\n\n");
    long long okT = 0, badT = 0, okR = 0, badR = 0, okS = 0, badS = 0;
    for (int n = 2; n <= NT; ++n)
        for (int t = 1; t < n; ++t) {
            if (n % t || (n / t) % 2 == 0) continue;
            for (int m = 1; m <= MKT; ++m)
                for (int k = 1; k <= MKT; ++k) {
                    if (m % t && k % t) continue;
                    Labeling L = m % t == 0 ? familyT(m, n, t, k) : reverseLayers(familyT(k, n, t, m));
                    std::string why = verifyGraceful(L);
                    if (why.empty()) {
                        ++okT;
                        if (t >= 2 && n <= 12 && m <= 4 && k <= 4) printLabeling(fl, L, "[T]");
                    } else if (++badT < 20) std::fprintf(fs, "FAIL T m=%d n=%d t=%d k=%d: %s\n", m, n, t, k, why.c_str());
                }
        }
    for (int n = 3; n <= NR; ++n)
        for (int k = 1; k <= KR; ++k)
            for (int m = 1; m <= MR; ++m) {
                if (n % 4 == 2) {
                    Labeling L = familyR(m, n, k);
                    std::string why = verifyGraceful(L);
                    if (why.empty()) { ++okR; if (n <= 14 && m <= 3 && k <= 3) printLabeling(fl, L, "[R]"); }
                    else if (++badR < 20) std::fprintf(fs, "FAIL R m=%d n=%d k=%d: %s\n", m, n, k, why.c_str());
                } else if (n % 4 == 0 && (m % 2 == 0 || k % 2 == 0)) {
                    Labeling L = k % 2 == 0 ? familyS(m, n, k) : reverseLayers(familyS(k, n, m));
                    std::string why = verifyGraceful(L);
                    if (why.empty()) { ++okS; if (n <= 12 && m <= 3 && k <= 4) printLabeling(fl, L, "[S]"); }
                    else if (++badS < 20) std::fprintf(fs, "FAIL S m=%d n=%d k=%d: %s\n", m, n, k, why.c_str());
                }
            }
    std::fprintf(fs, "T : t|n, n/t odd, t|m or t|k   (n<=%d, m,k<=%d, all t) : ok=%lld fail=%lld\n", NT, MKT, okT, badT);
    std::fprintf(fs, "R : t=2, n=2 mod 4              (n<=%d, k<=%d, m<=%d)    : ok=%lld fail=%lld\n", NR, KR, MR, okR, badR);
    std::fprintf(fs, "S : t=2, n=0 mod 4, m or k even (n<=%d, k<=%d, m<=%d)    : ok=%lld fail=%lld\n", NR, KR, MR, okS, badS);
    std::fclose(fs); std::fclose(fl);
    std::printf("T ok=%lld fail=%lld | R ok=%lld fail=%lld | S ok=%lld fail=%lld\n", okT, badT, okR, badR, okS, badS);
    return (badT || badR || badS) ? 1 : 0;
}
