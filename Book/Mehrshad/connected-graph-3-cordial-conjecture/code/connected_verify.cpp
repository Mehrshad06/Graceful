// Standalone graph6 + witness verifier; no search or shared solver code.
#include <algorithm>
#include <array>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
using namespace std;
int main(int argc,char**argv){try{if(argc!=4)throw runtime_error("connected_verify input.g6 labels16le.bin report.json");ifstream graphs(argv[1]),labels(argv[2],ios::binary);if(!graphs||!labels)throw runtime_error("cannot read input");string s;long long count=0;
 while(getline(graphs,s)){if(!s.empty()&&s.back()=='\r')s.pop_back();if(s.empty())continue;int n=(unsigned char)s[0]-63;if(n<1||n>10||s.size()!=size_t(1+(n*(n-1)/2+5)/6))throw runtime_error("g6 order/length");int lo=labels.get(),hi=labels.get();if(lo<0||hi<0)throw runtime_error("missing witness");unsigned code=(unsigned)lo+256u*hi;array<int,10>f{};array<int,3>v{},e{};array<unsigned,10>adj{};
  for(int i=0;i<n;i++){f[i]=code%3;code/=3;v[f[i]]++;}if(code)throw runtime_error("witness exceeds graph order");
  for(int j=1;j<n;j++)for(int i=0;i<j;i++){int b=j*(j-1)/2+i;int x=(unsigned char)s[1+b/6]-63;if(x<0||x>63)throw runtime_error("bad g6 character");if((x&(1<<(5-b%6)))!=0){e[(f[i]+f[j])%3]++;adj[i]|=1u<<j;adj[j]|=1u<<i;}}
  unsigned seen=1,old=0;while(old!=seen){old=seen;for(int i=0;i<n;i++)if((seen>>i)&1)seen|=adj[i];}if(seen!=((1u<<n)-1))throw runtime_error("input graph is not connected");
  if(*max_element(v.begin(),v.end())-*min_element(v.begin(),v.end())>1||*max_element(e.begin(),e.end())-*min_element(e.begin(),e.end())>1)throw runtime_error("witness imbalance");count++;
 }if(labels.get()!=EOF)throw runtime_error("extra witness bytes");ofstream out(argv[3]);out<<"{\"status\":\"PASS\",\"graphs\":"<<count<<",\"connectivity_and_all_vertex_edge_counts_checked\":true}\n";cout<<"PASS independent connected_graphs="<<count<<'\n';return 0;
}catch(exception&e){cerr<<e.what()<<'\n';return 2;}}
