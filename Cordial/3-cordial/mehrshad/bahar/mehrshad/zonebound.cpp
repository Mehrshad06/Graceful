// Zone upper edge (Theorem Z). Far-parity class: n odd, m even, k odd, N≡E≡0 (mod 3), k >= 2m+7n.
// Any solution has r odd >= 1 and r < q <= n, and then
//   k <= alpha(q,r)*m + beta(q,r)                 (from (R4),(R5) and |a|<=m-p ...)
//   k <= ((3q-4r)/r)*m + gamma(q,r)               (from p <= m)
// with (W = 2n-q-r, K1 = n(2n-1)/3, mu <= r):
//   alpha = [W(3q-4r) - 3q(q-r)] / [r(2n+2q-4r)]
//   beta  = {6(q-r)[2(n-r)W + 2(n-q-r+mu) - K1 - (q+r)(1-n)] - W[6K1 + 6q(1-n) + 2r(3-7n) + 12r(q+r) - 12mu]} / [2r(2n+2q-4r)]
//   gamma = [-3K1 + 3q(n-1) + r(7n-3) - 6r(q+r) + 6mu] / r
// B(m) = max over (q,r) of min(...).  Theorem: k > B(m) (and k>=2m+7n) => NOT 3-cordial.
// This program (1) checks the theorem against the exact solver, (2) prints the asymptotic slope alpha*(n).
#include "solver.h"
#include <thread>
#include <atomic>
typedef long double LD;
static LD Bm(int n,long long m,int* bq=nullptr,int* br=nullptr){
    LD K1=(LD)n*(2*n-1)/3, best=-1e30;
    for(int r=1;r<=n;r+=2) for(int q=r+1;q<=n;q++){ LD W=2*n-q-r, mu=r;
        LD den=(LD)r*(2*n+2*q-4*r);
        LD al=(W*(3*q-4*r)-3.0L*q*(q-r))/den;
        LD be=(6.0L*(q-r)*(2*(n-r)*W+2*(n-q-r+mu)-K1-(LD)(q+r)*(1-n)) - W*(6*K1+6.0L*q*(1-n)+2.0L*r*(3-7*n)+12.0L*r*(q+r)-12*mu))/(2*den);
        LD ga=(-3*K1+3.0L*q*(n-1)+(LD)r*(7*n-3)-6.0L*r*(q+r)+6*mu)/r;
        LD v=min(al*m+be, (LD)(3*q-4*r)/r*m+ga);
        if(v>best){best=v; if(bq)*bq=q; if(br)*br=r;} }
    return best; }
static LD alphaStar(int n){ LD best=-1e30; for(int r=1;r<=n;r+=2) for(int q=r+1;q<=n;q++){ LD W=2*n-q-r;
    LD al=(W*(3*q-4*r)-3.0L*q*(q-r))/((LD)r*(2*n+2*q-4*r)); LD s2=(LD)(3*q-4*r)/r; best=max(best,min(al,s2)); } return best; }
int main(int argc,char**argv){
    int MM=argc>1?atoi(argv[1]):200;
    for(int n: {3,5,9,11,15,17,21,23}){ auto core=buildCore(n); atomic<long long> viol(0),yes(0); atomic<int> nx(n); vector<thread> th;
        vector<long long> maxYes(MM+1,-1);
        for(int t=0;t<28;t++) th.emplace_back([&]{ for(;;){ int m=nx++; if(m>MM) break; if(m%2) continue;
            LD B=Bm(n,m); long long kmax=(long long)floorl(B)+40;
            for(long long k=2LL*m+7*n; k<=kmax; k++){ if(k%2==0) continue; long long N=m+2LL*n+k, E=(long long)n*(m+k+1); if(N%3||E%3) continue;
                if(solveAla(m,n,(int)k,core,nullptr)){ yes++; maxYes[m]=max(maxYes[m],k); if((LD)k>B) viol++; } } } });
        for(auto&x:th)x.join();
        // tightness: ratio of max YES k to B(m) for largest m checked
        LD worstGap=0; int mm=0; for(int m=MM-20;m<=MM;m++) if(maxYes[m]>0){ LD g=Bm(n,m)-maxYes[m]; if(g>worstGap){worstGap=g;mm=m;} }
        int bq,br; Bm(n,MM,&bq,&br);
        printf("n=%2d alpha*=%.4Lf (attained q=%d r=%d) | zone YES points with k>=2m+7n: %lld, violations of k<=B(m): %lld | at m~%d: B(m)-maxYES=%.1Lf\n",
            n,alphaStar(n),bq,br,(long long)yes,(long long)viol,mm,worstGap); fflush(stdout); }
    printf("alpha*(n) for larger n:"); for(int n: {27,29,33,35,51,99,201,1001}) printf(" n=%d:%.3Lf(%.3Lf n)",n,alphaStar(n),alphaStar(n)/n); printf("\n");
}
