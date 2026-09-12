// ============================================================================
//  solve_block2.cpp   —   author: mehrshad
//
//  Same structured family as solve_block (A=m; v_0..v_{n-2}=m-1..m-(n-1) a
//  consecutive block; v_{n-1}, u_*, B free) but solved with MRV
//  (most-constrained vertex first) + forward checking.  With the block fixed,
//  every free vertex has a tiny domain, so this is fast and reliable.
//
//  Build:  g++ -O3 -std=c++20 -static solve_block2.cpp -o solve_block2
//  Run:    ./solve_block2 <n>
// ============================================================================
#include <bits/stdc++.h>
using namespace std;
static constexpr int LB=8192;
using Bits=bitset<LB>;

int n,m,V;
vector<vector<int>> adj;
vector<int> lab;                 // -1 = free
Bits usedLab, usedDiff;
long long nodes=0;

int Ai,Bi;
int uI(int i){return 1+i;} int vI(int j){return 1+n+j;}

bool legal(int vtx,int x,Bits&added){
    if(x<0||x>m||usedLab.test(x)) return false;
    added.reset();
    for(int w:adj[vtx]) if(lab[w]!=-1){ int d=abs(x-lab[w]);
        if(d<1||d>m||usedDiff.test(d)||added.test(d)) return false; added.set(d); }
    return true;
}
// domain size (early-out at cap), tracks emptiness
int domSize(int vtx,int cap,bool&empty){ empty=true; int c=0; Bits tmp;
    for(int x=0;x<=m;x++){ if(usedLab.test(x)) continue;
        if(legal(vtx,x,tmp)){ empty=false; if(++c>=cap) return c; } }
    return c; }

bool solve(){
    // MRV: pick free vertex with smallest domain; detect dead ends
    int best=-1,bestSize=INT_MAX;
    for(int vtx=0;vtx<V;vtx++){ if(lab[vtx]!=-1) continue;
        bool empty; int s=domSize(vtx,bestSize,empty);
        if(empty) return false;
        if(s<bestSize){ bestSize=s; best=vtx; if(s==1) break; } }
    if(best==-1) return true;           // all assigned -> solution
    int vtx=best; Bits added;
    for(int x=0;x<=m;x++){ if(usedLab.test(x)) continue;
        if(!legal(vtx,x,added)) continue;
        lab[vtx]=x; usedLab.set(x); usedDiff|=added; ++nodes;
        if(solve()) return true;
        lab[vtx]=-1; usedLab.reset(x); usedDiff&=~added; }
    return false;
}
bool verify(){
    Bits ds; int ec=0;
    for(int u=0;u<V;u++) for(int w:adj[u]) if(u<w){ int d=abs(lab[u]-lab[w]);
        if(d<1||d>m||ds.test(d)) return false; ds.set(d); ec++; }
    if(ec!=m) return false; for(int d=1;d<=m;d++) if(!ds.test(d)) return false;
    set<int> s(lab.begin(),lab.end()); return (int)s.size()==V;
}
int main(int argc,char**argv){
    if(argc<2){ fprintf(stderr,"usage:%s <n>\n",argv[0]); return 1; }
    n=atoi(argv[1]); m=n*n+n; V=2*n+2; if(m>=LB){ fprintf(stderr,"n too big\n"); return 1; }
    Ai=0; Bi=2*n+1; adj.assign(V,{}); lab.assign(V,-1);
    auto add=[&](int a,int b){ adj[a].push_back(b); adj[b].push_back(a); };
    for(int i=0;i<n;i++) add(Ai,uI(i));
    for(int j=0;j<n;j++) add(Bi,vI(j));
    for(int i=0;i<n;i++) for(int j=0;j<n;j++) if(i!=j) add(uI(i),vI(j));
    // fix the skeleton
    lab[Ai]=m; usedLab.set(m);
    for(int j=0;j<n-1;j++){ lab[vI(j)]=m-1-j; usedLab.set(m-1-j); }
    // seed the differences already implied by the fixed block among themselves + A
    // (recompute from scratch over fixed-fixed edges)
    for(int u=0;u<V;u++) for(int w:adj[u]) if(u<w && lab[u]!=-1 && lab[w]!=-1){
        int d=abs(lab[u]-lab[w]); usedDiff.set(d); }
    auto t0=chrono::steady_clock::now();
    bool ok=solve();
    double secs=chrono::duration<double>(chrono::steady_clock::now()-t0).count();
    printf("n=%d m=%d nodes=%lld time=%.3fs -> %s\n",n,m,nodes,secs,
           ok?"GRACEFUL (block family, MRV)":"none in block family");
    if(ok){ if(!verify()){ printf("  !!! verify FAILED\n"); return 2; }
        printf("  A = %d\n  u:",lab[Ai]); for(int i=0;i<n;i++) printf(" %d",lab[uI(i)]);
        printf("\n  v:"); for(int j=0;j<n;j++) printf(" %d",lab[vI(j)]); printf("\n  B = %d\n",lab[Bi]); }
    return 0;
}
