// gdep n t M : points (m,k) in [1,M]^2 where the answer depends on the core G
#include "gcore.h"
using namespace gc;
int main(int argc,char**argv){ int n=atoi(argv[1]),t=atoi(argv[2]),M=atoi(argv[3]);
 auto Gs=enumerateCached(n,t); vector<Profile> Ps; for(auto&G:Gs) Ps.push_back(computeProfile(G));
 int dep=0,maxm=0,maxk=0; string s;
 for(int m=1;m<=M;m++)for(int k=1;k<=M;k++){ string pat; bool any=false,all=true; for(auto&P:Ps){bool y=solveG(m,k,P); pat+=y?'Y':'n'; any|=y; all&=y;}
   if(any&&!all){dep++; maxm=max(maxm,m); maxk=max(maxk,k); if(s.size()<4000) s+="("+to_string(m)+","+to_string(k)+":"+pat+")";}}
 printf("n=%d t=%d classes=%zu  G-dependent points=%d  max m=%d max k=%d\n  %s\n",n,t,Gs.size(),dep,maxm,maxk,s.c_str()); }
