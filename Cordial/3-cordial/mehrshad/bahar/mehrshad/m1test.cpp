#include "solver.h"
// Claim: n>=15, 3∤n, m=1, k>=Kr(1,n), and k≡0 (mod 3) if n≡1 (mod 3), k≡2 (mod 3) if n≡2 (mod 3)  =>  NO.
int main(){ long long tot=0,bad=0; for(int n=15;n<=40;n++){ if(n%3==0) continue; auto core=buildCore(n);
  long long Kr=6LL*n+2+6LL*n*n+10LL*n+6; int t=(n%3==1)?0:2;
  for(long long k=Kr;k<Kr+40;k++){ if(k%3!=t) continue; tot++; if(solveAla(1,n,(int)k,core,nullptr)){ bad++; printf("counterexample n=%d k=%lld\n",n,k);} } }
  printf("tested %lld, counterexamples %lld\n",tot,bad); }
