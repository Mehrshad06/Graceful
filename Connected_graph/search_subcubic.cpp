#define main random_experiment_main
#include "search_counterexamples.cpp"
#undef main
int main(int argc,char** argv){
 if(argc!=3)return 2;
 ifstream in(argv[1]);ofstream out(argv[2]);string line;
 uint64_t count=0,maxNodes=0;
 while(getline(in,line)){
  if(!line.empty()&&line.back()=='\r')line.pop_back();
  int n=int(line.at(0))-63;
  if(n<1||n>30||line.size()!=1+(n*(n-1)/2+5)/6)return 2;
  Graph g{n,{},vector<uint64_t>(n)};int bit=0;
  for(int j=1;j<n;j++)for(int i=0;i<j;i++,bit++)
   if(((line.at(1+bit/6)-63)>>(5-bit%6))&1){
    g.edges.emplace_back(i,j);g.adj[i]|=1ULL<<j;g.adj[j]|=1ULL<<i;
   }
  out<<line;
  for(int complement=0;complement<2;complement++){
   Graph h=g;
   if(complement){
    h.edges.clear();fill(h.adj.begin(),h.adj.end(),0);
    for(int j=1;j<n;j++)for(int i=0;i<j;i++)if(!(g.adj[i]>>j&1)){
     h.edges.emplace_back(i,j);h.adj[i]|=1ULL<<j;h.adj[j]|=1ULL<<i;
    }
   }
   vector<int> f;uint64_t nodes=0;int result=solve(h,f,nodes,100000000);
   if(result!=1){cerr<<"UNRESOLVED_OR_FAILURE "<<line<<" "<<complement<<" "<<result<<endl;return result==0?3:5;}
   if(!verify(h,f))return 4;
   maxNodes=max(maxNodes,nodes);out<<' ';for(int c:f)out<<c;
  }
  out<<'\n';count++;
 }
 cout<<argv[1]<<" graph_pairs="<<count<<" max_nodes="<<maxNodes<<endl;
}
