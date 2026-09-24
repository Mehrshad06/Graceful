#define FAMILY_LIB
#include "family3.cpp"
// Zone class (n≡3,5 mod 6, m even, k odd, N≡E≡0): for lines k = 2m + c with c <= ctop (ctop=-n for n≡3, -1 for n≡5),
// does the explicit family F_q (or mirror) label every point with m >= mstart?  Report the smallest m from which
// all points on lines c in [ctop-60, ctop] are covered.
int main(){ for(int n: {9,11,15,17,21,23,27,29,33,35}){ int ctop=(n%6==3)?-n:-1; long long worst=0, cnt=0;
    for(int c=ctop-60;c<=ctop;c+=6){ // lines in the class: need c odd and 3m+2n+c ≡ 0 (mod 3) -> c ≡ -2n (mod 3); c step 6 keeps class
      if(((2*n+c)%3+3)%3) continue;
      long long lastFail=0; for(long long m=2;m<=6000;m+=2){ long long k=2*m+c; if(k<1) continue; if(!famAll((int)m,n,(int)k,nullptr,nullptr,nullptr)) lastFail=m; cnt++; }
      worst=max(worst,lastFail); }
    printf("n=%d ctop=%d: family covers all points on lines c in [ctop-60, ctop] for m > %lld\n",n,ctop,worst); } }
