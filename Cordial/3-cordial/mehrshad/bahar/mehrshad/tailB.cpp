// Conjecture B check over the FULL range n <= m < M(n) = 2n^2+11n+9 (and a few beyond), for larger n.
// Only rows with m >= T(s,pi) need checking (the NO side m < T is proven).  For each such (m, residue),
// search a T3 solution, trying q from the largest admissible downward (fast when YES).
#include "solver.h"
#include <thread>
#include <atomic>
const long long INF=(long long)4e18;
static bool t3(int n,int m,int q,int p,int dl,int De){ int L=n-q,u=m-p;
  for(int b=-(n-q);b<=n-q;b+=2) for(int c=-n;c<=n;c+=2) for(int g=c-q;g<=c+q;g+=2){ if(abs(g)>L) continue; int lo=abs(b+g)-L,hi=L-abs(b-g);
    for(int X=lo;X<=hi;X+=4){ long long rhs=De-X-(long long)p*q+(long long)c*(b+c-dl);
      if(b!=c){ if(rhs%(b-c)) continue; long long a=rhs/(b-c); if(llabs(a)<=u&&((a-u)%2==0)) return true; } else if(rhs==0) return true; } }
  return false; }
int main(int argc,char**argv){ int n1=atoi(argv[1]),n2=atoi(argv[2]);
  for(int n=n1;n<=n2;n++){ long long Mn=2LL*n*n+11LL*n+9; atomic<long long> checked(0),fails(0); atomic<long long> nx(n); vector<thread> th;
    for(int w=0;w<28;w++) th.emplace_back([&]{ for(;;){ long long m=nx++; if(m>=Mn) break;
      for(int t=0;t<3;t++){ long long k=100000000LL+t, N=m+2LL*n+k, E=(long long)n*(m+k+1);
        // D (divisor criterion); if false this row is NO (proven) -> skip
        bool D=false; for(auto [v1,dl]:balancedTargets(N)) for(auto [e1,De]:balancedTargets(E)){ long long K1=(long long)n*v1-e1; if(K1==0){D=true;continue;}
            for(int q=1;q<=n;q++){ if(K1%q) continue; long long j=K1/q; if(((j-(n-m-1))%2+2)%2) continue; if(j<=n+m-1) D=true; } }
        if(!D) continue; checked++;
        bool ok=false;
        for(auto [v1,dl]:balancedTargets(N)) { if(ok) break; for(auto [e1,De]:balancedTargets(E)){ if(ok) break; long long K1=(long long)n*v1-e1;
            if(K1==0){ ok=true; break; }
            for(int q=n;q>=1&&!ok;q--){ if(K1%q) continue; long long j=K1/q; if(((j-(n-m-1))%2+2)%2) continue; if(j>n+m-1) continue;
                int p=(int)((j-n+m+1)/2); if(t3(n,(int)m,q,p,dl,De)) ok=true; } } }
        if(!ok){ fails++; printf("COUNTEREXAMPLE? n=%d m=%lld t=%d\n",n,m,t); fflush(stdout); } } } });
    for(auto&x:th)x.join();
    printf("n=%3d: Conjecture B checked on %lld (m,residue) pairs with n<=m<M(n)=%lld: failures %lld\n",n,(long long)checked,Mn,(long long)fails); fflush(stdout); } }
