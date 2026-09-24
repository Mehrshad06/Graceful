// For each n and m: largest k (<=KK) such that a witness with r>=1 exists; print k-2m.
#include "solver.h"
int main(int argc,char**argv){
  int n1=atoi(argv[1]),n2=atoi(argv[2]),KK=atoi(argv[3]);
  for(int n=n1;n<=n2;n++){ auto core=buildCore(n); vector<CoreEntry> c1; for(auto&e:core) if(e.r>=1) c1.push_back(e);
    printf("n=%2d:",n); int worst=-1000;
    for(int m=1;m<=KK/3;m+=(m<20?1:7)){ int best=-1; for(int k=KK;k>=m;k--) if(solveAla(m,n,k,c1,nullptr)){best=k;break;}
      printf(" m%d:%d",m,best-2*m); worst=max(worst,best-2*m);} printf("  | max(k-2m)=%d\n",worst); fflush(stdout);}
}
