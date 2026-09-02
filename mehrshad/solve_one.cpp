// ============================================================================
//  solve_one.cpp   —   author: mehrshad
//
//  Finds ONE graceful labeling of the crown-core Ala graph for a given n
//  (or proves none exists under the fixed anchors), as fast as possible.
//
//  Techniques:  bitset label/diff sets, MRV variable ordering with degree
//  tie-break, full global forward checking after every assignment, and the
//  symmetry anchors  A = 0, u_0 = m,  u_1 < u_2 < ... < u_{n-1}.
//
//  Build:  g++ -O3 -std=c++20 -static solve_one.cpp -o solve_one
//  Run:    ./solve_one <n> [--all-check]
// ============================================================================
#include <bits/stdc++.h>
using namespace std;

static constexpr int LBITS = 2048;      // supports m up to 2047  (n up to ~44)
using Bits = bitset<LBITS>;

int n, m, V;
vector<vector<int>> adj;
vector<int> lab;                        // -1 = unassigned
Bits usedLab, usedDiff;
long long nodes = 0;

int uIdx(int i){ return 1 + i; }
int vIdx(int j){ return 1 + n + j; }
int Aidx(){ return 0; }
int Bidx(){ return 2*n+1; }

void buildGraph(){
    V = 2*n+2; adj.assign(V, {});
    auto add=[&](int a,int b){ adj[a].push_back(b); adj[b].push_back(a); };
    for(int i=0;i<n;i++) add(Aidx(), uIdx(i));
    for(int j=0;j<n;j++) add(Bidx(), vIdx(j));
    for(int i=0;i<n;i++) for(int j=0;j<n;j++) if(i!=j) add(uIdx(i), vIdx(j));
}

// order-symmetry lower/upper bound for u_1..u_{n-1}
void orderBounds(int vtx,int&lo,int&hi){
    lo=-1; hi=m+1;
    // vtx is u_i with 1<=i<=n-1 ?
    for(int i=1;i<n;i++){
        if(uIdx(i)==vtx){
            for(int k=1;k<n;k++){
                if(k==i||lab[uIdx(k)]==-1) continue;
                if(k<i) lo=max(lo,lab[uIdx(k)]);
                else    hi=min(hi,lab[uIdx(k)]);
            }
            return;
        }
    }
}
bool inOrder(int vtx){ for(int i=1;i<n;i++) if(uIdx(i)==vtx) return true; return false; }

bool legal(int vtx,int x){
    if(x<0||x>m||usedLab.test(x)) return false;
    if(inOrder(vtx)){ int lo,hi; orderBounds(vtx,lo,hi); if(x<=lo||x>=hi) return false; }
    Bits local;                                     // differences within this vertex
    for(int w: adj[vtx]) if(lab[w]!=-1){
        int d=abs(x-lab[w]);
        if(d<1||d>m||usedDiff.test(d)||local.test(d)) return false;
        local.set(d);
    }
    return true;
}

// domain size (capped) + emptiness, for MRV
int domainSize(int vtx,bool&empty){
    empty=true; int cnt=0;
    int lo=-1,hi=m+1; bool ord=inOrder(vtx); if(ord) orderBounds(vtx,lo,hi);
    for(int x=0;x<=m;x++){
        if(usedLab.test(x)) continue;
        if(ord&&(x<=lo||x>=hi)) continue;
        if(legal(vtx,x)){ empty=false; if(++cnt>=2) { /* keep counting for MRV */ } }
    }
    return cnt;
}

void assign(int vtx,int x,Bits&added){
    lab[vtx]=x; usedLab.set(x); added.reset();
    for(int w:adj[vtx]) if(lab[w]!=-1){ int d=abs(x-lab[w]); if(!added.test(d)){added.set(d); usedDiff.set(d);} }
}
void unassign(int vtx,int x,const Bits&added){ lab[vtx]=-1; usedLab.reset(x); usedDiff&=~added; }

// pick MRV vertex; return -1 if complete; set deadEnd if some vertex empty
int pickMRV(bool&deadEnd){
    deadEnd=false; int best=-1,bestSize=INT_MAX,bestDeg=-1;
    for(int vtx=0;vtx<V;vtx++){ if(lab[vtx]!=-1) continue;
        bool empty; int s=domainSize(vtx,empty);
        if(empty){ deadEnd=true; return vtx; }
        int deg=adj[vtx].size();
        if(s<bestSize||(s==bestSize&&deg>bestDeg)){ bestSize=s; bestDeg=deg; best=vtx; }
    }
    return best;
}

bool dfs(){
    bool dead; int vtx=pickMRV(dead);
    if(dead) return false;
    if(vtx==-1) return true;               // all assigned
    ++nodes;
    int lo=-1,hi=m+1; bool ord=inOrder(vtx); if(ord) orderBounds(vtx,lo,hi);
    for(int x=0;x<=m;x++){
        if(usedLab.test(x)) continue;
        if(ord&&(x<=lo||x>=hi)) continue;
        if(!legal(vtx,x)) continue;
        Bits added; assign(vtx,x,added);
        if(dfs()) return true;
        unassign(vtx,x,added);
    }
    return false;
}

bool verify(){
    Bits vs,ds; int ec=0;
    for(int i=0;i<V;i++){ if(lab[i]<0||lab[i]>m||vs.test(lab[i])) return false; vs.set(lab[i]); }
    for(int u=0;u<V;u++) for(int w:adj[u]) if(u<w){ ++ec; int d=abs(lab[u]-lab[w]); if(d<1||d>m||ds.test(d)) return false; ds.set(d); }
    if(ec!=m) return false;
    for(int d=1;d<=m;d++) if(!ds.test(d)) return false;
    return true;
}

int main(int argc,char**argv){
    if(argc<2){ fprintf(stderr,"usage: %s <n>\n",argv[0]); return 1; }
    n=atoi(argv[1]); m=n*n+n; buildGraph();
    if(m>=LBITS){ fprintf(stderr,"n too large\n"); return 1; }
    lab.assign(V,-1);
    lab[Aidx()]=0; usedLab.set(0);
    lab[uIdx(0)]=m; usedLab.set(m); usedDiff.set(m);   // A-u_0 diff = m

    auto t0=chrono::steady_clock::now();
    bool ok=dfs();
    auto t1=chrono::steady_clock::now();
    double secs=chrono::duration<double>(t1-t0).count();

    printf("n=%d  m=%d  |V|=%d  nodes=%lld  time=%.3fs  ->  %s\n",
           n,m,V,nodes,secs, ok?"GRACEFUL":"NO SOLUTION (under anchors)");
    if(ok){
        if(!verify()){ printf("  !!! internal error: verification failed\n"); return 2; }
        printf("  A = %d\n  u:",lab[Aidx()]);
        for(int i=0;i<n;i++) printf(" %d",lab[uIdx(i)]);
        printf("\n  v:");
        for(int j=0;j<n;j++) printf(" %d",lab[vIdx(j)]);
        printf("\n  B = %d\n",lab[Bidx()]);
    }
    return 0;
}
