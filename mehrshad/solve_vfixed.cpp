// ============================================================================
//  solve_vfixed.cpp   —   author: mehrshad
//
//  Searches for a graceful labeling of the crown-core Ala graph under the
//  ansatz  v_j = j  (the C-layer takes labels 0,1,...,n-1).  Only the n+2
//  vertices  u_0..u_{n-1}, A, B  are searched, each u_i is constrained by its
//  n-1 crown edges the moment it is placed, so the search is tiny and fast.
//
//  If a solution exists in this family it is found almost instantly, and its
//  structure is a good candidate for a general construction.
//
//  Build:  g++ -O3 -std=c++20 -static solve_vfixed.cpp -o solve_vfixed
//  Run:    ./solve_vfixed <n>
// ============================================================================
#include <bits/stdc++.h>
using namespace std;
static constexpr int LB=4096;
using Bits=bitset<LB>;

int n,m;
int A,B; vector<int> u,v;
Bits usedLab, usedDiff;
long long nodes=0; bool done=false;

// try to add differences of x against a list of already-placed labels
bool tryDiffs(int x,const vector<int>&nb,Bits&added){
    added.reset();
    for(int y:nb){ int d=abs(x-y); if(d<1||d>m||usedDiff.test(d)||added.test(d)) return false; added.set(d); }
    usedDiff|=added; return true;
}

void placeB(){
    vector<int> nb=v;                        // B ~ all v_j
    for(int x=n;x<=m && !done;x++){ if(usedLab.test(x)) continue;
        Bits add; if(!tryDiffs(x,nb,add)) continue;
        B=x; done=true; return;              // first hit: all m diffs placed & distinct
    }
}
void placeA(){
    vector<int> nb=u;                        // A ~ all u_i
    for(int x=n;x<=m && !done;x++){ if(usedLab.test(x)) continue;
        Bits add; if(!tryDiffs(x,nb,add)) continue;
        usedLab.set(x); A=x; ++nodes;
        placeB();
        if(done) return;
        usedLab.reset(x); usedDiff&=~add;
    }
}
void placeU(int i){
    if(done) return;
    if(i==n){ placeA(); return; }
    // crown neighbours of u_i already placed = all v_j with j!=i
    vector<int> nb; nb.reserve(n-1); for(int j=0;j<n;j++) if(j!=i) nb.push_back(v[j]);
    for(int x=n;x<=m && !done;x++){ if(usedLab.test(x)) continue;
        Bits add; if(!tryDiffs(x,nb,add)) continue;
        usedLab.set(x); u[i]=x; ++nodes;
        placeU(i+1);
        if(done) return;
        usedLab.reset(x); usedDiff&=~add;
    }
}

bool verify(){
    // rebuild and check
    vector<int> allLab; allLab.push_back(A); allLab.push_back(B);
    for(int i=0;i<n;i++) allLab.push_back(u[i]);
    for(int j=0;j<n;j++) allLab.push_back(v[j]);
    set<int> s(allLab.begin(),allLab.end()); if((int)s.size()!=2*n+2) return false;
    Bits ds; int ec=0;
    auto E=[&](int a,int b){ int d=abs(a-b); if(d<1||d>m||ds.test(d)) {ec=-1;return;} ds.set(d); ec++; };
    for(int i=0;i<n;i++) E(A,u[i]);
    for(int j=0;j<n;j++) E(B,v[j]);
    for(int i=0;i<n;i++) for(int j=0;j<n;j++) if(i!=j) E(u[i],v[j]);
    if(ec!=m) return false;
    for(int d=1;d<=m;d++) if(!ds.test(d)) return false;
    return true;
}

int main(int argc,char**argv){
    if(argc<2){ fprintf(stderr,"usage:%s <n>\n",argv[0]); return 1; }
    n=atoi(argv[1]); m=n*n+n; if(m>=LB){ fprintf(stderr,"n too big\n"); return 1; }
    u.assign(n,-1); v.assign(n,0);
    for(int j=0;j<n;j++){ v[j]=j; usedLab.set(j); }
    auto t0=chrono::steady_clock::now();
    placeU(0);
    double secs=chrono::duration<double>(chrono::steady_clock::now()-t0).count();
    printf("n=%d m=%d nodes=%lld time=%.3fs -> %s\n",n,m,nodes,secs, done?"GRACEFUL (v_j=j family)":"none in v_j=j family");
    if(done){ if(!verify()){ printf("  !!! verify FAILED\n"); return 2; }
        printf("  A = %d\n  u:",A); for(int i=0;i<n;i++) printf(" %d",u[i]);
        printf("\n  v:"); for(int j=0;j<n;j++) printf(" %d",v[j]); printf("\n  B = %d\n",B); }
    return 0;
}
