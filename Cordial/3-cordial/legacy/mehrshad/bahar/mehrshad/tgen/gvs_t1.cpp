// cross-check: general profile solver (t=1, matching core) vs the independent t=1 solver of part I (solver.h)
#include "../solver.h"
#include "gcore.h"
int main(){ long long tot=0,dis=0; for(int n=1;n<=12;n++){ auto core=buildCore(n); auto P=gc::computeProfile(gc::matchingGraph(n));
  for(int m=1;m<=150;m++) for(int k=1;k<=150;k++){ bool a=solveAla(m,n,k,core,nullptr), b=gc::solveG(m,k,P); tot++; if(a!=b){dis++; if(dis<10) printf("DIS n=%d m=%d k=%d old=%d new=%d\n",n,m,k,a,b);} } }
 printf("compared %lld points, disagreements %lld\n",tot,dis); }
