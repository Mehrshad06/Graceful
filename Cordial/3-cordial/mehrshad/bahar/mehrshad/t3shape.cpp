// For the max-q choice (m >= n, tail class YES by D), test which restricted solution shapes of T3 always exist.
// T3: a(b-c) = De - X - pq + c(b+c-dl), |a|<=u=m-p, a≡u; b≡n-q |b|<=n-q; c≡n |c|<=n; gamma, X per Lemma 5 (r=mu=0).
#include "solver.h"
struct Found{ bool any=false; bool shape[8]={}; };
static void t3(int n,int m,int q,int p,int dl,int De,Found& F){ int L=n-q,u=m-p;
  for(int b=-(n-q);b<=n-q;b+=2) for(int c=-n;c<=n;c+=2) for(int g=c-q;g<=c+q;g+=2){ if(abs(g)>L) continue; int lo=abs(b+g)-L,hi=L-abs(b-g);
    for(int X=lo;X<=hi;X+=4){ long long rhs=De-X-(long long)p*q+(long long)c*(b+c-dl); long long a; bool ok;
      if(b!=c){ if(rhs%(b-c)) continue; a=rhs/(b-c); ok=llabs(a)<=u&&((a-u)%2==0); } else { ok=(rhs==0); a=u; }
      if(!ok) continue; F.any=true;
      bool bext=(abs(b)==n-q), cext=(abs(c)==n), cnear=(abs(c)>=n-2), bnear=(abs(b)>=n-q-2);
      if(bext) F.shape[0]=true;
      if(cext) F.shape[1]=true;
      if(bext&&cext) F.shape[2]=true;
      if(bnear&&cnear) F.shape[3]=true;
      if(abs(b-c)<=2*q+2) F.shape[4]=true;
      if(X==L||X==-L) F.shape[5]=true;
      if(bext&&cnear) F.shape[6]=true;
      if(g==c-q||g==c+q) F.shape[7]=true; } } }
int main(int argc,char**argv){ int n1=atoi(argv[1]),n2=atoi(argv[2]); long long cases=0,cnt[8]={}; long long failAny=0;
  for(int n=n1;n<=n2;n++){ int MM=(2*n*n+n+2)/3+2*n+10;
    for(int m=n;m<=MM;m++) for(int t=0;t<3;t++){ long long k=6000000+t,N=m+2LL*n+k,E=(long long)n*(m+k+1);
      // best over targets: we need SOME target where max-q works; record shapes of the union
      Found U; bool anyT1=false;
      for(auto [v1,dl]:balancedTargets(N)) for(auto [e1,De]:balancedTargets(E)){ long long K1=(long long)n*v1-e1; if(K1<=0) continue;
        int bq=-1; for(int q=n;q>=1;q--){ if(K1%q) continue; long long j=K1/q; if(((j-(n-m-1))%2+2)%2) continue; if(j>n+m-1) continue; bq=q; break; }
        if(bq<0) continue; anyT1=true; int p=(int)((K1/bq-n+m+1)/2); Found F; t3(n,m,bq,p,dl,De,F);
        if(F.any){ U.any=true; for(int i=0;i<8;i++) U.shape[i]|=F.shape[i]; } }
      if(!anyT1) continue; cases++; if(!U.any) failAny++; for(int i=0;i<8;i++) if(U.shape[i]) cnt[i]++; } }
  const char* nm[8]={"|b|=n-q","|c|=n","both extreme","|b|>=n-q-2 & |c|>=n-2","|b-c|<=2q+2","X=±L","|b|=n-q & |c|>=n-2","gamma extreme"};
  printf("cases=%lld (fail=%lld)\n",cases,failAny); for(int i=0;i<8;i++) printf("  shape %-28s works in %lld cases (%s)\n",nm[i],cnt[i],cnt[i]==cases?"ALWAYS":"not always"); }
