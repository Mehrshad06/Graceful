// Explicit families F_q (q = number of 1's in B), closed formulas:
//   B: q vertices labeled 1, n-q labeled 2;   C: all labeled 2;  each b_i matched to c_i.
//   targets (v0,v1,v2),(e0,e1,e2) balanced;  delta=v0-v2, Delta=e0-e2;  K1=n*v1-e1
//   p = (K1/q + m + 1 - n)/2,   R_q = 2n^2 - n*q - n + q + Delta + n*delta,   a = R_q/q - p
//   A: p ones, x2=(m-R_q/q)/2 twos, x0=m-p-x2 zeros
//   D: s=v1-p-q ones, d = delta + p - R_q/q + 2n - q  (#0-#2),  w0=(k-s+d)/2, w2=(k-s-d)/2
// Mirror (swap A<->D, B<->C) for the other side.
#include "solver.h"
#include <thread>
#include <atomic>
static bool famQ(int q,int m,int n,int k,Labeling* out){
    if(q<1||q>n) return false;
    long long N=m+2LL*n+k, E=(long long)n*(m+k+1);
    for(auto [v1,dl]:balancedTargets(N)) for(auto [e1,De]:balancedTargets(E)){
        long long K1=(long long)n*v1-e1; if(K1%q) continue;
        long long tp=K1/q+m+1-n; if(tp<0||(tp&1)) continue; long long p=tp/2; if(p>m) continue;
        long long Rq=2LL*n*n-(long long)n*q-n+q+De+(long long)n*dl; if(Rq%q) continue; long long T=Rq/q;
        if(m<T||((m-T)&1)) continue; long long x2=(m-T)/2, x0=m-p-x2; if(x0<0||x2<0) continue;
        long long s=v1-p-q; if(s<0||s>k) continue;
        long long d=dl+p-T+2LL*n-q, rest=k-s; if(llabs(d)>rest||((rest-d)&1)) continue;
        if(out){ Labeling L; L.A.assign(x0,0); L.A.insert(L.A.end(),p,1); L.A.insert(L.A.end(),x2,2);
            L.B.assign(n,2); for(int i=0;i<q;i++) L.B[i]=1; L.C.assign(n,2);
            L.D.assign((rest+d)/2,0); L.D.insert(L.D.end(),s,1); L.D.insert(L.D.end(),(rest-d)/2,2); *out=L; }
        return true; }
    return false; }
static bool famAny(int m,int n,int k,Labeling* out,int QM){
    Labeling L;
    for(int q=1;q<=QM;q++){ if(famQ(q,m,n,k,&L)){ if(out)*out=L; return true; }
        if(famQ(q,k,n,m,&L)){ if(out){ Labeling M; M.A=L.D; M.D=L.A; M.B=L.C; M.C=L.B; *out=M; } return true; } }
    return false; }
int main(int argc,char**argv){
    int n1=atoi(argv[1]),n2=atoi(argv[2]),MK=atoi(argv[3]),QM=atoi(argv[4]);
    for(int n=n1;n<=n2;n++){ auto core=buildCore(n);
        atomic<long long> fam(0),yes(0),bad(0),wrong(0); atomic<int> nx(1); vector<thread> th; vector<vector<pair<int,int>>> unc(28);
        for(int t=0;t<28;t++) th.emplace_back([&,t]{ for(;;){ int m=nx++; if(m>MK) break;
            for(int k=m;k<=MK;k++){ Labeling L; bool f=famAny(m,n,k,&L,QM); bool ex=solveAla(m,n,k,core,nullptr);
                if(ex) yes++; if(f){ fam++; if(!verifyLabeling(m,n,k,L)) bad++; if(!ex) wrong++; } else if(ex) unc[t].push_back({m,k}); } } });
        for(auto&x:th)x.join();
        // uncovered YES points with m >= 2n^2+4n (large region): count and a few examples
        long long big=0; string ex; int thr=2*n*n+4*n;
        for(auto&v:unc) for(auto&pr:v) if(pr.first>=thr){ big++; if(big<=6) ex+=" ("+to_string(pr.first)+","+to_string(pr.second)+")"; }
        printf("n=%2d: YES=%lld covered=%lld bad=%lld famNO=%lld | uncovered YES with m>=2n^2+4n=%d (k>=m): %lld%s\n",
            n,(long long)yes,(long long)fam,(long long)bad,(long long)wrong,thr,big,ex.c_str()); fflush(stdout); }
}
