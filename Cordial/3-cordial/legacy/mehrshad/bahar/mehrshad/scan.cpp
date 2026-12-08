// Scan: print NO cases for n in [n1,n2], 1<=m,k<=MK (full square, not only m<=k).
#include "solver.h"
int main(int argc,char**argv){
    int n1=atoi(argv[1]), n2=atoi(argv[2]), MK=atoi(argv[3]);
    for(int n=n1;n<=n2;n++){ auto core=buildCore(n);
        for(int m=1;m<=MK;m++)for(int k=m;k<=MK;k++){ Witness w;
            if(!solveAla(m,n,k,core,&w)) printf("NO m=%d n=%d k=%d\n",m,n,k);
            else if(!verifyLabeling(m,n,k,buildLabeling(w))) printf("BADWITNESS m=%d n=%d k=%d\n",m,n,k);
        } fflush(stdout);}
}
