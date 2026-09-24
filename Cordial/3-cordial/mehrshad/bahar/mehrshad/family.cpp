// Explicit labeling family "Q1" (and its mirror), constructed by closed formulas:
//   B: b_1 = 1, b_2..b_n = 2        C: all 2         (so q=1, r=0, core pairs (1,2),(2,2),...,(2,2))
//   targets: balanced (v0,v1,v2) of N, (e0,e1,e2) of E;  delta=v0-v2, Delta=e0-e2
//   K1 = n*v1 - e1,  p = (K1+m+1-n)/2,  R = 2n^2-2n+1+Delta+n*delta
//   A: p ones, (m-R)/2 twos, the rest zeros
//   D: s = v1-p-1 ones, d = p+2n-1+delta-R  (#0 - #2 in D)
// Mirror: apply the same to Ala(k,n,m) and swap A<->D, B<->C.
// This program checks, for every (m,n,k) in a range, whether the family applies, builds the labeling,
// verifies it on the graph, and compares with the exact answer.
#include "solver.h"
#include <thread>
#include <atomic>
// returns true and fills L if the Q1 family applies to Ala(m,n,k)
static bool familyQ1(int m,int n,int k,Labeling* out){
    long long N=m+2LL*n+k, E=(long long)n*(m+k+1);
    for(auto [v1,dl]:balancedTargets(N)) for(auto [e1,De]:balancedTargets(E)){
        long long K1=(long long)n*v1-e1;
        long long tp=K1+m+1-n; if(tp<0||(tp&1)) continue; long long p=tp/2; if(p>m) continue;
        long long R=2LL*n*n-2LL*n+1+De+(long long)n*dl;
        if(m<R || ((m-R)&1)) continue;
        long long x2=(m-R)/2, x0=m-p-x2; if(x0<0) continue;
        long long s=v1-p-1; if(s<0||s>k) continue;
        long long d=p+2LL*n-1+dl-R; long long rest=k-s; if(llabs(d)>rest || ((rest-d)&1)) continue;
        long long w0=(rest+d)/2, w2=(rest-d)/2;
        if(out){ Labeling L; L.A.assign(x0,0); L.A.insert(L.A.end(),p,1); L.A.insert(L.A.end(),x2,2);
            L.B.assign(n,2); L.B[0]=1; L.C.assign(n,2);
            L.D.assign(w0,0); L.D.insert(L.D.end(),s,1); L.D.insert(L.D.end(),w2,2); *out=L; }
        return true;
    }
    return false;
}
static bool familyAny(int m,int n,int k,Labeling* out,int* which){
    Labeling L;
    if(familyQ1(m,n,k,&L)){ if(out)*out=L; if(which)*which=1; return true; }
    if(familyQ1(k,n,m,&L)){ if(out){ Labeling M; M.A=L.D; M.D=L.A; M.B=L.C; M.C=L.B; *out=M; } if(which)*which=2; return true; }
    return false;
}
int main(int argc,char**argv){
    int n1=atoi(argv[1]),n2=atoi(argv[2]),MK=atoi(argv[3]);
    for(int n=n1;n<=n2;n++){ auto core=buildCore(n);
        atomic<long long> fam(0),yes(0),bad(0),wrong(0),famFar(0); vector<pair<int,int>> uncovered;
        atomic<int> nx(1); vector<thread> th; vector<vector<pair<int,int>>> unc(28);
        for(int t=0;t<28;t++) th.emplace_back([&,t]{ for(;;){ int m=nx++; if(m>MK) break;
            for(int k=m;k<=MK;k++){ Labeling L; int w; bool f=familyAny(m,n,k,&L,&w); bool ex=solveAla(m,n,k,core,nullptr);
                if(ex) yes++;
                if(f){ fam++; if(!verifyLabeling(m,n,k,L)) bad++; if(!ex) wrong++; }
                else if(ex) unc[t].push_back({m,k}); } } });
        for(auto&x:th)x.join();
        // smallest M such that every YES with m,k>=M is covered
        int worstMin=0; for(auto&v:unc) for(auto&pr:v) worstMin=max(worstMin,min(pr.first,pr.second));
        printf("n=%2d: YES=%lld  covered by family=%lld  (verified bad=%lld, family-but-NO=%lld)  every YES with min(m,k)>%d is covered\n",
            n,(long long)yes,(long long)fam,(long long)bad,(long long)wrong,worstMin);
        fflush(stdout);
    }
}
