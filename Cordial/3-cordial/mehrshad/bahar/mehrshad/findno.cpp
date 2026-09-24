// For each n in [n1,n2], exhibit one explicit NO instance (m,n,k) (searching small m, large k).
#include "solver.h"
int main(int argc,char**argv){ int n1=atoi(argv[1]),n2=atoi(argv[2]);
  for(int n=n1;n<=n2;n++){ auto core=buildCore(n); bool found=false;
    for(int m=1;m<=6&&!found;m++) for(int k=3000;k<3006&&!found;k++) if(!solveAla(m,n,k,core,nullptr)){ printf("n=%d: NO at (m,k)=(%d,%d)\n",n,m,k); found=true; }
    for(int m=1;m<=60&&!found;m++) for(int k=m;k<=300&&!found;k++) if(!solveAla(m,n,k,core,nullptr)){ printf("n=%d: NO at (m,k)=(%d,%d)\n",n,m,k); found=true; }
    if(!found) printf("n=%d: no NO found in search\n",n); fflush(stdout);} }
