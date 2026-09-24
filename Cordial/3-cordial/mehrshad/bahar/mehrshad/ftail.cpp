// In the tail (k -> infinity) the family F_q works iff (I1) q | n v0 - e2, (I2) q | K1 and K1/q ≡ m+1-n (mod 2),
// and x2 >= 0 :  m >= p + x0  with p=(K1/q+m+1-n)/2, x0=(n v0-e2)/q.  (s,w0,w2 >= 0 automatically for large k)
// Compare with the divisor criterion D (true tail status for m>=n by Conjecture B / verified) : for which m does
// "some F_q works" == D ?  Report per n the largest m where D holds but no F_q works.
#include "solver.h"
int main(int argc,char**argv){ int n1=atoi(argv[1]),n2=atoi(argv[2]);
  for(int n=n1;n<=n2;n++){ int MM=(2*n*n+n+2)/3+2*n+10; long long lastGap=-1; long long gaps=0;
    for(int m=n;m<=MM;m++) for(int t=0;t<3;t++){ long long k=6000000+t,N=m+2LL*n+k,E=(long long)n*(m+k+1);
      bool D=false,F=false;
      for(auto [v1,dl]:balancedTargets(N)) for(auto [e1,De]:balancedTargets(E)){ long long K1=(long long)n*v1-e1;
        long long v0=(N-v1+dl)/2, e0=(E-e1+De)/2, e2=E-e1-e0; long long X0=(long long)n*v0-e2;
        if(K1==0) D=true;
        for(int q=1;q<=n;q++){ if(K1%q) continue; long long j=K1/q; if(((j-(n-m-1))%2+2)%2) continue; if(j<=n+m-1) D=true;
          if(X0%q==0){ long long p=(j+m+1-n)/2, x0=X0/q; if(p>=0 && m>=p+x0) F=true; } } }
      if(D&&!F){ gaps++; lastGap=m; } }
    printf("n=%2d: cases where D holds but no F_q works: %lld, last such m=%lld (M(n)=%d, n^2=%d)\n",n,gaps,lastGap,2*n*n+11*n+9,n*n); } }
