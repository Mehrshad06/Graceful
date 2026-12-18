// Exact decision for the WHOLE Ala graph. No balanced-part or core criterion.
// NO is returned only after full exhaustion; node-budget exhaustion is UNKNOWN.
#include <algorithm>
#include <array>
#include <functional>
#include <fstream>
#include <iostream>
#include <numeric>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>
using namespace std;
struct Result{string status;vector<int>labels;unsigned long long nodes;};
vector<pair<int,int>>edges(const vector<string>&M,int m,int k){int n=M.size();vector<pair<int,int>>e;for(int a=0;a<m;a++)for(int b=0;b<n;b++)e.push_back({a,m+b});for(int b=0;b<n;b++)for(int c=0;c<n;c++)if(M[b][c]=='1')e.push_back({m+b,m+n+c});for(int c=0;c<n;c++)for(int d=0;d<k;d++)e.push_back({m+n+c,m+2*n+d});return e;}
bool verify(int N,const vector<pair<int,int>>&e,const vector<int>&f){if(f.size()!=size_t(N))return false;array<int,3>v{},ec{};for(int a:f){if(a<0||a>2)return false;v[a]++;}for(auto[x,y]:e)ec[(f[x]+f[y])%3]++;auto bal=[](auto a){return *max_element(a.begin(),a.end())-*min_element(a.begin(),a.end())<=1;};return bal(v)&&bal(ec);}
Result solve(int N,const vector<pair<int,int>>&ed,unsigned long long budget){vector<vector<int>>adj(N);for(auto[a,b]:ed){adj[a].push_back(b);adj[b].push_back(a);}vector<int>order(N),f(N,-1);iota(order.begin(),order.end(),0);stable_sort(order.begin(),order.end(),[&](int a,int b){return adj[a].size()>adj[b].size();});array<int,3>v{},e{};unsigned long long nodes=0;bool stopped=false;int assignedEdges=0,M=ed.size();
 function<bool(int)>dfs=[&](int depth){if(nodes>=budget){stopped=true;return false;}nodes++;
  int remaining=N-depth,remainingEdges=M-assignedEdges;for(int a=0;a<3;a++)if(v[a]>(N+2)/3||v[a]+remaining<N/3||e[a]>(M+2)/3||e[a]+remainingEdges<M/3)return false;
  if(depth==N)return verify(N,ed,f);
  int x=order[depth];for(int color=0;color<(depth?3:1);color++){f[x]=color;v[color]++;array<int,3>delta{};int added=0;for(int y:adj[x])if(f[y]>=0){delta[(color+f[y])%3]++;added++;}for(int a=0;a<3;a++)e[a]+=delta[a];assignedEdges+=added;
   if(dfs(depth+1))return true;assignedEdges-=added;for(int a=0;a<3;a++)e[a]-=delta[a];v[color]--;f[x]=-1;if(stopped)return false;}
  return false;
 };
 if(dfs(0))return {"YES",f,nodes};return {stopped?"UNKNOWN":"NO",{},nodes};
}
bool brute(int N,const vector<pair<int,int>>&e){vector<int>f(N);unsigned long long total=1;for(int i=0;i<N;i++)total*=3;for(unsigned long long code=0;code<total;code++){auto z=code;for(int i=0;i<N;i++){f[i]=z%3;z/=3;}if(verify(N,e,f))return true;}return false;}
int main(int argc,char**argv){try{
 if(argc==2&&string(argv[1])=="--selftest"){int cases=0;for(int n=1;n<=3;n++)for(int mask=0;mask<(1<<(n*n));mask++){vector<string>M(n,string(n,'0'));vector<int>cols(n);int degree=-1;bool regular=true;for(int i=0;i<n;i++){int d=0;for(int j=0;j<n;j++)if((mask>>(i*n+j))&1){M[i][j]='1';d++;cols[j]++;}if(degree<0)degree=d;else if(degree!=d)regular=false;}if(!regular||degree<1)continue;for(int d:cols)if(d!=degree)regular=false;if(!regular)continue;for(int m=1;m<=2;m++)for(int k=1;k<=2;k++){int N=m+2*n+k;auto e=edges(M,m,k);auto r=solve(N,e,10000000);bool b=brute(N,e);if(r.status=="UNKNOWN"||(r.status=="YES")!=b||(r.status=="YES"&&!verify(N,e,r.labels)))throw runtime_error("brute crosscheck failed");if(solve(N,e,0).status!="UNKNOWN")throw runtime_error("budget status failed");cases++;}}
  cout<<"PASS exact whole-Ala solver versus independent 3^N brute_force cases="<<cases<<"; zero_budget=UNKNOWN\n";return 0;}
 if(argc!=5)throw runtime_error("exact_ala matrix_file m k nodes | --selftest");int m=stoi(argv[2]),k=stoi(argv[3]);if(m<1||k<1)throw runtime_error("m,k positive");ifstream in(argv[1]);string line;getline(in,line);istringstream s(line);vector<string>M;string row;while(s>>row)M.push_back(row);int n=M.size();if(n<1)throw runtime_error("empty core");vector<int>col(n);int t=-1;for(auto&r:M){if(r.size()!=size_t(n))throw runtime_error("square matrix required");int d=0;for(int j=0;j<n;j++){if(r[j]!='0'&&r[j]!='1')throw runtime_error("binary matrix required");if(r[j]=='1'){d++;col[j]++;}}if(t<0)t=d;else if(d!=t)throw runtime_error("not regular");}if(t<1)throw runtime_error("positive degree");for(int d:col)if(d!=t)throw runtime_error("not regular");auto result=solve(m+2*n+k,edges(M,m,k),stoull(argv[4]));cout<<result.status<<" nodes="<<result.nodes<<"\n";if(result.status=="YES"){for(int x:result.labels)cout<<x;cout<<"\n";}return result.status=="UNKNOWN"?1:0;
}catch(exception&e){cerr<<e.what()<<'\n';return 2;}}
