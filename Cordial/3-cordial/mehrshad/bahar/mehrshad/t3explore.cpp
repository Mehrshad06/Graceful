// Explore: when T1 holds (q,p from the divisor condition) and m >= n, which restricted shapes of the
// T3 solution always exist?  Shapes tested:
//  S1: b = -(n-q)  (all non-1 vertices of B labeled 2)
//  S2: S1 and c in {-n, -n+2, n-2, n}
//  S3: S1 and X = extreme (min or max of its range)
//  S4: b = -(n-q), c = -n+2z (any), gamma = c + q*sign... (any), X any, a any  == S1
#include "solver.h"
struct Sol{ bool any=false,s1=false,s2=false; };
static void t3(int n,int m,int q,int p,int dl,int De,Sol& S){
    int L=n-q, u=m-p;
    for(int b=-(n-q);b<=n-q;b+=2) for(int c=-n;c<=n;c+=2) for(int g=c-q;g<=c+q;g+=2){ if(abs(g)>L) continue;
        int lo=abs(b+g)-L, hi=L-abs(b-g);
        for(int X=lo;X<=hi;X+=4){ long long rhs=De-X-(long long)p*q+(long long)c*(b+c-dl); bool ok=false;
            if(b!=c){ if(rhs%(b-c)==0){ long long a=rhs/(b-c); ok = llabs(a)<=u && ((a-u)%2==0); } } else ok=(rhs==0);
            if(!ok) continue; S.any=true; if(b==-(n-q)){ S.s1=true; if(c==-n||c==-n+2||c==n-2||c==n) S.s2=true; } } } }
int main(int argc,char**argv){ int n1=atoi(argv[1]),n2=atoi(argv[2]); long long cases=0,c1=0,c2=0;
  for(int n=n1;n<=n2;n++){ int MM=(2*n*n+n+2)/3+2*n+10; long long base=6000000;
    for(int m=n;m<=MM;m++) for(int t=0;t<3;t++){ long long k=base+t, N=m+2LL*n+k, E=(long long)n*(m+k+1);
      for(auto [v1,dl]:balancedTargets(N)) for(auto [e1,De]:balancedTargets(E)){ long long K1=(long long)n*v1-e1;
        for(int q=1;q<=n;q++){ if(K1%q) continue; long long j=K1/q; if(((j-(n-m-1))%2+2)%2) continue; if(j<n-m-1||j>n+m-1) continue;
          int p=(int)((j-n+m+1)/2); Sol S; t3(n,m,q,p,dl,De,S); cases++; if(S.s1) c1++; if(S.s2) c2++;
          if(!S.any) printf("NO T3 SOLUTION n=%d m=%d q=%d p=%d dl=%d De=%d (u=%d)\n",n,m,q,p,dl,De,m-p); } } } }
  printf("T1-cases=%lld  solvable with b=-(n-q): %lld  with also c extreme: %lld\n",cases,c1,c2); }
