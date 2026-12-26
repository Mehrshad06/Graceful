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
 int n,mode,seed;vector<int>parts,C,colors,degree,used,remaining,color_order;vector<vector<pair<int,int>>>options;vector<pair<int,int>>chosen,answer;long long nodes=0;bool timed=false;double seconds;chrono::steady_clock::time_point start;
 Solver(vector<int>p,int a,double sec,int sd=0):parts(p),mode(a),seed(sd),seconds(sec){
  n=accumulate(p.begin(),p.end(),0);degree.assign(2*n,0);used.assign(2*n,0);remaining.assign(n+1,0);for(int r:p)++remaining[r];
  int shift=(n+(mode==0?3:mode==1?1:2))/2;
  for(int j=0;j<n;++j)C.push_back(mode==2?shift+2*j:shift+4*(j/2)+(j%2)*(mode==0?1:3));
  if(mode==0){for(int d=1;d<2*n;++d)colors.push_back(d);colors.push_back(2*n+1);}
  else if(mode==1){colors.push_back(0);for(int d=2;d<=2*n;++d)colors.push_back(d);}
  else{for(int d=1;d<=2*n;++d)colors.push_back(d);}
  options.resize(2*n);for(int z=0;z<2*n;++z)for(int b=0;b<n;++b)for(int c=0;c<n;++c)if(C[c]-b==colors[z] && ((C[c]-shift<((C[c]-shift-U)%4==0?U:U+n))==(colors[z]-shift<U-1)))options[z].emplace_back(b,n+c);
  color_order.resize(2*n);iota(color_order.begin(),color_order.end(),0);if(seed){mt19937 rng(seed);shuffle(color_order.begin(),color_order.end(),rng);for(auto&v:options)shuffle(v.begin(),v.end(),rng);}
 }
 vector<int> parents,sz;
 void components(){parents.resize(2*n);iota(parents.begin(),parents.end(),0);sz.assign(2*n,1);for(auto [u,v]:chosen){u=find(u);v=find(v);if(u!=v){parents[v]=u;sz[u]+=sz[v];}}}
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
  components();int best=-1;vector<pair<int,int>>moves;vector<vector<tuple<int,int,int>>>available(2*n);
  for(int z:color_order)if(!used[z]){
   vector<pair<int,int>>good;for(auto e:options[z])if(closure(e.first,e.second)>=0){good.push_back(e);available[e.first].emplace_back(z,e.first,e.second);available[e.second].emplace_back(z,e.first,e.second);}
   if(good.empty())return false;if(best<0||good.size()<moves.size()){best=z;moves=move(good);}
  }
  vector<tuple<int,int,int>>branch;for(auto [u,v]:moves)branch.emplace_back(best,u,v);
  for(int v=0;v<2*n;++v){int need=2-degree[v];if(available[v].size()<size_t(need))return false;if(need>0&&available[v].size()==size_t(need)){branch={available[v][0]};break;}if(need==1&&available[v].size()<branch.size())branch=available[v];}
  int smallest=2;while(smallest<=n&&remaining[smallest]==0)++smallest;
  auto priority=[&](const tuple<int,int,int>&e){auto[z,u,v]=e;int r=closure(u,v);if(r>0)return -1000+r;int size=sz[find(u)]+sz[find(v)];return size<=2*smallest?2*smallest-size:100+size;};
  stable_sort(branch.begin(),branch.end(),[&](const auto&a,const auto&b){return priority(a)<priority(b);});
  // A mandatory color, forced edge, or the last missing edge at a vertex
  // gives an exhaustive branch; no admissible full solution is removed.
  for(auto [z,u,v]:branch){components();int r=closure(u,v);if(r<0)continue;used[z]=1;if(r)--remaining[r];++degree[u];++degree[v];chosen.emplace_back(u,v);if(dfs())return true;chosen.pop_back();--degree[u];--degree[v];if(r)++remaining[r];used[z]=0;if(timed)break;}
  return false;
 }
 bool run(){start=chrono::steady_clock::now();return dfs();}
 void output(bool found){
  cout<<"{\"status\":\""<<(found?"FOUND":timed?"UNKNOWN":"EXHAUSTED_TEMPLATE")<<"\",\"n\":"<<n<<",\"mode\":"<<mode<<",\"seed\":"<<seed<<",\"parts\":[";for(size_t i=0;i<parts.size();++i)cout<<(i?",":"")<<parts[i];cout<<"],\"C_offsets\":[";for(int i=0;i<n;++i)cout<<(i?",":"")<<C[i];cout<<"],\"edges\":[";for(size_t i=0;i<answer.size();++i)cout<<(i?",":"")<<'['<<answer[i].first<<','<<answer[i].second-n<<']';cout<<"],\"nodes\":"<<nodes<<",\"seconds\":"<<chrono::duration<double>(chrono::steady_clock::now()-start).count()<<"}\n";
 }
};
int main(int argc,char**argv){if(argc<6)return 2;vector<int>p;string x;istringstream ss(argv[1]);while(getline(ss,x,','))p.push_back(stoi(x));int n=accumulate(p.begin(),p.end(),0),mode=stoi(argv[2]);if(mode<0||mode>2||(mode==2?(n<2||n%2):(n<5||n%2==0))||any_of(p.begin(),p.end(),[](int r){return r<2;}))return 2;U=stoi(argv[5]);Solver z(p,mode,argc>3?stod(argv[3]):2,argc>4?stoi(argv[4]):0);bool found=z.run();z.output(found);}
