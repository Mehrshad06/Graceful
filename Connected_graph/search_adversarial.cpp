#define main previous_experiment_main
#include "search_counterexamples.cpp"
#undef main
struct Partition {int a,b,c;};
vector<Partition> partitions(int n){
 int a=(n+2)/3,b=(n+1)/3;vector<int> first,second;
 for(int mask=0;mask<(1<<n);mask++){
  if(__builtin_popcount(unsigned(mask))==a)first.push_back(mask);
 }
 vector<Partition> result;
 int full=(1<<n)-1;
 for(int x:first){
  int remaining=full^x;
  for(int y=remaining;y;y=(y-1)&remaining)if(__builtin_popcount(unsigned(y))==b)
   result.push_back({x,y,remaining^y});
 }
 return result;
}
struct Counts {int original=0,complement=0;};
Counts countAll(const Graph& g,const vector<Partition>& parts){
 vector<int> q(1<<g.n),degree(g.n);
 for(int i=0;i<g.n;i++)degree[i]=__builtin_popcountll(g.adj[i]);
 for(int mask=1;mask<(1<<g.n);mask++){
  int bit=__builtin_ctz(unsigned(mask)),rest=mask^(1<<bit);
  q[mask]=q[rest]+3*__builtin_popcountll(g.adj[bit]&rest)-degree[bit];
 }
 Counts count;
 int a=(g.n+2)/3,b=(g.n+1)/3,c=g.n/3;
 auto complete=[&](int size){return 3*size*(size-1)/2-(g.n-1)*size;};
 int ka=complete(a),kb=complete(b),kc=complete(c);
 for(auto p:parts){
  int x=q[p.a],y=q[p.b],z=q[p.c];
  count.original+=max({x,y,z})-min({x,y,z})<=1;
  x=ka-x;y=kb-y;z=kc-z;
  count.complement+=max({x,y,z})-min({x,y,z})<=1;
 }
 return count;
}
Graph complementOf(const Graph& g){
 Graph h{g.n,{},vector<uint64_t>(g.n)};
 for(int j=1;j<g.n;j++)for(int i=0;i<j;i++)if(!(g.adj[i]>>j&1)){
  h.edges.emplace_back(i,j);h.adj[i]|=1ULL<<j;h.adj[j]|=1ULL<<i;
 }
 return h;
}
Graph flipEdge(Graph g,int u,int v){
 g.adj[u]^=1ULL<<v;g.adj[v]^=1ULL<<u;g.edges.clear();
 for(int j=1;j<g.n;j++)for(int i=0;i<j;i++)if(g.adj[i]>>j&1)g.edges.emplace_back(i,j);
 return g;
}
#ifndef CORDIAL_ADVERSARIAL_LIBRARY
int main(){
 rng.seed(2026121802ULL);
 ofstream output("outputs/adversarial_candidates.jsonl"),log("outputs/adversarial_summary.csv");
 log<<"n,scored_proposals,minimum_fixed_size_solutions,total_fixed_size_partitions\n";
 for(int n:{11,14}){
  auto parts=partitions(n);int scored=0,globalBest=parts.size(),steps=n==11?2000:350,restarts=40;
  for(int restart=0;restart<restarts;restart++){
   Graph g;
   do{g=makeGraph(n,restart%8);}while(!connected(g)||!connected(complementOf(g)));
   Counts current=countAll(g,parts);
   for(int step=0;step<steps;step++){
    int u=rng()%n,v=rng()%n;if(u==v)continue;
    Graph next=flipEdge(g,u,v);
    if(!connected(next)||!connected(complementOf(next)))continue;
    Counts nextCount=countAll(next,parts);scored++;
    int score=min(nextCount.original,nextCount.complement);
    if(score<globalBest){
     globalBest=score;Graph best=nextCount.original<=nextCount.complement?next:complementOf(next);
     vector<int> labels;uint64_t nodes=0;int status=solve(best,labels,nodes,100000000);
     output<<"{\"n\":"<<n<<",\"exact_solutions_fixed_sizes\":"<<score<<",\"exact_partitions_fixed_sizes\":"<<parts.size()<<",\"edges\":[";
     bool first=true;for(auto [i,j]:best.edges){if(!first)output<<',';first=false;output<<'['<<i<<','<<j<<']';}
     output<<"],\"labels\":[";first=true;for(int a:labels){if(!first)output<<',';first=false;output<<a;}output<<"]}\n";output.flush();
     cout<<"n="<<n<<" exact_best="<<globalBest<<"/"<<parts.size()<<" scored="<<scored<<endl;
     if(score==0){cerr<<"ZERO_EXACT_COUNT status="<<status<<endl;return 3;}
     if(status!=1||!verify(best,labels))return 4;
    }
    // Random occasional uphill steps permit escape from local minima.
    int previous=min(current.original,current.complement);
    int temperature=1+(steps-step)*max(1,int(parts.size())/700)/steps;
    bool accept=score<=previous;
    if(!accept&&rng()%1000<5)accept=true;
    if(!accept&&score-previous<temperature&&rng()%10==0)accept=true;
    if(accept){g=move(next);current=nextCount;}
   }
  }
  log<<n<<','<<scored<<','<<globalBest<<','<<parts.size()<<'\n';log.flush();
 }
 return 0;
}

#endif

