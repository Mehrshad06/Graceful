// Theorem 24 check: zone class (n≡3,5 mod 6, m even, k odd, N≡E≡0 mod 3).
//  n≡3: q=n/3, J=2n-1, range 5n-2<=k<=2m-n ;  n≡5: q=(2n-1)/3, J=n, range 2n+1<=k<=2m-1.
// Mirror of F_q: in D: x0=J zeros, p=(J+k+1-n)/2 ones, rest twos; in A: s=N/3-q-p ones, w0=N/3-J zeros, rest twos;
// B: all 2 except... (mirror: C gets q ones and n-q twos, B all 2).  Build and verify on the graph.
#include "solver.h"
int main(){ long long tested=0,bad=0;
  for(int n=3;n<=47;n+=2){ if(n%6==1) continue; int q,J; if(n%6==3){ q=n/3; J=2*n-1; } else { q=(2*n-1)/3; J=n; }
    for(int m=2;m<=260;m+=2) for(int k=1;k<=2*m;k+=2){ long long N=m+2LL*n+k,E=(long long)n*(m+k+1); if(N%3||E%3) continue;
      bool inR = (n%6==3)? (k>=5*n-2 && k<=2*m-n) : (k>=2*n+1 && k<=2*m-1); if(!inR) continue;
      long long v=N/3; long long p=(J+k+1-n)/2, x0=J, x2=k-p-x0, s=v-q-p, w0=v-J, w2=m-s-w0;
      tested++; if(x2<0||s<0||w0<0||w2<0){ bad++; if(bad<5) printf("negative n=%d m=%d k=%d\n",n,m,k); continue; }
      Labeling L; L.D.assign(x0,0); L.D.insert(L.D.end(),p,1); L.D.insert(L.D.end(),x2,2);   // D = "A" of mirrored family
      L.A.assign(w0,0); L.A.insert(L.A.end(),s,1); L.A.insert(L.A.end(),w2,2);
      L.C.assign(n,2); for(int i=0;i<q;i++) L.C[i]=1; L.B.assign(n,2);
      if(!verifyLabeling(m,n,k,L)){ bad++; if(bad<5) printf("verify fail n=%d m=%d k=%d\n",n,m,k);} } }
  printf("tested=%lld failures=%lld\n",tested,bad); }
