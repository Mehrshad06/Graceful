// Diagnostic: for every NO instance, is the "cut equation" alone (V1 + E1 with bounds) solvable?
// E1*: q(2p+n-m-1) + r(2s+n-k-1) + 2mu = n*v1 - e1, p+q+r+s=v1.
#include "solver.h"
static bool e1only(int m,int n,int k){
    long long N=m+2LL*n+k,E=(long long)n*(m+k+1);
    auto VT=balancedTargets(N),ET=balancedTargets(E);
    for(auto [v1,dl]:VT)for(auto [e1,De]:ET)
    for(int q=0;q<=n;q++)for(int r=0;r<=n;r++)for(int mu=max(0,q+r-n);mu<=min(q,r);mu++)
    for(int p=0;p<=m;p++){int s=v1-p-q-r; if(s<0||s>k)continue;
        long long lhs=(long long)q*(2*p+n-m-1)+(long long)r*(2*s+n-k-1)+2*mu;
        if(lhs==(long long)n*v1-e1) return true;}
    return false;
}
int main(int argc,char**argv){
    int n1=atoi(argv[1]),n2=atoi(argv[2]),MK=atoi(argv[3]);
    long long no=0,e1fail=0;
    for(int n=n1;n<=n2;n++){auto core=buildCore(n);
      for(int m=1;m<=MK;m++)for(int k=m;k<=MK;k++){
        bool f=solveAla(m,n,k,core,nullptr), g=e1only(m,n,k);
        if(f&&!g)printf("IMPOSSIBLE m=%d n=%d k=%d\n",m,n,k);
        if(!f){no++; if(!g)e1fail++; else printf("DELTA-OBSTRUCTED m=%d n=%d k=%d\n",m,n,k);}
      }}
    printf("NO=%lld  of which cut-equation fails=%lld  (Delta-obstructed=%lld)\n",no,e1fail,no-e1fail);
}
