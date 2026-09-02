// ============================================================================
//  anneal2.cpp   —   author: mehrshad
//
//  Fast min-conflicts / iterated-local-search for a graceful labeling of the
//  crown-core Ala graph.  Zero-allocation O(deg) incremental primitives.
//  Finds a labeling quickly when the graph is graceful; cannot prove
//  non-existence.
//
//  Build:  g++ -O3 -std=c++20 -static anneal2.cpp -o anneal2
//  Run:    ./anneal2 <n> [seed] [timeLimitSec]
// ============================================================================
#include <bits/stdc++.h>
using namespace std;

int n,m,V;
vector<pair<int,int>> edges;
vector<vector<int>> adj;
vector<int> lab, dc; vector<char> used; int cost;

inline void setLabel(int a,int L){
    used[lab[a]]=0;
    for(int w:adj[a]){ int d=abs(lab[a]-lab[w]); if(dc[d]>1)cost--; dc[d]--; }
    lab[a]=L; used[L]=1;
    for(int w:adj[a]){ int d=abs(L-lab[w]); dc[d]++; if(dc[d]>1)cost++; }
}
inline void swapLabels(int a,int b){
    for(int w:adj[a]){ int d=abs(lab[a]-lab[w]); if(dc[d]>1)cost--; dc[d]--; }
    for(int w:adj[b]){ if(w==a)continue; int d=abs(lab[b]-lab[w]); if(dc[d]>1)cost--; dc[d]--; }
    swap(lab[a],lab[b]);
    for(int w:adj[a]){ int d=abs(lab[a]-lab[w]); dc[d]++; if(dc[d]>1)cost++; }
    for(int w:adj[b]){ if(w==a)continue; int d=abs(lab[b]-lab[w]); dc[d]++; if(dc[d]>1)cost++; }
}
int fullCost(){ fill(dc.begin(),dc.end(),0); for(auto&e:edges) dc[abs(lab[e.first]-lab[e.second])]++;
    int c=0; for(int d=1;d<=m;d++) if(dc[d]>1) c+=dc[d]-1; return c; }

int main(int argc,char**argv){
    if(argc<2){ fprintf(stderr,"usage:%s <n> [seed] [timeSec]\n",argv[0]); return 1; }
    n=atoi(argv[1]); m=n*n+n; V=2*n+2;
    uint64_t seed=argc>2?strtoull(argv[2],0,10):0xC0FFEE;
    double timeLimit=argc>3?atof(argv[3]):60.0;
    auto ui=[&](int i){return 1+i;}; auto vi=[&](int j){return 1+n+j;}; int Ai=0,Bi=2*n+1;
    adj.assign(V,{});
    auto add=[&](int a,int b){ edges.push_back({a,b}); adj[a].push_back(b); adj[b].push_back(a); };
    for(int i=0;i<n;i++) add(Ai,ui(i));
    for(int j=0;j<n;j++) add(Bi,vi(j));
    for(int i=0;i<n;i++) for(int j=0;j<n;j++) if(i!=j) add(ui(i),vi(j));

    mt19937_64 rng(seed);
    auto U=[&](int hi){ return (int)(rng()%(uint64_t)hi); };
    lab.assign(V,0); dc.assign(m+1,0); used.assign(m+1,0);

    auto randInit=[&](){ static vector<int> pool; pool.resize(m+1); iota(pool.begin(),pool.end(),0);
        for(int i=m;i>0;i--) swap(pool[i],pool[U(i+1)]);
        fill(used.begin(),used.end(),0); for(int v=0;v<V;v++){ lab[v]=pool[v]; used[pool[v]]=1; } cost=fullCost(); };

    randInit();
    vector<int> best=lab; int bestCost=cost;
    auto t0=chrono::steady_clock::now();
    long long it=0, sinceImprove=0;
    const double NOISE=0.25;                 // WalkSAT noise probability

    while(bestCost>0){
        // pick a random colliding edge, then a vertex on it
        int a=-1;
        for(int t=0;t<24 && a<0;t++){ auto&e=edges[U(edges.size())]; if(dc[abs(lab[e.first]-lab[e.second])]>1) a=U(2)?e.first:e.second; }
        if(a<0){ for(auto&e:edges) if(dc[abs(lab[e.first]-lab[e.second])]>1){ a=e.first; break; } }
        if(a<0){ bestCost=cost; best=lab; break; }

        if((double)rng()/rng.max() < NOISE){
            // NOISE move: random relabel or swap on a (helps escape traps)
            if(U(2)){ int L; do{ L=U(m+1); }while(used[L]); setLabel(a,L); }
            else { int b=U(V); if(b!=a) swapLabels(a,b); }
        } else {
            // GREEDY steepest min-conflicts move on a
            int oldL=lab[a], bestC=INT_MAX, chooseL=oldL, chooseSwap=-1, ties=0;
            for(int L=0;L<=m;L++){ if(used[L]) continue; setLabel(a,L);
                if(cost<bestC){ bestC=cost; chooseL=L; chooseSwap=-1; ties=1; }
                else if(cost==bestC && U(++ties)==0){ chooseL=L; chooseSwap=-1; }
                setLabel(a,oldL); }
            for(int b=0;b<V;b++){ if(b==a) continue; swapLabels(a,b);
                if(cost<bestC){ bestC=cost; chooseSwap=b; chooseL=-1; ties=1; }
                else if(cost==bestC && U(++ties)==0){ chooseSwap=b; chooseL=-1; }
                swapLabels(a,b); }
            if(chooseSwap>=0) swapLabels(a,chooseSwap); else setLabel(a,chooseL);
        }
        it++;

        if(cost<bestCost){ bestCost=cost; best=lab; sinceImprove=0; }
        else if(++sinceImprove > 4000){        // long stagnation: diversify hard
            sinceImprove=0;
            if(U(3)==0) randInit();             // fresh restart
            else { int kicks=n; for(int t=0;t<kicks;t++){ int x=U(V),y=U(V); if(x!=y) swapLabels(x,y); } }
        }

        if((it&0x1FFFF)==0){ double el=chrono::duration<double>(chrono::steady_clock::now()-t0).count();
            if(el>timeLimit) break;
            if((it&0x3FFFFF)==0) fprintf(stderr,"  [n=%d] it=%lldk best=%d t=%.0fs\n",n,it/1000,bestCost,el); }
    }
    double secs=chrono::duration<double>(chrono::steady_clock::now()-t0).count();
    printf("n=%d m=%d bestCost=%d iters=%lld time=%.2fs -> %s\n",n,m,bestCost,it,secs,
           bestCost==0?"GRACEFUL":"not found (not a proof)");
    if(bestCost==0){ lab=best; int c=fullCost(); set<int> ls(best.begin(),best.end());
        printf("  verify collisions=%d distinct=%d/%d -> %s\n",c,(int)ls.size(),V,(c==0&&(int)ls.size()==V)?"OK":"FAIL");
        printf("  A = %d\n  u:",best[Ai]); for(int i=0;i<n;i++) printf(" %d",best[ui(i)]);
        printf("\n  v:"); for(int j=0;j<n;j++) printf(" %d",best[vi(j)]); printf("\n  B = %d\n",best[Bi]); }
    return 0;
}
