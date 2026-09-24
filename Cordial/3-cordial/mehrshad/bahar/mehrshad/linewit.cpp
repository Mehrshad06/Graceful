#include "solver.h"
int main(int argc,char**argv){ int n=atoi(argv[1]),c=atoi(argv[2]),m1=atoi(argv[3]),m2=atoi(argv[4]); auto core=buildCore(n);
 map<string,int> types;
 for(int m=m1;m<=m2;m+=2){ int k=2*m+c; Witness w; if(!solveAla(m,n,k,core,&w)) continue;
   char buf[200]; snprintf(buf,200,"q=%d r=%d mu=%d b=%d c=%d X=%d",w.q,w.r,w.mu,w.b,w.c,w.X); types[buf]++; }
 for(auto&[s,c]:types) printf("%5d  %s\n",c,s.c_str()); }
