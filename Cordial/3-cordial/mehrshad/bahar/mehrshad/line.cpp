// Exact status along the line k = 2m + c, m even (far-parity classes), up to m<=MM.
#include "solver.h"
#include <thread>
#include <atomic>
int main(int argc,char**argv){ int n=atoi(argv[1]),c=atoi(argv[2]),MM=atoi(argv[3]); auto core=buildCore(n);
  vector<char> no(MM+1,0); atomic<int> nx(1); vector<thread> th;
  for(int t=0;t<28;t++) th.emplace_back([&]{ for(;;){int m=nx++; if(m>MM)break; int k=2*m+c; if(k<1)continue; no[m]=!solveAla(m,n,k,core,nullptr);} });
  for(auto&x:th)x.join();
  for(int r=0;r<6;r+=2){ printf("n=%d line k=2m%+d, m≡%d (mod 6): NO at m =",n,c,r); int cnt=0,last=0; for(int m=1;m<=MM;m++) if(m%6==r&&no[m]){cnt++; last=m; if(cnt<=40)printf(" %d",m);} printf("%s  (#NO=%d, last=%d)\n",cnt>40?" ...":"",cnt,last);} }
