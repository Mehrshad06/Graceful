// Exact colored-edge cover with degree-two and component-size constraints.
// A timeout returns UNKNOWN; successful certificates are checked separately.
#include <algorithm>
#include <chrono>
#include <iostream>
#include <map>
#include <numeric>
#include <random>
#include <sstream>
#include <string>
#include <tuple>
#include <vector>
using namespace std;
int U;
struct Solver {
 int n,mode,seed;vector<int>parts,C,colors,degree,used,remaining,color_order;vector<vector<pair<int,int>>>options;vector<pair<int,int>>chosen,answer;long long nodes=0;bool timed=false,impossible=false;double seconds;chrono::steady_clock::time_point start;
 Solver(vector<int>p,int a,double sec,int sd=0):mode(a),seed(sd),parts(p),seconds(sec){
  n=accumulate(p.begin(),p.end(),0);degree.assign(2*n,0);used.assign(2*n,0);remaining.assign(n+1,0);for(int r:p)++remaining[r];
  vector<int> B(n);C.resize(n);colors.resize(2*n);
  for(int &x:B)cin>>x;
  for(int &x:C)cin>>x;
  for(int &x:colors)cin>>x;
  options.resize(2*n);
  for(int d=0;d<2*n;d++)for(int b=0;b<n;b++)for(int c=0;c<n;c++)
   if(abs(B[b]-C[c])==colors[d])options[d].emplace_back(b,n+c);
  if(all_of(C.begin(),C.end(),[&](int v){return v%2==C[0]%2;})){
   int expected=2*count_if(B.begin(),B.end(),[&](int v){return v%2==C[0]%2;});
   int supplied=count_if(colors.begin(),colors.end(),[](int v){return v%2==0;});
   impossible=expected!=supplied;
  }
  idx.assign(2*n,vector<int>(2*n,-1));for(int i=0;i<2*n;i++)for(auto [x,y]:options[i])idx[x][y]=idx[y][x]=i;
  color_order.resize(2*n);iota(color_order.begin(),color_order.end(),0);if(seed){mt19937 rng(seed);shuffle(color_order.begin(),color_order.end(),rng);for(auto&v:options)shuffle(v.begin(),v.end(),rng);}
 }
 vector<int> parents,sz;
 void components(){parents.resize(2*n);iota(parents.begin(),parents.end(),0);sz.assign(2*n,1);for(auto [u,v]:chosen){u=find(u);v=find(v);if(u!=v){parents[v]=u;sz[u]+=sz[v];}}}
 vector<int> other; vector<vector<int>> idx;
 int find(int u){while(parents[u]!=u)u=parents[u];return u;}
 int closure(int u,int v){
  if(degree[u]>=2||degree[v]>=2)return -1;int a=find(u),b=find(v);
  if(a==b){int r=sz[a]/2;if(sz[a]%2||r<2||remaining[r]==0)return -1;return r;}
  int maxr=n;while(maxr>0&&remaining[maxr]==0)--maxr;
  if(sz[a]+sz[b]>2*maxr)return -1;return 0;
 }
 bool dfs(){
  ++nodes;if((nodes&1023)==1&&chrono::duration<double>(chrono::steady_clock::now()-start).count()>seconds){timed=true;return false;}
  if(chosen.size()==size_t(2*n)){for(int d:degree)if(d!=2)return false;for(int r:remaining)if(r)return false;answer=chosen;return true;}
  components();
  other.assign(2*n,-1);vector<int> first(2*n,-1);
  for(int x=0;x<2*n;x++)if(degree[x]==1){
   int t=find(x);if(first[t]<0)first[t]=x;else{int y=first[t];other[x]=y;other[y]=x;
    if(sz[t]==6){int d=idx[x][y];if(d<0||used[d])return false;}
    if(sz[t]==5){
     bool ok=false;
     for(int w=(x<n?n:0);w<(x<n?2*n:n);++w)if(!degree[w]&&idx[x][w]>=0&&idx[y][w]>=0&&!used[idx[x][w]]&&!used[idx[y][w]]){ok=true;break;}
     if(!ok)return false;
    }
   }
  }
  int best=-1;vector<pair<int,int>>moves;vector<vector<tuple<int,int,int>>>available(2*n);
  for(int z:color_order)if(!used[z]){
   vector<pair<int,int>>good;for(auto e:options[z])if(closure(e.first,e.second)>=0){
     auto [a,b]=e;
     if(find(a)!=find(b)&&sz[find(a)]+sz[find(b)]==6){
      int x=degree[a]?other[a]:a,y=degree[b]?other[b]:b;
      if(idx[x][y]<0||idx[x][y]==z||used[idx[x][y]])continue;
     }
     good.push_back(e);available[e.first].emplace_back(z,e.first,e.second);available[e.second].emplace_back(z,e.first,e.second);}
   if(good.empty())return false;if(best<0||good.size()<moves.size()){best=z;moves=move(good);}
  }
  vector<tuple<int,int,int>>branch;for(auto [u,v]:moves)branch.emplace_back(best,u,v);
  for(int v=0;v<2*n;++v){int need=2-degree[v];if(available[v].size()<size_t(need))return false;if(need>0&&available[v].size()==size_t(need)){branch={available[v][0]};break;}if(need==1&&available[v].size()<branch.size())branch=available[v];}
  int smallest=3;while(smallest<=n&&remaining[smallest]==0)++smallest;
  auto priority=[&](const tuple<int,int,int>&e){auto[z,u,v]=e;int r=closure(u,v);if(r>0)return -1000+r;int size=sz[find(u)]+sz[find(v)];return size<=2*smallest?2*smallest-size:100+size;};
  stable_sort(branch.begin(),branch.end(),[&](const auto&a,const auto&b){return priority(a)<priority(b);});
  // A mandatory color, forced edge, or the last missing edge at a vertex
  // gives an exhaustive branch; no admissible full solution is removed.
  for(auto [z,u,v]:branch){components();int r=closure(u,v);if(r<0)continue;used[z]=1;if(r)--remaining[r];++degree[u];++degree[v];chosen.emplace_back(u,v);if(dfs())return true;chosen.pop_back();--degree[u];--degree[v];if(r)++remaining[r];used[z]=0;if(timed)break;}
  return false;
 }
 bool run(){start=chrono::steady_clock::now();return !impossible&&dfs();}
 void output(bool found){
  cout<<"{\"status\":\""<<(found?"FOUND":timed?"UNKNOWN":"EXHAUSTED_TEMPLATE")<<"\",\"n\":"<<n<<",\"mode\":"<<mode<<",\"seed\":"<<seed<<",\"parts\":[";for(size_t i=0;i<parts.size();++i)cout<<(i?",":"")<<parts[i];cout<<"],\"C_offsets\":[";for(int i=0;i<n;++i)cout<<(i?",":"")<<C[i];cout<<"],\"edges\":[";for(size_t i=0;i<answer.size();++i)cout<<(i?",":"")<<'['<<answer[i].first<<','<<answer[i].second-n<<']';cout<<"],\"nodes\":"<<nodes<<",\"seconds\":"<<chrono::duration<double>(chrono::steady_clock::now()-start).count()<<"}\n";
 }
};
int main(int argc,char**argv){if(argc<5)return 2;vector<int>p;string x;istringstream ss(argv[1]);while(getline(ss,x,','))p.push_back(stoi(x));int n=accumulate(p.begin(),p.end(),0),mode=stoi(argv[2]);if(mode<0||mode>2||n<2||any_of(p.begin(),p.end(),[](int r){return r<2;}))return 2;U=0;Solver z(p,mode,argc>3?stod(argv[3]):2,argc>4?stoi(argv[4]):0);bool found=z.run();z.output(found);}
