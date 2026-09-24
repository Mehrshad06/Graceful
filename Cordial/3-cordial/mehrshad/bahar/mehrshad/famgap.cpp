#include "solver.h"
// same family as family.cpp (copied)
static bool familyQ1(int m,int n,int k){ long long N=m+2LL*n+k, E=(long long)n*(m+k+1);
  for(auto [v1,dl]:balancedTargets(N)) for(auto [e1,De]:balancedTargets(E)){ long long K1=(long long)n*v1-e1;
    long long tp=K1+m+1-n; if(tp<0||(tp&1)) continue; long long p=tp/2; if(p>m) continue;
    long long R=2LL*n*n-2LL*n+1+De+(long long)n*dl; if(m<R||((m-R)&1)) continue; long long x0=m-p-(m-R)/2; if(x0<0) continue;
    long long s=v1-p-1; if(s<0||s>k) continue; long long d=p+2LL*n-1+dl-R, rest=k-s; if(llabs(d)>rest||((rest-d)&1)) continue; return true;} return false; }
int main(int argc,char**argv){ int n=atoi(argv[1]); int B=atoi(argv[2]); auto core=buildCore(n);
  // classes (m mod 6, k mod 6) at large m,k: which are YES but not covered (neither Q1 nor mirror)
  for(int a=0;a<6;a++){ for(int b=0;b<6;b++){ int m=B+a, k=B+b+ (B/2); // generic middle point
      bool f=familyQ1(m,n,k)||familyQ1(k,n,m); bool ex=solveAla(m,n,k,core,nullptr);
      printf("%s", !ex?" NO ":(f?" F  ":" ?? ")); } printf("   <- m≡%d, k≡0..5\n",a); } }
