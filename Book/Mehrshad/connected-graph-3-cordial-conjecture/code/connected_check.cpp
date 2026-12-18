// Exhaustive additive Z3 checking of every supplied graph, N<=10.
// A witness is one little-endian uint16 containing sum(label[i]*3^i).
#include <algorithm>
#include <array>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <numeric>
#include <stdexcept>
#include <string>
#include <vector>
using namespace std;
struct G{int n;vector<unsigned>adj;vector<pair<int,int>>edges;};
G decode(string line){if(!line.empty()&&line.back()=='\r')line.pop_back();int n=line.empty()?-1:(unsigned char)line[0]-63;if(n<1||n>10||line.size()!=size_t(1+(n*(n-1)/2+5)/6))throw runtime_error("expected headerless graph6, 1<=N<=10");G g{n,vector<unsigned>(n),{}};int b=0;for(int j=1;j<n;j++)for(int i=0;i<j;i++,b++){int c=(unsigned char)line[1+b/6]-63;if(c<0||c>63)throw runtime_error("invalid graph6");if((c>>(5-b%6))&1){g.adj[i]|=1u<<j;g.adj[j]|=1u<<i;g.edges.push_back({i,j});}}return g;}
bool verify(const G&g,const vector<int>&labels){array<int,3>v{},e{};for(int x:labels){if(x<0||x>2)return false;v[x]++;}for(auto[x,y]:g.edges)e[(labels[x]+labels[y])%3]++;return *max_element(v.begin(),v.end())-*min_element(v.begin(),v.end())<=1&&*max_element(e.begin(),e.end())-*min_element(e.begin(),e.end())<=1;}
bool solve(const G&g,vector<int>&label,uint64_t&nodes){int n=g.n,M=g.edges.size(),vmin=n/3,vmax=(n+2)/3,emin=M/3,emax=(M+2)/3;array<int,3>v{},e{};array<unsigned,3>mask{};vector<int>order(n);iota(order.begin(),order.end(),0);stable_sort(order.begin(),order.end(),[&](int a,int b){return __builtin_popcount(g.adj[a])>__builtin_popcount(g.adj[b]);});label.assign(n,0);
 auto dfs=[&](auto&&self,int depth,int fixedEdges,bool seenNonzero)->bool{nodes++;int rem=n-depth,unfixed=M-fixedEdges;for(int c=0;c<3;c++)if(v[c]>vmax||v[c]+rem<vmin||e[c]>emax||e[c]+unfixed<emin)return false;if(depth==n)return true;
  int x=order[depth];array<int,3>nb{};int added=0;for(int c=0;c<3;c++){nb[c]=__builtin_popcount(g.adj[x]&mask[c]);added+=nb[c];}
  // Every global label permutation is affine over Z3 and permutes edge labels.
  // Normalize the first vertex to 0, and first nonzero to 1.
  int colors=depth==0?1:(seenNonzero?3:2);
  for(int c=0;c<colors;c++){if(v[c]>=vmax)continue;v[c]++;label[x]=c;mask[c]|=1u<<x;for(int d=0;d<3;d++)e[(d+c)%3]+=nb[d];if(self(self,depth+1,fixedEdges+added,seenNonzero||c!=0))return true;for(int d=0;d<3;d++)e[(d+c)%3]-=nb[d];mask[c]^=1u<<x;v[c]--;}
  return false;
 };return dfs(dfs,0,0,false);
}
bool brute(const G&g){unsigned total=1;for(int i=0;i<g.n;i++)total*=3;vector<int>f(g.n);for(unsigned k=0;k<total;k++){unsigned a=k;for(int i=0;i<g.n;i++){f[i]=a%3;a/=3;}if(verify(g,f))return true;}return false;}
int main(int argc,char**argv){try{
 if(argc==2&&string(argv[1])=="--selftest"){long long checked=0;for(int n=1;n<=5;n++)for(unsigned bits=0;bits<(1u<<(n*(n-1)/2));bits++){G g{n,vector<unsigned>(n),{}};int b=0;for(int j=1;j<n;j++)for(int i=0;i<j;i++,b++)if((bits>>b)&1){g.adj[i]|=1u<<j;g.adj[j]|=1u<<i;g.edges.push_back({i,j});}uint64_t nodes=0;vector<int>f;bool yes=solve(g,f,nodes);if(yes!=brute(g)||(yes&&!verify(g,f)))throw runtime_error("brute force mismatch");checked++;}cout<<"PASS all_labeled_simple_graphs_N_le_5="<<checked<<'\n';return 0;}
 if(argc!=4)throw runtime_error("connected_check input.g6 labels16le.bin report.json");ifstream in(argv[1]);ofstream out(argv[2],ios::binary);if(!in||!out)throw runtime_error("I/O failure");string line;long long count=0;uint64_t nodes=0,maxNodes=0;
 while(getline(in,line)){if(line.empty())continue;auto g=decode(line);vector<int>f;uint64_t used=0;if(!solve(g,f,used)){cerr<<"EXHAUSTIVE_FAILURE graph6="<<line<<'\n';return 3;}if(!verify(g,f))throw runtime_error("witness verification failed");unsigned code=0,power=1;for(int c:f){code+=power*c;power*=3;}out.put(char(code&255));out.put(char(code>>8));nodes+=used;maxNodes=max(maxNodes,used);count++;if(count%1000000==0)cerr<<"checked="<<count<<'\n';}
 ofstream report(argv[3]);report<<"{\"status\":\"ALL_WITNESSED\",\"graphs\":"<<count<<",\"search_nodes\":"<<nodes<<",\"max_nodes_per_graph\":"<<maxNodes<<"}\n";cout<<"ALL_WITNESSED graphs="<<count<<" max_nodes="<<maxNodes<<'\n';return 0;
}catch(exception&e){cerr<<e.what()<<'\n';return 2;}}
