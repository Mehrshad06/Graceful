// Complete, computer-assisted classification of Ala(m, M_n, k) for one fixed n.
//
// Output theorem:  (m,n,k) is NOT 3-equitable  <=>  m in R and k in NO(m),  or  k in R and m in NO(k),
// where R is a finite set of "exceptional rows" and each NO(m) = finite set  ∪  {k >= K*(m): k mod 3 in T(m)}.
//
// Proof ingredients (all proved in the text):
//   * lifting lemmas L1, L1', L3, L3'  -> every (m,k) outside the finite box and outside rows/cols R is YES;
//   * the finite box is checked exactly;
//   * for a row m in R, r=0 is forced once k >= Kr(m) = 6mn+2m+6n^2+10n+6, and then the status is
//     3-periodic in k for k >= K*(m) = max(Kr, 2m+4n+3)   (periodicity theorem)  -> row computed exactly
//     for k < K*+3.
// Symmetry (m <-> k) is used for columns.
#include "solver.h"
#include <thread>
#include <mutex>
#include <atomic>
int n; vector<CoreEntry> core, cQ3, cR3, cQ0, cR0;
static bool has(int m,int k,const vector<CoreEntry>& c){ Witness w; if(!solveAla(m,n,k,c,&w)) return false;
    if(!verifyLabeling(m,n,k,buildLabeling(w))){fprintf(stderr,"BAD WITNESS %d %d %d\n",m,n,k);exit(1);} return true; }
template<class F> void parfor(int lo,int hi,F f){ int T=28; atomic<int> nx(lo); vector<thread> th;
    for(int t=0;t<T;t++) th.emplace_back([&]{ for(;;){int i=nx++; if(i>hi)break; f(i);} }); for(auto&x:th)x.join(); }
int main(int argc,char**argv){
    n=atoi(argv[1]); int S=argc>2?atoi(argv[2]):120; const char* outp=argc>3?argv[3]:nullptr;
    core=buildCore(n);
    for(auto&e:core){ int t=e.b-e.c;
        if(e.q==0&&e.r>=1&&(abs(t)==e.r||abs(t)==3*e.r)) cQ3.push_back(e);
        if(e.r==0&&e.q>=1&&(abs(t)==e.q||abs(t)==3*e.q)) cR3.push_back(e);
        if(e.q==0) cQ0.push_back(e); if(e.r==0) cR0.push_back(e); }
    FILE* out = outp? fopen(outp,"w") : stdout;
    // ---- 1. cone bases.  By symmetry an r0L3' base at (m,k) <=> q0L3 base at (k,m); we search q0L3 only.
    map<pair<int,int>,pair<int,int>> qb; mutex mu;
    for(int s=2;s<=2*S && qb.size()<18;s++){
        vector<pair<int,int>> pts; for(int m=1;m<s;m++){int k=s-m; if(m<=S&&k<=S&&!qb.count({m%3,k%6})) pts.push_back({m,k});}
        vector<char> ok(pts.size(),0);
        parfor(0,(int)pts.size()-1,[&](int i){ ok[i]=has(pts[i].first,pts[i].second,cQ3); });
        for(size_t i=0;i<pts.size();i++) if(ok[i]&&!qb.count({pts[i].first%3,pts[i].second%6})) qb[{pts[i].first%3,pts[i].second%6}]=pts[i];
    }
    if(qb.size()<18){ fprintf(out,"n=%d: only %zu/18 cone classes have bases within S=%d -> this n is not handled by classify\n",n,qb.size(),S); return 0; }
    // r0L3' base for class (m%6=a, k%3=b) = transpose of q0L3 base for class (k%3=b, m%6=a)
    int M1=0,K0=0,Mc=0,Kc=0;
    for(int a=0;a<6;a++)for(int b=0;b<6;b++){ auto q=qb[{a%3,b}]; auto rt=qb[{b%3,a}];
        int m0=q.first,k0=q.second,m1=rt.second,k1=rt.first;
        M1=max(M1,m1); K0=max(K0,k0);
        Mc=max(Mc,(4*m0-2*k0+2*k1-m1)/3+1); Kc=max(Kc,(4*k1-2*m1+2*m0-k0)/3+1); }
    int L=max(M1,K0);            // rows/cols below L need their own lift (or are exceptional)
    // ---- 2. rows m<L: r=0 base in every residue?  (columns by symmetry)
    set<int> R; map<int,int> rowLift;
    vector<int> need(L+1,0);
    parfor(1,L-1,[&](int m){ int worst=0; for(int t=0;t<3;t++){ int kr=-1; for(int k=1;k<=6*S;k++) if(k%3==t&&has(m,k,cR0)){kr=k;break;}
            if(kr<0){worst=-1;break;} worst=max(worst,kr);} need[m]=worst; });
    for(int m=1;m<L;m++){ if(need[m]<0) R.insert(m); else rowLift[m]=need[m]; }
    int KR=0; for(auto&[m,kr]:rowLift) KR=max(KR,kr);
    int B=max({Mc,Kc,L,KR})+3;
    // ---- 3. exact box check (points outside rows/cols of R); NO found -> add to R and iterate
    for(;;){ vector<pair<int,int>> pts; for(int m=1;m<=B;m++)for(int k=m;k<=B;k++) if(!R.count(m)&&!R.count(k)) pts.push_back({m,k});
        vector<char> ok(pts.size(),0); parfor(0,(int)pts.size()-1,[&](int i){ ok[i]=has(pts[i].first,pts[i].second,core); });
        bool added=false; for(size_t i=0;i<pts.size();i++) if(!ok[i]){ R.insert(pts[i].first); added=true; }
        if(!added) break; }
    // ---- 4. exact rows for m in R
    fprintf(out,"CLASSIFICATION n=%d   (cone bases in all 36 classes; lift bound L=%d; box [1,%d]^2 checked)\n",n,L,B);
    fprintf(out,"exceptional rows R = {"); for(int m:R) fprintf(out," %d",m); fprintf(out," }\n");
    vector<int> Rv(R.begin(),R.end()); vector<string> res(Rv.size());
    parfor(0,(int)Rv.size()-1,[&](int i){ int m=Rv[i];
        long long Kr=6LL*m*n+2LL*m+6LL*n*n+10LL*n+6; long long Ks=max(Kr,2LL*m+4LL*n+3);
        vector<char> no(Ks+6,0); for(long long k=1;k<=Ks+5;k++) no[k]=!solveAla(m,n,(int)k,core,nullptr);
        // tail residues
        string tail; for(int t=0;t<3;t++){ long long k=Ks; while(k%3!=t)k++; if(no[k]) tail+=char('0'+t); }
        // compress: for each residue class, find smallest k0 such that all k>=k0 in class are NO up to Ks+5 (only if tail)
        string s; char buf[64];
        int first[3]={-1,-1,-1};
        for(int t=0;t<3;t++) if(tail.find(char('0'+t))!=string::npos){ long long k=Ks+5; while(k%3!=t)k--; long long k0=k; while(k0-3>=1&&no[k0-3]) k0-=3; first[t]=(int)k0; }
        vector<long long> iso; for(long long k=1;k<=Ks+5;k++) if(no[k]){ int t=k%3; if(first[t]>=0&&k>=first[t]) continue; iso.push_back(k);}
        s="  row m="+to_string(m)+":  NO for k in {"; for(auto k:iso){snprintf(buf,64," %lld",k); s+=buf;} s+=" }";
        for(int t=0;t<3;t++) if(first[t]>=0){ snprintf(buf,64,"  U {k>=%d, k≡%d (mod 3)}",first[t],t); s+=buf; }
        snprintf(buf,64,"   [periodic from K*=%lld, computed to %lld]",Ks,Ks+5); s+=buf; res[i]=s; });
    for(auto&s:res) fprintf(out,"%s\n",s.c_str());
    fprintf(out,"All other (m,k) are 3-equitable.  (Status is symmetric in m<->k.)\n");
    if(out!=stdout) fclose(out);
}
