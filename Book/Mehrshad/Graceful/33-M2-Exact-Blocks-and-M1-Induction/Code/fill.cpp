#include <algorithm>
#include <array>
#include <chrono>
#include <iostream>
#include <numeric>
#include <random>
#include <vector>
using namespace std;
struct Row {int b,x,y; array<int,3> d;};
struct Solver {
 int r,s,n,A,seed; double seconds; bool timeout=false;
 vector<Row> rows;vector<vector<int>> opts;vector<int> deg,usedB,usedD,chosen,answer,parent,sz;long long nodes=0;
 chrono::steady_clock::time_point begin;
 Solver(int R,int S,int a,int sd,double t):r(R),s(S),n(2*R+3*S),A(a),seed(sd),seconds(t){
  int whole;cin>>whole;
  int q=5*whole;vector<int> C(n),target(3*n);vector<bool> forbidden(q+1);
  for(int &x:C)cin>>x;
  for(int &x:target)cin>>x;
  int count;cin>>count;for(int i=0,x;i<count;i++){cin>>x;forbidden[x]=true;}
  deg.assign(n,0);usedB.assign(q+1,0);usedD.assign(q+1,1);opts.resize(q+1);
  for(int d:target)usedD[d]=0;
  for(int b=0;b<=q;b++)if(!forbidden[b])for(int x=0;x<n;x++)for(int y=x+1;y<n;y++){
   array<int,3>d={abs(b-A),abs(b-C[x]),abs(b-C[y])};sort(d.begin(),d.end());
   if(d[0]<1||adjacent_find(d.begin(),d.end())!=d.end()||any_of(d.begin(),d.end(),[&](int v){return usedD[v];}))continue;
   int id=rows.size();rows.push_back({b,x,y,d});for(int k:d)opts[k].push_back(id);
  }
  mt19937 rng(seed);for(auto&o:opts)shuffle(o.begin(),o.end(),rng);
 }
 int find(int x){while(parent[x]!=x)x=parent[x];return x;}
 void components(){parent.resize(n);iota(parent.begin(),parent.end(),0);sz.assign(n,1);for(int id:chosen){auto [b,x,y,d]=rows[id];x=find(x);y=find(y);if(x!=y){parent[y]=x;sz[x]+=sz[y];}}}
 int possible(int id){auto &e=rows[id];if(usedB[e.b]||deg[e.x]==2||deg[e.y]==2)return -1;for(int d:e.d)if(usedD[d])return -1;
  int a=find(e.x),b=find(e.y);if(a==b){int q=sz[a];return(q==2&&r)||(q==3&&s)?q:-1;}
  return sz[a]+sz[b]>(s?3:2)?-1:0;
 }
 bool dfs(){
  if((++nodes&1023)==1&&chrono::duration<double>(chrono::steady_clock::now()-begin).count()>seconds){timeout=true;return false;}
  if(int(chosen.size())==n){if(r||s)return false;for(int d:deg)if(d!=2)return false;answer=chosen;return true;}
  components();vector<int> branch;vector<vector<int>> incident(n);
  for(int d=1;d<int(opts.size());d++)if(!usedD[d]){
   vector<int> ok;for(int id:opts[d])if(possible(id)>=0)ok.push_back(id);
   if(ok.empty())return false;
   if(branch.empty()||ok.size()<branch.size())branch=move(ok);
  }
  for(int id=0;id<int(rows.size());id++)if(possible(id)>=0){incident[rows[id].x].push_back(id);incident[rows[id].y].push_back(id);}
  for(int x=0;x<n;x++)if(deg[x]<2){int need=2-deg[x];if(incident[x].size()<size_t(need))return false;if(incident[x].size()==size_t(need)){branch={incident[x][0]};break;}if(need==1&&incident[x].size()<branch.size())branch=incident[x];}
  for(int id:branch){components();int closed=possible(id);if(closed<0)continue;auto&e=rows[id];
   usedB[e.b]=1;for(int d:e.d)usedD[d]=1;deg[e.x]++;deg[e.y]++;if(closed==2)--r;if(closed==3)--s;chosen.push_back(id);
   if(dfs())return true;
   chosen.pop_back();if(closed==2)++r;if(closed==3)++s;deg[e.x]--;deg[e.y]--;usedB[e.b]=0;for(int d:e.d)usedD[d]=0;
   if(timeout)break;
  }return false;
 }
 void run(){begin=chrono::steady_clock::now();bool found=dfs();cout<<"{\"status\":\""<<(found?"FOUND":timeout?"UNKNOWN":"EXHAUSTED_TEMPLATE")<<"\",\"n\":"<<n<<",\"A\":"<<A<<",\"nodes\":"<<nodes<<",\"stars\":[";bool comma=false;for(int id:answer){auto&e=rows[id];cout<<(comma?",":"")<<'['<<e.b<<','<<e.x<<','<<e.y<<']';comma=true;}cout<<"]}\n";}
};
int main(int argc,char**argv){if(argc!=6)return 2;int r=stoi(argv[1]),s=stoi(argv[2]),a=stoi(argv[3]);if(r<0||s<0||2*r+3*s<2)return 2;Solver z(r,s,a,stoi(argv[4]),stod(argv[5]));z.run();}
