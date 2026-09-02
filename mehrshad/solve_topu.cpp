// ============================================================================
//  solve_topu.cpp   —   author: mehrshad
//
//  Tests the structured family suggested by the enumerated small solutions:
//     A = 0
//     u-layer = the top block  {n^2+1, ..., n^2+n}  (assigned to indices by a
//               permutation) -> the A-edges are exactly {n^2+1,...,n^2+n}.
//               n consecutive labels span ALL residues mod n, so the residue
//               obstruction (see ANALYSIS.md) does NOT apply.
//     v-layer, B  = searched.  Each v_j is constrained by its n-1 crown edges
//               the instant the u-layer is fixed, so the search is small.
//
//  Prints a graceful labeling of this family if one exists (and verifies it).
//
//  Build:  g++ -O3 -std=c++20 -static solve_topu.cpp -o solve_topu
//  Run:    ./solve_topu <n>
// ============================================================================
#include <bits/stdc++.h>
using namespace std;
static constexpr int LB=8192;
using Bits=bitset<LB>;

int n,m,nn;                     // nn = n^2
int A=0,B; vector<int> u,v;
Bits usedLab,usedDiff;
long long nodes=0; bool done=false;

bool tryDiffs(int x,const vector<int>&nb,Bits&added){
    added.reset();
    for(int y:nb){ int d=abs(x-y); if(d<1||d>m||usedDiff.test(d)||added.test(d)) return false; added.set(d); }
    usedDiff|=added; return true;
}

void placeB(){
    for(int x=1;x<=nn && !done;x++){ if(usedLab.test(x)) continue;
        Bits add; if(!tryDiffs(x,v,add)) continue;
        B=x; done=true; return; }
}
void placeV(int j){
    if(done) return;
    if(j==n){ placeB(); return; }
    // crown neighbours already placed = all u_i with i!=j
    vector<int> nb; nb.reserve(n-1); for(int i=0;i<n;i++) if(i!=j) nb.push_back(u[i]);
    for(int x=1;x<=nn && !done;x++){ if(usedLab.test(x)) continue;
        Bits add; if(!tryDiffs(x,nb,add)) continue;
        usedLab.set(x); v[j]=x; ++nodes;
        placeV(j+1);
        if(done) return;
        usedLab.reset(x); usedDiff&=~add; }
}
int uLo;                                  // lower bound for u labels (window)
void placeU(int i){                       // assign u labels from [uLo, m]
    if(done) return;
    if(i==n){ placeV(0); return; }
    // require u descending to break the index-permutation symmetry among u's
    int hi = (i==0)? m : u[i-1]-1;
    for(int x=hi;x>=uLo && !done;x--){ if(usedLab.test(x)) continue;
        int d=abs(0-x);                   // A-edge diff = x
        if(d<1||d>m||usedDiff.test(d)) continue;
        usedLab.set(x); usedDiff.set(d); u[i]=x; ++nodes;
        placeU(i+1);
        if(done) return;
        usedLab.reset(x); usedDiff.reset(d); }
}

bool verify(){
    vector<int> L; L.push_back(A); L.push_back(B);
    for(int i=0;i<n;i++) L.push_back(u[i]); for(int j=0;j<n;j++) L.push_back(v[j]);
    set<int> s(L.begin(),L.end()); if((int)s.size()!=2*n+2) return false;
    Bits ds; int ec=0;
    auto E=[&](int a,int b){ int d=abs(a-b); if(d<1||d>m||ds.test(d)){ec=-1;return;} ds.set(d); ec++; };
    for(int i=0;i<n;i++) E(A,u[i]);
    for(int j=0;j<n;j++) E(B,v[j]);
    for(int i=0;i<n;i++) for(int j=0;j<n;j++) if(i!=j) E(u[i],v[j]);
    if(ec!=m) return false;
    for(int d=1;d<=m;d++) if(!ds.test(d)) return false;
    return true;
}

int main(int argc,char**argv){
    if(argc<2){ fprintf(stderr,"usage:%s <n>\n",argv[0]); return 1; }
    n=atoi(argv[1]); m=n*n+n; nn=n*n; if(m>=LB){ fprintf(stderr,"n too big\n"); return 1; }
    int win = argc>2? atoi(argv[2]) : 0;   // extra window below the top block
    uLo = nn+1 - win; if(uLo<1) uLo=1;
    u.assign(n,-1); v.assign(n,-1);
    usedLab.set(0);                       // A=0
    auto t0=chrono::steady_clock::now();
    placeU(0);
    double secs=chrono::duration<double>(chrono::steady_clock::now()-t0).count();
    printf("n=%d m=%d nodes=%lld time=%.3fs -> %s\n",n,m,nodes,secs,
           done?"GRACEFUL (top-block-u family)":"none in top-block-u family");
    if(done){ if(!verify()){ printf("  !!! verify FAILED\n"); return 2; }
        printf("  A = %d\n  u:",A); for(int i=0;i<n;i++) printf(" %d",u[i]);
        printf("\n  v:"); for(int j=0;j<n;j++) printf(" %d",v[j]); printf("\n  B = %d\n",B); }
    return 0;
}
