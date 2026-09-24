// Empirical test of the lifting lemmas on explicit labelings.
#include "solver.h"
int main(){ long long tested[4]={0},fail=0;
 for(int n=1;n<=9;n++){ auto core=buildCore(n);
  vector<CoreEntry> cQ3,cR3,cQ0,cR0;
  for(auto&e:core){int t=e.b-e.c; if(e.q==0&&e.r>=1&&(abs(t)==e.r||abs(t)==3*e.r))cQ3.push_back(e);
    if(e.r==0&&e.q>=1&&(abs(t)==e.q||abs(t)==3*e.q))cR3.push_back(e); if(e.q==0)cQ0.push_back(e); if(e.r==0)cR0.push_back(e);}
  for(int m=1;m<=14;m++)for(int k=1;k<=14;k++){ Witness w;
   // L1: r=0 -> k+3 : add D labels 0,1,2
   if(solveAla(m,n,k,cR0,&w)){ auto L=buildLabeling(w); L.D.push_back(0);L.D.push_back(1);L.D.push_back(2);
      tested[0]++; if(!verifyLabeling(m,n,k+3,L)){fail++;printf("L1 fail %d %d %d\n",m,n,k);} }
   // L1': q=0 -> m+3 : add A labels 0,1,2
   if(solveAla(m,n,k,cQ0,&w)){ auto L=buildLabeling(w); L.A.push_back(0);L.A.push_back(1);L.A.push_back(2);
      tested[1]++; if(!verifyLabeling(m+3,n,k,L)){fail++;printf("L1' fail %d %d %d\n",m,n,k);} }
   // L3: q=0 -> (m+3,k+6): A gets 3 non-1 labels with sum-sign Da=-3r/(b-c); D gets 1,1,1 + 3 non-1 with Dd=-Da
   if(solveAla(m,n,k,cQ3,&w)){ int Da=-3*w.r/(w.b-w.c); auto L=buildLabeling(w);
      auto add3=[&](vector<int>&V,int D){ int z=(3+D)/2; for(int i=0;i<z;i++)V.push_back(0); for(int i=0;i<3-z;i++)V.push_back(2); };
      add3(L.A,Da); L.D.push_back(1);L.D.push_back(1);L.D.push_back(1); add3(L.D,-Da);
      tested[2]++; if(!verifyLabeling(m+3,n,k+6,L)){fail++;printf("L3 fail %d %d %d\n",m,n,k);} }
   // L3': r=0 -> (m+6,k+3)
   if(solveAla(m,n,k,cR3,&w)){ int Da=-3*w.q/(w.b-w.c); auto L=buildLabeling(w);
      auto add3=[&](vector<int>&V,int D){ int z=(3+D)/2; for(int i=0;i<z;i++)V.push_back(0); for(int i=0;i<3-z;i++)V.push_back(2); };
      L.A.push_back(1);L.A.push_back(1);L.A.push_back(1); add3(L.A,Da); add3(L.D,-Da);
      tested[3]++; if(!verifyLabeling(m+6,n,k+3,L)){fail++;printf("L3' fail %d %d %d\n",m,n,k);} }
  }}
 printf("tested L1=%lld L1'=%lld L3=%lld L3'=%lld   failures=%lld\n",tested[0],tested[1],tested[2],tested[3],fail);}
