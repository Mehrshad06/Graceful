// Which (m,k) in a small box have a witness with q=0 and r=0 (liftable in both m and k)?
#include "solver.h"
int main(int argc,char**argv){ int n=atoi(argv[1]),B=atoi(argv[2]);
  auto core=buildCore(n); vector<CoreEntry> c0; for(auto&e:core) if(e.q==0&&e.r==0) c0.push_back(e);
  vector<CoreEntry> cq; for(auto&e:core) if(e.q==0) cq.push_back(e);
  vector<CoreEntry> cr; for(auto&e:core) if(e.r==0) cr.push_back(e);
  printf("n=%d   legend: B = q=r=0 witness, Q = only q=0, R = only r=0, y = yes (other), . = NO\n     k:",n);
  for(int k=1;k<=B;k++)printf("%2d",k%100); printf("\n");
  for(int m=1;m<=B;m++){ printf("m=%3d ",m); for(int k=1;k<=B;k++){ Witness w; char ch='.';
      if(solveAla(m,n,k,c0,&w)){ ch='B'; if(!verifyLabeling(m,n,k,buildLabeling(w))) ch='!'; }
      else if(solveAla(m,n,k,cq,nullptr)&&solveAla(m,n,k,cr,nullptr)) ch='2';
      else if(solveAla(m,n,k,cq,nullptr)) ch='Q'; else if(solveAla(m,n,k,cr,nullptr)) ch='R';
      else if(solveAla(m,n,k,core,nullptr)) ch='y';
      printf(" %c",ch);} printf("\n"); }
}
