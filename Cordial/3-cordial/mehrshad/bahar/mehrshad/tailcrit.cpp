// Theorem 21 check: for k >= K*(m,n), status == tail criterion:
//  exists target, q in [0,n], p in [0,m] with q(2p+n-m-1) = K1, and core (r=0, mu=0): b (|b|<=n-q, ≡n-q),
//  c (|c|<=n, ≡n), gamma (|gamma-c|<=q, |gamma|<=L=n-q, ≡L), X in [|b+gamma|-L, L-|b-gamma|] step 4,
//  and a (|a|<=m-p, a≡m-p) with  a(b-c) - c(b+c-delta) + X + pq = Delta.
#include "solver.h"
static bool tail(int m,int n,long long k){
    long long N=m+2LL*n+k, E=(long long)n*(m+k+1);
    for(auto [v1,dl]:balancedTargets(N)) for(auto [e1,De]:balancedTargets(E)){ long long K1=(long long)n*v1-e1;
        for(int q=0;q<=n;q++) for(int p=0;p<=m;p++){ if((long long)q*(2*p+n-m-1)!=K1) continue;
            int L=n-q;
            for(int b=-(n-q);b<=n-q;b+=2) for(int c=-n;c<=n;c+=2) for(int g=c-q;g<=c+q;g+=2){ if(abs(g)>L) continue;
                int lo=abs(b+g)-L, hi=L-abs(b-g);
                for(int X=lo;X<=hi;X+=4){
                    long long rhs=De-X-(long long)p*q+(long long)c*(b+c-dl);   // a(b-c) = rhs
                    if(b!=c){ if(rhs%(b-c)) continue; long long a=rhs/(b-c); if(llabs(a)<=m-p && ((a-(m-p))%2==0)) return true; }
                    else { if(rhs!=0) continue; if(m-p>=0) return true; } } } } }
    return false; }
int main(){ long long tested=0,bad=0;
  for(int n=1;n<=12;n++){ auto core=buildCore(n);
    for(int m=1;m<=40;m++){ long long Kr=6LL*m*n+2LL*m+6LL*n*n+10LL*n+6, Ks=max(Kr,2LL*m+4LL*n+3);
      for(long long k=Ks;k<Ks+6;k++){ tested++; bool ex=solveAla(m,n,(int)k,core,nullptr), tc=tail(m,n,k); if(ex!=tc){ bad++; if(bad<6) printf("mismatch n=%d m=%d k=%lld exact=%d tail=%d\n",n,m,k,ex,tc);} } } }
  printf("tested=%lld mismatches=%lld\n",tested,bad); }
