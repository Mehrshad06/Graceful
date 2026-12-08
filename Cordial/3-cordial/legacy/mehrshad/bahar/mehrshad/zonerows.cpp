// Exact computation of the zone for the finitely many rows Mrow <= m < m0 (m even, zone class, k odd,
// k-2m >= CLO).  Upper limit for k: Theorem 18 (if m >= n-1): NO for k > max(2m+7n, B(m));
// otherwise Theorem 6/7 (k >= K*): the class is NO (far parity), so K* suffices.
// Output: results/zone_rows_n<n>.txt  (for every row: list of NO k's in the zone)
//         summary line on stdout.
#include "solver.h"
#include <thread>
#include <atomic>
typedef long double LD;
int n;
static LD Bm(long long m){ LD K1=(LD)n*(2*n-1)/3, best=-1e30;
  for(int r=1;r<=n;r+=2) for(int q=r+1;q<=n;q++){ LD W=2*n-q-r, mu=r, den=(LD)r*(2*n+2*q-4*r);
    LD al=(W*(3*q-4*r)-3.0L*q*(q-r))/den;
    LD be=(6.0L*(q-r)*(2*(n-r)*W+2*(n-q-r+mu)-K1-(LD)(q+r)*(1-n)) - W*(6*K1+6.0L*q*(1-n)+2.0L*r*(3-7*n)+12.0L*r*(q+r)-12*mu))/(2*den);
    LD ga=(-3*K1+3.0L*q*(n-1)+(LD)r*(7*n-3)-6.0L*r*(q+r)+6*mu)/r;
    best=std::max(best,std::min(al*m+be,(LD)(3*q-4*r)/r*m+ga)); } return best; }
int main(int argc,char**argv){
    n=atoi(argv[1]); long long CLO=atoll(argv[2]), Mrow=atoll(argv[3]), m0=atoll(argv[4]);
    auto core=buildCore(n);
    vector<long long> ms; for(long long m=Mrow;m<m0;m++) if(m%2==0) ms.push_back(m);
    vector<vector<long long>> nos(ms.size()); vector<long long> kmaxv(ms.size());
    atomic<long long> calls(0),nocnt(0); atomic<int> nx(0); vector<thread> th;
    for(int w=0;w<28;w++) th.emplace_back([&]{ for(;;){ int i=nx++; if(i>=(int)ms.size()) break; long long m=ms[i];
        long long Kmax;
        if(m>=n-1) Kmax=std::max(2*m+7LL*n,(long long)floorl(Bm(m)));
        else { long long Kr=6LL*m*n+2LL*m+6LL*n*n+10LL*n+6; Kmax=std::max(Kr,2*m+4LL*n+3)+6; }
        kmaxv[i]=Kmax;
        for(long long k=std::max(2*m+CLO,1LL);k<=Kmax;k++){ if(k%2==0) continue; long long N=m+2LL*n+k,E=(long long)n*(m+k+1); if(N%3||E%3) continue;
            calls++; if(!solveAla((int)m,n,(int)k,core,nullptr)){ nos[i].push_back(k); nocnt++; } } } });
    for(auto&x:th)x.join();
    char fn[80]; snprintf(fn,80,"results/zone_rows_n%d.txt",n); FILE* f=fopen(fn,"w");
    fprintf(f,"Zone rows for n=%d: m even in [%lld,%lld), zone class (k odd, N≡E≡0 mod 3), k-2m>=%lld, k<=Kmax(m).\n",n,Mrow,m0,CLO);
    fprintf(f,"Points with k>Kmax are NOT 3-cordial (Theorem 18, or Theorems 6/7 for m<n-1). Listed: all NOT-3-cordial k in range.\n");
    for(size_t i=0;i<ms.size();i++){ fprintf(f,"m=%lld (Kmax=%lld): %zu NO:",ms[i],kmaxv[i],nos[i].size()); for(auto k:nos[i]) fprintf(f," %lld",k); fprintf(f,"\n"); }
    fclose(f);
    printf("n=%d rows [%lld,%lld): solver calls=%lld, NO points=%lld -> %s\n",n,Mrow,m0,(long long)calls,(long long)nocnt,fn);
}
