// Tail analysis for all rows: compare the exact tail criterion (Theorem 21: T1+T2+T3) with the
// pure divisor criterion D:  exists target and 1<=q<=n with q | K1, j=K1/q ≡ n-m-1 (mod 2), n-m-1 <= j <= n+m-1
// (plus q=0 allowed iff K1=0).  Report, per n, the largest m where they differ (m1(n)), and the list of
// rows m (up to MMAX) whose tail has a NO residue.
#include "solver.h"
#include <thread>
#include <atomic>
static bool tailT3(int m,int n,long long k){   // exact Theorem 21 criterion
    long long N=m+2LL*n+k, E=(long long)n*(m+k+1);
    for(auto [v1,dl]:balancedTargets(N)) for(auto [e1,De]:balancedTargets(E)){ long long K1=(long long)n*v1-e1;
        for(int q=0;q<=n;q++){ long long p2; // 2p = K1/q - n + m + 1
            if(q==0){ if(K1!=0) continue; } else { if(K1%q) continue; }
            for(int p=0;p<=m;p++){ if((long long)q*(2*p+n-m-1)!=K1) continue;
                int L=n-q;
                for(int b=-(n-q);b<=n-q;b+=2) for(int c=-n;c<=n;c+=2){
                    // X range over gamma: union of [|b+g|-L, L-|b-g|] step 4 from |b+g|-L
                    for(int g=c-q;g<=c+q;g+=2){ if(abs(g)>L) continue; int lo=abs(b+g)-L, hi=L-abs(b-g);
                        for(int X=lo;X<=hi;X+=4){ long long rhs=De-X-(long long)p*q+(long long)c*(b+c-dl);
                            if(b!=c){ if(rhs%(b-c)) continue; long long a=rhs/(b-c); if(llabs(a)<=m-p&&((a-(m-p))%2==0)) return true; }
                            else if(rhs==0) return true; } } } } } }
    return false; }
static bool divD(int m,int n,long long k){
    long long N=m+2LL*n+k, E=(long long)n*(m+k+1);
    for(auto [v1,dl]:balancedTargets(N)) for(auto [e1,De]:balancedTargets(E)){ long long K1=(long long)n*v1-e1;
        if(K1==0) return true;
        for(int q=1;q<=n;q++){ if(K1%q) continue; long long j=K1/q; if(((j-(n-m-1))%2+2)%2) continue; if(j<n-m-1||j>n+m-1) continue; return true; } }
    return false; }
int main(int argc,char**argv){ int n1=atoi(argv[1]),n2=atoi(argv[2]);
  for(int n=n1;n<=n2;n++){ int MM=(2*n*n+n+2)/3+2*n+10;   // beyond (2n^2+n+2)/3 + ... the tail is always YES? (checked below)
    vector<int> bad(MM+1,0), diff(MM+1,0); atomic<int> nx(1); vector<thread> th;
    for(int w=0;w<28;w++) th.emplace_back([&]{ for(;;){ int m=nx++; if(m>MM) break; long long base=6000000;
        for(int t=0;t<3;t++){ long long k=base+t; bool a=tailT3(m,n,k), d=divD(m,n,k); if(!a) bad[m]|=1<<t; if(a!=d) diff[m]=1; } } });
    for(auto&x:th)x.join();
    int lastDiff=0; for(int m=1;m<=MM;m++) if(diff[m]) lastDiff=m;
    int lastBad=0; string rows; for(int m=1;m<=MM;m++) if(bad[m]){ lastBad=m; if(rows.size()<400) rows+=" "+to_string(m); }
    printf("n=%2d: tail-NO rows up to m=%d (checked to %d): last=%d; exact vs divisor-criterion differ for m<=%d | rows:%s\n",n,MM,MM,lastBad,lastDiff,rows.c_str());
    fflush(stdout); } }
