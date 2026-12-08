// For the max-q choice (m >= n, D true): does T3 have a solution with b - c = ±q (shape Q),
// or with b - c in {±q, ±(q+2), ±(q-2)} (shape Q2)?  Also report failures of shape Q with details.
#include "solver.h"
static int t3(int n,int m,int q,int p,int dl,int De,int mode){ int L=n-q,u=m-p; int found=0;
  for(int b=-(n-q);b<=n-q;b+=2) for(int c=-n;c<=n;c+=2){ int D=b-c;
    bool okShape = (mode==0) || (mode==1 && abs(abs(D)-q)==0) || (mode==2 && abs(abs(D)-q)<=2);
    if(!okShape) continue;
    for(int g=c-q;g<=c+q;g+=2){ if(abs(g)>L) continue; int lo=abs(b+g)-L,hi=L-abs(b-g);
      for(int X=lo;X<=hi;X+=4){ long long rhs=De-X-(long long)p*q+(long long)c*(b+c-dl);
        if(D!=0){ if(rhs%D) continue; long long a=rhs/D; if(llabs(a)<=u&&((a-u)%2==0)) return 1; } else if(rhs==0) return 1; } } }
  return 0; }
int main(int argc,char**argv){ int n1=atoi(argv[1]),n2=atoi(argv[2]); long long cases=0,okQ=0,okQ2=0; int shown=0;
  for(int n=n1;n<=n2;n++){ int MM=(2*n*n+n+2)/3+2*n+10;
    for(int m=n;m<=MM;m++) for(int t=0;t<3;t++){ long long k=6000000+t,N=m+2LL*n+k,E=(long long)n*(m+k+1);
      bool anyT1=false,aQ=false,aQ2=false;
      for(auto [v1,dl]:balancedTargets(N)) for(auto [e1,De]:balancedTargets(E)){ long long K1=(long long)n*v1-e1; if(K1<=0) continue;
        int bq=-1; for(int q=n;q>=1;q--){ if(K1%q) continue; long long j=K1/q; if(((j-(n-m-1))%2+2)%2) continue; if(j>n+m-1) continue; bq=q; break; }
        if(bq<0) continue; anyT1=true; int p=(int)((K1/bq-n+m+1)/2);
        if(t3(n,m,bq,p,dl,De,1)) aQ=true; if(t3(n,m,bq,p,dl,De,2)) aQ2=true; }
      if(!anyT1) continue; cases++; if(aQ) okQ++; if(aQ2) okQ2++;
      if(!aQ && shown<12){ shown++; printf("shape b-c=±q fails: n=%d m=%d t=%d\n",n,m,t);} } }
  printf("cases=%lld  shape |b-c|=q works: %lld   shape |b-c| in {q,q±2}: %lld\n",cases,okQ,okQ2); }
