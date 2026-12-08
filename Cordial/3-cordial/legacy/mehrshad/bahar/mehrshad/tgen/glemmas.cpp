// glemmas n1 n2 : computational check of (i) complement duality  Pi(Gbar) = {(q,b,r,c,qr-mu,bc-X)}
// (ii) transpose  Pi(G^T) = {(r,c,q,b,mu,X)}, (iii) 0<->2 symmetry (q,-b,r,-c,mu,X),
// (iv) universal elements: (q,b,0,+-n,0,+-t b), (0,+-n,r,c,0,+-t c), (n,0,r,c,t r,0), (q,b,n,0,t q,0) in every Pi(G).
#include "gcore.h"
using namespace gc;
int main(int argc,char**argv){ int n1=atoi(argv[1]),n2=atoi(argv[2]); long long bad=0,checked=0;
 for(int n=n1;n<=n2;n++) for(int t=1;t<=n;t++){ auto Gs=enumerateCached(n,t);
  for(auto&G:Gs){ auto P=computeProfile(G); set<PT> S(P.el.begin(),P.el.end());
   // complement
   Graph H=G; uint32_t full=(1u<<n)-1; for(auto&r:H.rows) r^=full; H.t=n-t;
   if(t<n){ auto Q=computeProfile(H); set<PT> T; for(auto e:P.el) T.insert({e.q,e.b,e.r,e.c,e.q*e.r-e.mu,e.b*e.c-e.X}); set<PT> QS(Q.el.begin(),Q.el.end()); checked++; if(T!=QS){bad++; printf("complement FAIL n=%d t=%d\n",n,t);} }
   // transpose
   Graph GT; GT.n=n; GT.t=t; GT.rows.assign(n,0); for(int i=0;i<n;i++) for(int j=0;j<n;j++) if((G.rows[i]>>j)&1u) GT.rows[j]|=1u<<i;
   { auto Q=computeProfile(GT); set<PT> T; for(auto e:P.el) T.insert({e.r,e.c,e.q,e.b,e.mu,e.X}); set<PT> QS(Q.el.begin(),Q.el.end()); checked++; if(T!=QS){bad++; printf("transpose FAIL\n");} }
   // 0<->2
   for(auto e:P.el){ checked++; if(!S.count({e.q,-e.b,e.r,-e.c,e.mu,e.X})){bad++; printf("swap FAIL\n"); break;} }
   // universal
   for(int q=0;q<=n;q++) for(int b=-(n-q);b<=n-q;b+=2) for(int sg=-1;sg<=1;sg+=2){ checked+=2;
      if(!S.count({q,b,0,sg*n,0,sg*t*b})){bad++; printf("univ C-const FAIL n=%d t=%d\n",n,t);} if(!S.count({0,sg*n,q,b,0,sg*t*b})){bad++; printf("univ B-const FAIL\n");} }
   for(int r=0;r<=n;r++) for(int c=-(n-r);c<=n-r;c+=2){ checked+=2; if(!S.count({n,0,r,c,t*r,0})){bad++;printf("univ B1 FAIL\n");} if(!S.count({r,c,n,0,t*r,0})){bad++;printf("univ C1 FAIL\n");} }
  } printf("n=%d t=%d ok so far (bad=%lld)\n",n,t,bad); fflush(stdout);}
 printf("checked %lld, failures %lld\n",checked,bad); }
