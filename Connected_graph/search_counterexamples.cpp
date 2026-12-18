#include <algorithm>
#include <array>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <numeric>
#include <random>
#include <vector>
using namespace std;
struct Graph { int n; vector<pair<int,int>> edges; vector<uint64_t> adj; };
mt19937_64 rng(20261218);
bool balanced(array<int,3> a) {return *max_element(a.begin(),a.end())-*min_element(a.begin(),a.end())<=1;}
bool verify(const Graph& g,const vector<int>& f) {
 array<int,3> v{}, e{};
 if(f.size()!=size_t(g.n))return false;
 for(int c:f){if(c<0||c>2)return false;v[c]++;}
 for(auto [u,w]:g.edges)e[(f[u]+f[w])%3]++;
 return balanced(v)&&balanced(e);
}
bool connected(const Graph& g) {
 uint64_t seen=1, old=0;
 while(old!=seen){old=seen;for(int i=0;i<g.n;i++)if(seen>>i&1)seen|=g.adj[i];}
 return __builtin_popcountll(seen)==g.n;
}
Graph makeGraph(int n,int mode) {
 Graph g{n,{},vector<uint64_t>(n)};vector<int> block(n);
 int groups=2+rng()%5;
 for(int& b:block)b=rng()%groups;
 double p=(5+rng()%91)/100.0;
 for(int i=0;i<n;i++)for(int j=i+1;j<n;j++) {
  double q=p;
  if(mode==1) q=block[i]==block[j]?.9:.025;
  if(mode==2) q=block[i]==block[j]?.025:.9;
  if(mode==3) q=(i<n/3&&j<n/3)?.98:.04;
  if(mode==4) q=(i<2)?.92:.08;
  if(mode==5) q=(i<n/2&&j>=n/2)?.8:.025;
  if(mode==6) q=(i%3==j%3)?.75:.04;
  if(mode==7) q=(j==i+1||i==0&&j==n-1)?1:.025;
  if(double(rng())/double(rng.max())<q){
   g.edges.emplace_back(i,j);g.adj[i]|=1ULL<<j;g.adj[j]|=1ULL<<i;
  }
 }
 return g;
}
// Exhaustive unless the explicit node cap is reached. All color permutations
// are affine over Z3, so fixing first color 0 and first nonzero color 1 is safe.
int solve(const Graph& g,vector<int>& f,uint64_t& nodes,uint64_t cap) {
 vector<int> order(g.n);iota(order.begin(),order.end(),0);
 stable_sort(order.begin(),order.end(),[&](int a,int b){return __builtin_popcountll(g.adj[a])>__builtin_popcountll(g.adj[b]);});
 array<int,3> v{},e{};array<uint64_t,3> mask{};
 f.assign(g.n,0);int low=g.n/3, high=(g.n+2)/3;
 int elo=g.edges.size()/3,ehi=(g.edges.size()+2)/3;
 auto dfs=[&](auto&& self,int depth,int fixed,bool nonzero)->int{
  if(++nodes>cap)return -1;
  int rem=g.n-depth,unfixed=int(g.edges.size())-fixed;
  for(int c=0;c<3;c++)if(v[c]>high||v[c]+rem<low||e[c]>ehi||e[c]+unfixed<elo)return 0;
  if(depth==g.n)return 1;
  int x=order[depth],added=0;array<int,3> nb{};
  for(int d=0;d<3;d++){nb[d]=__builtin_popcountll(g.adj[x]&mask[d]);added+=nb[d];}
  int choices=depth==0?1:(nonzero?3:2);
  for(int c=0;c<choices;c++){
   if(v[c]==high)continue;
   f[x]=c;v[c]++;mask[c]|=1ULL<<x;
   for(int d=0;d<3;d++)e[(c+d)%3]+=nb[d];
   int result=self(self,depth+1,fixed+added,nonzero||c!=0);
   if(result!=0)return result;
   for(int d=0;d<3;d++)e[(c+d)%3]-=nb[d];
   mask[c]^=1ULL<<x;v[c]--;
  }return 0;
 };
 return dfs(dfs,0,0,false);
}
struct Candidate {Graph graph;vector<int> witness;int hits;uint64_t nodes;};
void save(ostream& out,const Candidate& c) {
 out<<"{\"n\":"<<c.graph.n<<",\"sample_hits\":"<<c.hits<<",\"sample_trials\":256,\"dfs_nodes\":"<<c.nodes<<",\"edges\":[";
 bool first=true;for(auto [u,v]:c.graph.edges){if(!first)out<<',';first=false;out<<'['<<u<<','<<v<<']';}
 out<<"],\"labels\":[";first=true;for(int a:c.witness){if(!first)out<<',';first=false;out<<a;}out<<"]}\n";
}
int main(){
 ofstream records("outputs/counterexample_candidates.jsonl"),summary("outputs/counterexample_summary.csv");
 summary<<"n,generated,connected,witnessed,unresolved,exhaustive_failures,min_sample_hits,max_dfs_nodes\n";
 for(int n:{11,12,14,15,17,18,21,24,30}){
  int accepted=0, unresolved=0,minimum=256,generated=0;uint64_t maximum=0;
  vector<Candidate> best;
  for(int trial=0;trial<2400;trial++){
   Graph g=makeGraph(n,trial%8);generated++;
   if(!connected(g))continue;
   vector<int> f(n);for(int i=0;i<n;i++)f[i]=i%3;
   int hits=0;vector<int> witness;
   for(int k=0;k<256;k++){shuffle(f.begin(),f.end(),rng);if(verify(g,f)){hits++;witness=f;}}
   uint64_t nodes=0;
   // Run the exact search even when random sampling already found a witness.
   int result=solve(g,f,nodes,1000000);
   if(result==0){cerr<<"EXHAUSTIVE_FAILURE\n";save(records,{g,{},hits,nodes});return 3;}
   if(result==1){if(!verify(g,f))return 4;witness=f;}
   if(witness.empty()){unresolved++;save(records,{g,{},hits,nodes});continue;}
   accepted++;minimum=min(minimum,hits);maximum=max(maximum,nodes);
   best.push_back({g,witness,hits,nodes});
   sort(best.begin(),best.end(),[](auto& a,auto& b){return a.hits!=b.hits?a.hits<b.hits:a.nodes>b.nodes;});
   if(best.size()>5)best.pop_back();
  }
  for(auto& c:best)save(records,c);
  summary<<n<<','<<generated<<','<<accepted+unresolved<<','<<accepted<<','<<unresolved<<",0,"<<minimum<<','<<maximum<<'\n';
  cout<<n<<" witnessed "<<accepted<<" unresolved "<<unresolved<<" min_hits "<<minimum<<" max_nodes "<<maximum<<endl;
 }
 return 0;
}

