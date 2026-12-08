#include "gcore.h"
using namespace gc;
int main(int argc,char**argv){ int n=atoi(argv[1]);
 for(int t=1;t<=n;t++){ auto Gs=enumerate(n,t); size_t mx=0,sum=0; auto t0=clock(); for(auto&G:Gs){auto P=computeProfile(G); mx=max(mx,P.el.size()); sum+=P.el.size();}
  printf("n=%d t=%d classes=%zu maxProf=%zu avg=%zu time=%.2fs\n",n,t,Gs.size(),mx,sum/Gs.size(),(double)(clock()-t0)/CLOCKS_PER_SEC); fflush(stdout);} }
