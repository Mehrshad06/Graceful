// Family F_q with direct closed formulas (proof = direct edge counting, see report §9):
//   B: q vertices labeled 1, n-q labeled 2;  C: all labeled 2;  b_i -- c_i.
//   For balanced targets (v0,v1,v2) of N and (e0,e1,e2) of E, K1 = n*v1 - e1:
//     x0 = (n*v0 - e2)/q,  p = (K1 + q(m+1-n))/(2q),  x2 = m - p - x0      (labels 0,1,2 in A)
//     s  = v1 - q - p,     w0 = v0 - x0,             w2 = k - s - w0        (labels 1,0,2 in D)
//   If all six are non-negative integers, the labeling is 3-cordial.
//   Mirror: apply to Ala(k,n,m) and swap A<->D, B<->C.
// Usage: family3 n1 n2 [extra]   -> coverage report on the region m <= 2n^2+4n+extra, m <= k <= 2m+60
#include "solver.h"
#include <thread>
#include <atomic>
bool famF(int q,int m,int n,int k,Labeling* out){
    long long N=m+2LL*n+k, E=(long long)n*(m+k+1);
    for(auto [v1,dl]:balancedTargets(N)) for(auto [e1,De]:balancedTargets(E)){
        long long v0=(N-v1+dl)/2, e0=(E-e1+De)/2, e2=E-e1-e0; (void)e0;
        long long K1=(long long)n*v1-e1;
        long long nx0=(long long)n*v0-e2; if(nx0<0||nx0%q) continue; long long x0=nx0/q;
        long long tp=K1+(long long)q*(m+1-n); if(tp<0||tp%(2*q)) continue; long long p=tp/(2*q);
        long long x2=m-p-x0, s=v1-q-p, w0=v0-x0, w2=k-s-w0;
        if(x2<0||s<0||w0<0||w2<0) continue;
        if(out){ Labeling L; L.A.assign(x0,0); L.A.insert(L.A.end(),p,1); L.A.insert(L.A.end(),x2,2);
            L.B.assign(n,2); for(int i=0;i<q;i++) L.B[i]=1; L.C.assign(n,2);
            L.D.assign(w0,0); L.D.insert(L.D.end(),s,1); L.D.insert(L.D.end(),w2,2); *out=L; }
        return true; }
    return false; }
bool famAll(int m,int n,int k,Labeling* out,int* qq,int* mir){
    Labeling L;
    for(int q=1;q<=n;q++){
        if(famF(q,m,n,k,&L)){ if(out)*out=L; if(qq)*qq=q; if(mir)*mir=0; return true; }
        if(famF(q,k,n,m,&L)){ if(out){ Labeling M; M.A=L.D; M.D=L.A; M.B=L.C; M.C=L.B; *out=M; } if(qq)*qq=q; if(mir)*mir=1; return true; } }
    return false; }
#ifndef FAMILY_LIB
int main(int argc,char**argv){
    int n1=atoi(argv[1]),n2=atoi(argv[2]),extra=argc>3?atoi(argv[3]):36, KF=argc>4?atoi(argv[4]):2, KA=argc>5?atoi(argv[5]):60, M0=argc>6?atoi(argv[6]):1;
    for(int n=n1;n<=n2;n++){ auto core=buildCore(n); int T=2*n*n+4*n, MM=T+extra; int m0=(M0<0?T:M0);
        atomic<long long> yes(0),fam(0),bad(0),wrong(0); atomic<int> nx(m0); vector<thread> th; vector<vector<array<int,2>>> unc(28);
        for(int t=0;t<28;t++) th.emplace_back([&,t]{ for(;;){ int m=nx++; if(m>MM) break;
            for(int k=m;k<=KF*m+KA;k++){ Labeling L; bool f=famAll(m,n,k,&L,nullptr,nullptr);
                bool ex = f ? true : solveAla(m,n,k,core,nullptr);
                if(f){ fam++; yes++; if(!verifyLabeling(m,n,k,L)) bad++; }
                else if(ex){ yes++; unc[t].push_back({m,k}); } } } });
        for(auto&x:th)x.join();
        // uncovered YES with m>=T : report their offsets k-2m
        long long cntT=0; map<int,int> off; int maxm=0;
        for(auto&v:unc) for(auto&p:v){ maxm=max(maxm,p[0]); if(p[0]>=T){ cntT++; off[p[1]-2*p[0]]++; } }
        printf("n=%2d T=2n^2+4n=%d: YES=%lld family=%lld bad=%lld | uncovered YES: largest m=%d; with m>=T: %lld",n,T,(long long)yes,(long long)fam,(long long)bad,maxm,cntT);
        if(cntT){ printf("  offsets k-2m:"); int c=0; for(auto&[o,x]:off){ if(c++<8) printf(" %d(x%d)",o,x);} }
        printf("\n"); fflush(stdout); }
}
#endif
