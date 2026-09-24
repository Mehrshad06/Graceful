#define FAMILY_LIB
#include "family3.cpp"
// For middle-zone n: every uncovered YES in the band must be in a far-parity class (m even, k odd, blocked)
// and satisfy k >= 2m - 3n  (i.e. near/above the line k=2m); print min(k-2m) and any violation.
int main(int argc,char**argv){ for(int n: {9,11,15,17,21,23}){ auto core=buildCore(n); int T=2*n*n+4*n; long long cnt=0,viol=0; int mn=1<<30;
  for(int m=T;m<=T+36;m++) for(int k=m;k<=3*m;k++){ if(famAll(m,n,k,nullptr,nullptr,nullptr)) continue; if(!solveAla(m,n,k,core,nullptr)) continue;
     cnt++; bool blocked = (m%2==0 && k%2==1 && ((n%6==3 && (m+k)%6==3) || (n%6==5 && (m+k)%6==5)));
     mn=min(mn,k-2*m); if(!blocked) viol++; }
  printf("n=%d: uncovered YES=%lld  min(k-2m)=%d  not-in-far-parity-class=%lld\n",n,cnt,mn,viol);} }
