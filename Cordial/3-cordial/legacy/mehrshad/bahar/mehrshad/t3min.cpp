// For m >= n and the tail in a YES class, is T3 solvable with the q that gives the MINIMAL quotient J (per target)?
#include "solver.h"
static bool t3(int n,int m,int q,int p,int dl,int De){ int L=n-q,u=m-p;
  for(int b=-(n-q);b<=n-q;b+=2) for(int c=-n;c<=n;c+=2) for(int g=c-q;g<=c+q;g+=2){ if(abs(g)>L) continue; int lo=abs(b+g)-L,hi=L-abs(b-g);
    for(int X=lo;X<=hi;X+=4){ long long rhs=De-X-(long long)p*q+(long long)c*(b+c-dl);
      if(b!=c){ if(rhs%(b-c)) continue; long long a=rhs/(b-c); if(llabs(a)<=u&&((a-u)%2==0)) return true; } else if(rhs==0) return true; } }
  return false; }
int main(int argc,char**argv){ int n1=atoi(argv[1]),n2=atoi(argv[2]); long long cases=0,fail=0,failAll=0;
  for(int n=n1;n<=n2;n++){ int MM=(2*n*n+n+2)/3+2*n+10;
    for(int m=n;m<=MM;m++) for(int t=0;t<3;t++){ long long k=6000000+t,N=m+2LL*n+k,E=(long long)n*(m+k+1);
      bool anyT1=false, okMin=false, okAny=false;
      for(auto [v1,dl]:balancedTargets(N)) for(auto [e1,De]:balancedTargets(E)){ long long K1=(long long)n*v1-e1; if(K1<=0) continue;
        int bestq=-1; for(int q=n;q>=1;q--){ if(K1%q) continue; long long j=K1/q; if(((j-(n-m-1))%2+2)%2) continue; if(j>n+m-1) continue; bestq=q; break; }
        if(bestq<0) continue; anyT1=true; int p=(int)((K1/bestq-n+m+1)/2); if(t3(n,m,bestq,p,dl,De)) okMin=true; }
      if(!anyT1) continue; cases++; if(!okMin){ fail++; if(fail<8) printf("min-q fails: n=%d m=%d t=%d\n",n,m,t);} } }
  printf("cases with D true (m>=n): %lld ; min-J choice fails in %lld\n",cases,fail); }
