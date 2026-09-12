// ============================================================================
//  solve_block.cpp   —   author: mehrshad
//
//  Structured solver based on the shape of the verified n=7,8 labelings:
//     A = m
//     v_0..v_{n-2} = m-1, m-2, ..., m-(n-1)   (a consecutive block)
//     v_{n-1}      = one free "defect" value
//     u_0..u_{n-1}, B  = searched
//  (crown convention: u_i ~ v_j for i != j;  A ~ all u;  B ~ all v)
//
//  Because the v-block is fixed, each u_i is constrained by ~n-1 crown edges
//  the instant it is placed, so the search is small.  Prints a labeling if the
//  family contains one (independently verified).
//
//  Build:  g++ -O3 -std=c++20 -static solve_block.cpp -o solve_block
//  Run:    ./solve_block <n>
// ============================================================================
#include <bits/stdc++.h>
using namespace std;
static constexpr int LB=8192;
using Bits=bitset<LB>;

int n,m;
int A,B; vector<int> u,v;
Bits usedLab,usedDiff;
long long nodes=0; bool done=false;

bool tryDiffs(int x,const vector<int>&nb,Bits&added){
    added.reset();
    for(int y:nb){ int d=abs(x-y); if(d<1||d>m||usedDiff.test(d)||added.test(d)) return false; added.set(d); }
    usedDiff|=added; return true;
}
void placeB(){
    for(int x=1;x<m && !done;x++){ if(usedLab.test(x)) continue;
        Bits add; if(!tryDiffs(x,v,add)) continue; B=x; done=true; return; }
}
void placeVlast(){                        // v_{n-1}: neighbours = all u_j, j!=n-1
    if(done) return;
    vector<int> nb; for(int j=0;j<n-1;j++) nb.push_back(u[j]);
    for(int x=1;x<m && !done;x++){ if(usedLab.test(x)) continue;
        Bits add; if(!tryDiffs(x,nb,add)) continue;
        usedLab.set(x); v[n-1]=x; ++nodes; placeB();
        if(done) return; usedLab.reset(x); usedDiff&=~add; }
}
void placeU(int i){
    if(done) return;
    if(i==n){ placeVlast(); return; }
    // neighbours of u_i placed so far: A(=m), and v_j (j!=i) among the fixed block v_0..v_{n-2}
    vector<int> nb; nb.push_back(A);
    for(int j=0;j<n-1;j++) if(j!=i) nb.push_back(v[j]);   // v_{n-1} not placed yet
    for(int x=m-1;x>=0 && !done;x--){ if(usedLab.test(x)) continue;   // descending: large u first
        Bits add; if(!tryDiffs(x,nb,add)) continue;
        usedLab.set(x); u[i]=x; ++nodes; placeU(i+1);
        if(done) return; usedLab.reset(x); usedDiff&=~add; }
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
    n=atoi(argv[1]); m=n*n+n; if(m>=LB){ fprintf(stderr,"n too big\n"); return 1; }
    u.assign(n,-1); v.assign(n,-1);
    A=m; usedLab.set(m);
    for(int j=0;j<n-1;j++){ v[j]=m-1-j; usedLab.set(v[j]); }   // consecutive block
    auto t0=chrono::steady_clock::now();
    placeU(0);
    double secs=chrono::duration<double>(chrono::steady_clock::now()-t0).count();
    printf("n=%d m=%d nodes=%lld time=%.3fs -> %s\n",n,m,nodes,secs,
           done?"GRACEFUL (block family)":"none in block family");
    if(done){ if(!verify()){ printf("  !!! verify FAILED\n"); return 2; }
        printf("  A = %d\n  u:",A); for(int i=0;i<n;i++) printf(" %d",u[i]);
        printf("\n  v:"); for(int j=0;j<n;j++) printf(" %d",v[j]); printf("\n  B = %d\n",B); }
    return 0;
}
