#include "solver.h"
int main(int argc,char**argv){int m=atoi(argv[1]),n=atoi(argv[2]),k=atoi(argv[3]);auto core=buildCore(n);Witness w;
 bool y=solveAla(m,n,k,core,&w); printf("m=%d n=%d k=%d : %s\n",m,n,k,y?"YES":"NO");
 if(y){printf(" p=%d q=%d r=%d s=%d | a=%d b=%d c=%d d=%d | mu=%d beta=%d gamma=%d X=%d\n",w.p,w.q,w.r,w.s,w.a,w.b,w.c,w.d,w.mu,w.beta,w.gamma,w.X);
  auto L=buildLabeling(w); array<int,3> vc,ec; bool ok=verifyLabeling(m,n,k,L,&vc,&ec);
  printf(" verified=%d  V=(%d,%d,%d) E=(%d,%d,%d)\n",ok,vc[0],vc[1],vc[2],ec[0],ec[1],ec[2]);}
 long long N=m+2LL*n+k,E=(long long)n*(m+k+1); printf(" N=%lld E=%lld targets:",N,E);
 for(auto [v1,dl]:balancedTargets(N))for(auto [e1,De]:balancedTargets(E))printf(" (v1=%d,dl=%d,e1=%d,De=%d,K1=%lld)",v1,dl,e1,De,(long long)n*v1-e1); printf("\n");}
