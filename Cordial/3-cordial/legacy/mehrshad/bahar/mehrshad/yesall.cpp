// For each n: is there any n for which NO graph is 3-cordial?  Check Ala(m,n,k) for small m,k.
#include "solver.h"
int main(){ for(int n=1;n<=40;n++){ auto core=buildCore(n); int yes=0,tot=0; for(int m=1;m<=6;m++)for(int k=m;k<=6;k++){tot++; if(solveAla(m,n,k,core,nullptr))yes++;}
  printf("n=%d: %d/%d YES (1<=m<=k<=6)\n",n,yes,tot);} }
