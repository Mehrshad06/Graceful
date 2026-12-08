// stress_fast.cpp
// ---------------------------------------------------------------------------
// FAST independent counterexample hunt for 3-cordiality of Ala(m, G, v).
//
// Same idea as stress.cpp (simulated annealing directly on the concrete graph,
// every success re-verified edge-by-edge) but with INCREMENTAL cost updates:
// recolouring one vertex changes only its incident edges, and the two complete
// bipartite layers update in O(1) via the color-count vectors (conv = a cyclic
// shift), the core in O(t). So a move costs O(t) instead of O(mn+nt+nv).
// This makes it ~1-2 orders of magnitude faster and lets us push n much higher.
//
//   build:  g++ -O3 -march=native -std=c++17 -o stress_fast stress_fast.cpp
//   run:    ./stress_fast [nmax=30] [coresPer=6] [seed=1]
// ---------------------------------------------------------------------------
#include "ala_cordial.hpp"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <random>
#include <string>
#include <vector>

using std::array;
using std::vector;
static std::mt19937_64 RNG(1);

// ----- random simple t-regular bipartite core (adjacency lists) -------------
struct Core { int n, t; vector<vector<int>> rows, cols; }; // rows[b]=C-nbrs, cols[c]=B-nbrs
static Core randomCore(int n, int t) {
    vector<vector<char>> adj(n, vector<char>(n, 0));
    for (int r = 0; r < t; ++r) for (int b = 0; b < n; ++b) adj[b][(b + r) % n] = 1;
    std::uniform_int_distribution<int> U(0, n - 1);
    int swaps = 30 * n * t;
    for (int it = 0; it < swaps; ++it) {
        int b1 = U(RNG), b2 = U(RNG), c1 = U(RNG), c2 = U(RNG);
        if (b1 == b2 || c1 == c2) continue;
        if (!adj[b1][c1] || !adj[b2][c2] || adj[b1][c2] || adj[b2][c1]) continue;
        adj[b1][c1] = adj[b2][c2] = 0; adj[b1][c2] = adj[b2][c1] = 1;
    }
    Core g; g.n = n; g.t = t; g.rows.assign(n, {}); g.cols.assign(n, {});
    for (int b = 0; b < n; ++b) for (int c = 0; c < n; ++c) if (adj[b][c]) { g.rows[b].push_back(c); g.cols[c].push_back(b); }
    return g;
}

static inline int balCost(const int* c) { int lo = std::min({c[0],c[1],c[2]}), hi = std::max({c[0],c[1],c[2]}); int d = hi-lo-1; return d>0?d:0; }

// ----- fast simulated annealing with incremental E/V maintenance ------------
struct Solver {
    int m, n, v; const Core& g;
    vector<int> A, B, C, D;
    int alpha[3]{}, beta[3]{}, gam[3]{}, del[3]{}; // color counts of A,B,C,D
    int V[3]{}, E[3]{};                            // vertex- and edge-class vectors

    Solver(int m_, int n_, int v_, const Core& g_) : m(m_), n(n_), v(v_), g(g_),
        A(m_), B(n_), C(n_), D(v_) {}

    void recompute() {
        for (int i=0;i<3;++i) alpha[i]=beta[i]=gam[i]=del[i]=V[i]=E[i]=0;
        for (int x:A) ++alpha[x]; for (int x:B) ++beta[x];
        for (int x:C) ++gam[x];   for (int x:D) ++del[x];
        for (int i=0;i<3;++i) V[i]=alpha[i]+beta[i]+gam[i]+del[i];
        for (int a=0;a<m;++a) for (int b=0;b<n;++b) ++E[(A[a]+B[b])%3];
        for (int b=0;b<n;++b) for (int c: g.rows[b]) ++E[(B[b]+C[c])%3];
        for (int c=0;c<n;++c) for (int d=0;d<v;++d) ++E[(C[c]+D[d])%3];
    }
    inline int cost() const { return balCost(V)+balCost(E); }

    // dE for recolouring vertex (type,idx) old->nw, written into de[3].
    // type: 0=A,1=B,2=C,3=D. Reads current state; does NOT mutate.
    inline void deltaE(int type,int idx,int o,int nw,int de[3]) const {
        de[0]=de[1]=de[2]=0;
        auto shift=[&](const int* cnt,int y,int sgn){ for(int s=0;s<3;++s) de[s]+=sgn*cnt[(s-y+3)%3]; };
        if (type==0){ shift(beta,o,-1); shift(beta,nw,+1); }            // A-b: E_AB via beta
        else if (type==3){ shift(gam,o,-1); shift(gam,nw,+1); }         // D-c: E_CD via gamma
        else if (type==1){ shift(alpha,o,-1); shift(alpha,nw,+1);       // B: E_AB via alpha
            for(int c: g.rows[idx]){ --de[(o+C[c])%3]; ++de[(nw+C[c])%3]; } }
        else { shift(del,o,-1); shift(del,nw,+1);                       // C: E_CD via delta
            for(int b: g.cols[idx]){ --de[(B[b]+o)%3]; ++de[(B[b]+nw)%3]; } }
    }
    inline void apply(int type,int idx,int o,int nw,const int de[3]){
        for(int s=0;s<3;++s) E[s]+=de[s];
        --V[o]; ++V[nw];
        int* cnt = type==0?alpha : type==1?beta : type==2?gam : del;
        --cnt[o]; ++cnt[nw];
        (type==0?A:type==1?B:type==2?C:D)[idx]=nw;
    }

    bool anneal(int restarts,int iters){
        std::uniform_real_distribution<double> Uf(0,1);
        int total=m+2*n+v;
        for(int rs=0;rs<restarts;++rs){
            for(int& x:A) x=RNG()%3; for(int& x:B) x=RNG()%3;
            for(int& x:C) x=RNG()%3; for(int& x:D) x=RNG()%3;
            recompute();
            int cur=cost(); if(cur==0) return true;
            double T=2.0;
            for(int it=0; it<iters; ++it){
                T*=0.9997; if(T<0.02) T=0.02;
                int w=RNG()%total, type,idx;
                if(w<m){type=0;idx=w;} else if(w<m+n){type=1;idx=w-m;}
                else if(w<m+2*n){type=2;idx=w-m-n;} else {type=3;idx=w-m-2*n;}
                int o=(type==0?A:type==1?B:type==2?C:D)[idx];
                int nw=(o+1+(int)(RNG()%2))%3;
                int de[3]; deltaE(type,idx,o,nw,de);
                int nV0=V[0]-(o==0)+(nw==0), nV1=V[1]-(o==1)+(nw==1), nV2=V[2]-(o==2)+(nw==2);
                int vv[3]={nV0,nV1,nV2}, ee[3]={E[0]+de[0],E[1]+de[1],E[2]+de[2]};
                int nc=balCost(vv)+balCost(ee);
                if(nc<=cur || Uf(RNG)<std::exp((cur-nc)/T)){ apply(type,idx,o,nw,de); cur=nc; if(cur==0) return true; }
            }
        }
        return false;
    }
    void toLabeling(ala::Labeling& L) const {
        L.m=m;L.n=n;L.v=v; L.g.n=n;L.g.t=g.t; L.g.rows=g.rows;
        L.A=A;L.B=B;L.C=C;L.D=D;
    }
};

static void saveLabeling(FILE* Lf,const Core& g,const ala::Labeling& L,int ci,uint64_t seed,const char* verdict){
    ala::CheckResult r=ala::verify(L);
    fprintf(Lf,"m=%d, n=%d, v=%d, t=%d, core=random(seed=%llu,idx=%d): %s\n",L.m,L.n,L.v,g.t,(unsigned long long)seed,ci,verdict);
    fprintf(Lf,"  core (rows B, cols C): ");
    for(int i=0;i<g.n;++i){ std::string row(g.n,'0'); for(int c:g.rows[i]) row[c]='1'; fprintf(Lf,"%s%s",row.c_str(),i+1<g.n?" / ":"\n"); }
    fprintf(Lf,"  A="); for(int x:L.A) fprintf(Lf,"%d",x);
    fprintf(Lf," B="); for(int x:L.B) fprintf(Lf,"%d",x);
    fprintf(Lf," C="); for(int x:L.C) fprintf(Lf,"%d",x);
    fprintf(Lf," D="); for(int x:L.D) fprintf(Lf,"%d",x);
    fprintf(Lf,"\n  vertex classes=[%lld,%lld,%lld] edge classes=[%lld,%lld,%lld]\n\n",
            r.vertexCounts[0],r.vertexCounts[1],r.vertexCounts[2],r.edgeCounts[0],r.edgeCounts[1],r.edgeCounts[2]);
}

int main(int argc,char** argv){
    int nmax     = argc>=2?atoi(argv[1]):30;
    int coresPer = argc>=3?atoi(argv[2]):6;
    uint64_t seed= argc>=4?strtoull(argv[3],nullptr,10):1;
    RNG.seed(seed);

    char sname[128],lname[128];
    snprintf(sname,sizeof sname,"stress_results_seed%llu.txt",(unsigned long long)seed);
    snprintf(lname,sizeof lname,"stress_labelings_seed%llu.txt",(unsigned long long)seed);
    FILE* S=fopen(sname,"w"); FILE* Lf=fopen(lname,"w");
    if(!S||!Lf){ fprintf(stderr,"cannot open output files\n"); return 2; }
    fprintf(Lf,"INDEPENDENT 3-CORDIAL LABELINGS for Ala(m,G,v), random t-regular cores (FAST solver)\n");
    fprintf(Lf,"====================================================================================\n");
    fprintf(Lf,"Found by incremental simulated annealing on the concrete graph, each verified edge-by-edge.\n");
    fprintf(Lf,"f:V->{0,1,2}, edge color (f(u)+f(v)) mod 3; vertex & edge classes balanced within 1.\n");
    fprintf(Lf,"Cores are generic (non-circulant) t-regular bipartite graphs (seed=%llu).\n\n",(unsigned long long)seed);

    int mvs[][2]={{1,1},{1,2},{2,1},{2,2},{1,3},{3,1},{2,3},{5,4},{7,7}};
    const int NMV=sizeof(mvs)/sizeof(mvs[0]);
    long long tested=0,solved=0,flagged=0;
    printf("FAST STRESS HUNT (n up to %d, %d random cores per (n,t), seed=%llu)\n\n",nmax,coresPer,(unsigned long long)seed);

    for(int n=9;n<=nmax;++n){
        for(int t=2;t<=n-1;++t){
            for(int ci=0;ci<coresPer;++ci){
                Core g=randomCore(n,t);
                for(int k=0;k<NMV;++k){
                    int m=mvs[k][0],v=mvs[k][1];
                    Solver sv(m,n,v,g); ++tested;
                    bool ok=sv.anneal(6,30000);
                    if(!ok) ok=sv.anneal(30,100000);
                    ala::Labeling L; sv.toLabeling(L);
                    if(ok && ala::verify(L).ok){
                        ++solved;
                        fprintf(S,"m=%d, n=%d, v=%d, t=%d, core=random(seed=%llu,idx=%d): 3-CORDIAL\n",m,n,v,t,(unsigned long long)seed,ci);
                        saveLabeling(Lf,g,L,ci,seed,"3-CORDIAL");
                        continue;
                    }
                    ++flagged;
                    fprintf(S,"m=%d, n=%d, v=%d, t=%d, core=random(seed=%llu,idx=%d): NOT-FOUND (best-cost=%d)\n",m,n,v,t,(unsigned long long)seed,ci,sv.cost());
                    saveLabeling(Lf,g,L,ci,seed,"NOT-FOUND(best-effort labeling below)");
                    printf("!!! FLAG n=%d t=%d m=%d v=%d (core %d) best-cost=%d\n",n,t,m,v,ci,sv.cost());
                    printf("    core rows: "); for(int b=0;b<n;++b){ for(int c:g.rows[b]) printf("%d ",c); printf("/ "); } printf("\n"); fflush(stdout);
                }
            }
        }
        printf("n=%d done: tested=%lld solved=%lld flagged=%lld\n",n,tested,solved,flagged); fflush(stdout);
    }
    fprintf(S,"\nTOTAL=%lld  3-CORDIAL=%lld  NOT-FOUND=%lld\n",tested,solved,flagged);
    fclose(S); fclose(Lf);
    printf("\nDONE. tested=%lld solved=%lld flagged=%lld\n",tested,solved,flagged);
    printf("WROTE %s and %s\n",sname,lname);
    printf(flagged==0?"NO COUNTEREXAMPLE FOUND.\n":"SEE FLAGS ABOVE.\n");
    return flagged==0?0:1;
}
