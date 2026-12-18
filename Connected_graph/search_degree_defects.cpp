#define CORDIAL_ADVERSARIAL_LIBRARY
#include "search_adversarial.cpp"
int main(){
 ifstream input("work/defect_family11.g6");ofstream output("outputs/degree_defect11.jsonl");
 string line;auto parts=partitions(11);int checked=0,forcedPair=0;
 int minimum=parts.size();Graph best;vector<int> bestLabels;
 while(getline(input,line)){
  if(!line.empty()&&line.back()=='\r')line.pop_back();
  if(line.size()!=11||line[0]!='J')return 2;
  Graph g{11,{},vector<uint64_t>(11)};int bit=0;
  for(int j=1;j<11;j++)for(int i=0;i<j;i++,bit++)
   if(((line[1+bit/6]-63)>>(5-bit%6))&1){
    g.edges.emplace_back(i,j);g.adj[i]|=1ULL<<j;g.adj[j]|=1ULL<<i;
   }
  auto count=countAll(g,parts);Graph h=complementOf(g);
  vector<int> f,k;uint64_t nodes=0,otherNodes=0;
  if(solve(g,f,nodes,100000000)!=1||solve(h,k,otherNodes,100000000)!=1)return 3;
  if(!verify(g,f)||!verify(h,k))return 4;
  vector<int> exceptional;
  for(int i=0;i<11;i++)if(__builtin_popcountll(g.adj[i])%3)exceptional.push_back(i);
  if(exceptional.size()==2){
   if(f[exceptional[0]]!=f[exceptional[1]])return 5;
   forcedPair++;
  }
  if(count.original<minimum){minimum=count.original;best=g;bestLabels=f;}
  string encoded;
  for(char c:line){if(c=='\\')encoded+='\\';encoded+=c;}
  output<<"{\"g6\":\""<<encoded<<"\",\"original_count\":"<<count.original<<",\"complement_count\":"<<count.complement<<",\"labels\":\"";
  for(int a:f)output<<a;
  output<<"\",\"complement_labels\":\"";for(int a:k)output<<a;output<<"\"}\n";
  checked++;
 }
 cout<<"Exact-counted graphs="<<checked<<" two_defect_graphs="<<forcedPair<<" minimum="<<minimum<<"/"<<parts.size()<<endl;
 ofstream sample("outputs/degree_defect11_minimum.jsonl");
 sample<<"{\"n\":11,\"exact_solutions_fixed_sizes\":"<<minimum<<",\"exact_partitions_fixed_sizes\":"<<parts.size()<<",\"edges\":[";
 bool first=true;for(auto [u,v]:best.edges){if(!first)sample<<',';first=false;sample<<'['<<u<<','<<v<<']';}
 sample<<"],\"labels\":[";first=true;for(int a:bestLabels){if(!first)sample<<',';first=false;sample<<a;}sample<<"]}\n";
 return 0;
}
