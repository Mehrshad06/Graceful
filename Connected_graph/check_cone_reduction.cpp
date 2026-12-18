#define main random_experiment_main
#include "search_counterexamples.cpp"
#undef main

Graph complement(const Graph& graph) {
 Graph result{graph.n,{},vector<uint64_t>(graph.n)};
 for(int j=1;j<graph.n;j++)for(int i=0;i<j;i++)if(!(graph.adj[i]>>j&1)){
  result.edges.emplace_back(i,j);
  result.adj[i]|=1ULL<<j;
  result.adj[j]|=1ULL<<i;
 }
 return result;
}
int main(){
 uint64_t checked=0;
 for(int n=1;n<=6;n++){
  vector<pair<int,int>> pairs;
  for(int j=1;j<n;j++)for(int i=0;i<j;i++)pairs.emplace_back(i,j);
  for(uint64_t bits=0;bits<(1ULL<<pairs.size());bits++){
   Graph original{n,{},vector<uint64_t>(n)};
   for(int k=0;k<int(pairs.size());k++)if(bits>>k&1){
    auto [i,j]=pairs[k];original.edges.emplace_back(i,j);
    original.adj[i]|=1ULL<<j;original.adj[j]|=1ULL<<i;
   }
   Graph reduced=original;
   if(n%3==2){
    // Complement after adding an isolated vertex: a connected cone.
    reduced.n++;reduced.adj.push_back(0);reduced=complement(reduced);
   }else if(!connected(reduced)){
    reduced=complement(reduced);
   }
   if(!connected(reduced)||reduced.n%3==2)return 2;
   vector<int> labels;uint64_t nodes=0;
   if(solve(reduced,labels,nodes,100000000)!=1||!verify(reduced,labels))return 3;
   labels.resize(n);
   if(!verify(original,labels))return 4;
   checked++;
  }
 }
 cout<<"Verified reduction and transferred witnesses on "<<checked<<" labeled graphs."<<endl;
}
