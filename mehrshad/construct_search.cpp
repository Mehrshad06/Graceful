// ============================================================================
//  construct_search.cpp   —   author: mehrshad
//
//  Searches the structured family that (provably) tiles the differences:
//     v_j = j                       (C-layer = {0,...,n-1})
//     B   = m = n^2+n               => B-edges = {n^2+1,...,n^2+n} (top block)
//     {u_0,...,u_{n-1}} = {n,2n,...,n^2}, assigned to indices by a permutation
//                                    sigma :  u_i = n * sigma(i)
//     A   chosen so that  {|A - n*k| : k=1..n} = {n*sigma(i) - i : i}
//
//  Under these choices the crown differences fill [1,n^2] except the n "holes"
//  {n*sigma(i) - i}, and the A-edges refill exactly those holes, so the whole
//  labeling is graceful.  We search A (O(m)) and, for each A, find a matching
//  sigma via bipartite matching (O(n^2)).  Prints sigma and A so the pattern
//  can be read off as a function of n.
//
//  Build:  g++ -O3 -std=c++20 -static construct_search.cpp -o construct_search
//  Run:    ./construct_search <n>
// ============================================================================
#include <bits/stdc++.h>
using namespace std;

int n,m;

int main(int argc,char**argv){
    if(argc<2){ fprintf(stderr,"usage:%s <n>\n",argv[0]); return 1; }
    n=atoi(argv[1]); m=n*n+n;

    vector<char> used(m+1,0);
    for(int j=0;j<n;j++) used[j]=1;              // v
    for(int k=1;k<=n;k++) used[n*k]=1;           // u values (multiples of n)
    used[m]=1;                                   // B

    // For a candidate A:  T = {|A - n*k| : k=1..n}.  Each hole h in T forces
    //   k(h) = ceil(h/n)  (which multiple n*k owns the interval containing h),
    //   t(h) = n*k(h) - h (the offset that was removed).
    // A member exists iff the k(h) are a permutation of {1..n} AND the t(h) a
    // permutation of {0..n-1}.  Index i is then the i-th hole, with
    //   sigma(i)=k(h_i)  (u_i = n*sigma(i)),   tau(i)=t(h_i)  (v_i = tau(i)).
    auto tryA=[&](int A, vector<int>&sigma, vector<int>&tau)->bool{
        vector<int> holes;
        for(int k=1;k<=n;k++){ int h=abs(A-n*k); if(h<1||h>n*n) return false; holes.push_back(h); }
        // distinct holes?
        { set<int> s(holes.begin(),holes.end()); if((int)s.size()!=n) return false; }
        vector<char> haveK(n+1,0), haveT(n,0);
        sigma.assign(n,0); tau.assign(n,0);
        for(int i=0;i<n;i++){ int h=holes[i]; int k=(h+n-1)/n; int t=n*k-h;
            if(k<1||k>n||t<0||t>=n) return false;
            if(haveK[k]||haveT[t]) return false; haveK[k]=haveT[t]=1;
            sigma[i]=k; tau[i]=t; }
        return true;
    };

    vector<int> sigma, tau;
    int foundA=-1;
    for(int A=1;A<=m;A++){ if(used[A]) continue; if(tryA(A,sigma,tau)){ foundA=A; break; } }

    if(foundA<0){ printf("n=%d : no member of this structured family found\n",n); return 0; }

    // build full labeling and VERIFY independently
    int A=foundA, B=m; vector<int> u(n), v(n);
    for(int i=0;i<n;i++){ u[i]=n*sigma[i]; v[i]=tau[i]; }

    // verify
    int V=2*n+2; set<int> alls; alls.insert(A); alls.insert(B);
    for(int i=0;i<n;i++) alls.insert(u[i]); for(int j=0;j<n;j++) alls.insert(v[j]);
    vector<int> dc(m+1,0); int ec=0; bool bad=false;
    auto E=[&](int a,int b){ int d=abs(a-b); if(d<1||d>m||dc[d]){bad=true;return;} dc[d]=1; ec++; };
    for(int i=0;i<n;i++) E(A,u[i]);
    for(int j=0;j<n;j++) E(B,v[j]);
    for(int i=0;i<n;i++) for(int j=0;j<n;j++) if(i!=j) E(u[i],v[j]);
    bool ok = !bad && ec==m && (int)alls.size()==V;
    for(int d=1;d<=m&&ok;d++) if(!dc[d]) ok=false;

    printf("n=%d m=%d -> %s%s\n",n,m, ok?"GRACEFUL":"BUILT-BUT-INVALID", ok?"":" (!)");
    printf("  A = %d   B = %d\n",A,B);
    printf("  sigma (u_i=n*sigma[i]):"); for(int i=0;i<n;i++) printf(" %d",sigma[i]);
    printf("\n  tau   (v_i=tau[i])    :"); for(int i=0;i<n;i++) printf(" %d",tau[i]);
    printf("\n  u:"); for(int i=0;i<n;i++) printf(" %d",u[i]);
    printf("\n  v:"); for(int j=0;j<n;j++) printf(" %d",v[j]); printf("\n");
    return ok?0:2;
}
