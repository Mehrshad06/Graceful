// Print witness in count form: A=(x0,x1,x2) B-labels C-labels (matched) D=(w0,w1,w2)
#include "solver.h"
int main(int argc,char**argv){int n=atoi(argv[1]),m1=atoi(argv[2]),m2=atoi(argv[3]),k1=atoi(argv[4]),k2=atoi(argv[5]);auto core=buildCore(n);
 for(int m=m1;m<=m2;m++)for(int k=k1;k<=k2;k++){Witness w; if(!solveAla(m,n,k,core,&w)){printf("m=%d k=%d NO\n",m,k);continue;}
  auto L=buildLabeling(w); int x[3]={0},d[3]={0}; for(int v:L.A)x[v]++; for(int v:L.D)d[v]++;
  printf("m=%2d k=%2d (m+k)%%3=%d  A=(%d,%d,%d) pairs:",m,k,(m+k)%3,x[0],x[1],x[2]); for(int i=0;i<n;i++)printf("%d%d ",L.B[i],L.C[i]);
  printf(" D=(%d,%d,%d)\n",d[0],d[1],d[2]);}}
