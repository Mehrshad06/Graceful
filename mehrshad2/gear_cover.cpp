// Exact cover of [1,3n] by triples {d,d+u,d+v}; each u=1..n used twice.
// The u-v multigraph has a prescribed cycle partition (2-cycles allowed).
#include <algorithm>
#include <chrono>
#include <iostream>
#include <numeric>
#include <sstream>
#include <vector>
using namespace std;
struct Opt{int d,u,v;};
struct Search{int n;vector<int>parts,used,deg,chosen;vector<Opt>opts;vector<vector<int>>support,adj;double sec;long long nodes=0;bool timed=false;chrono::steady_clock::time_point start;
 Search(vector<int>p,double s):parts(p),sec(s){n=accumulate(p.begin(),p.end(),0);used.assign(3*n+1,0);deg.assign(n+1,0);adj.resize(n+1);support.resize(3*n+1);
 for(int d=1;d<=2*n;++d)for(int u=1;u<=n;++u)for(int v=u+1;v<=n;++v){int id=opts.size();opts.push_back({d,u,v});for(int z:{d,d+u,d+v})support[z].push_back(id);}}
 bool available(int id){auto&o=opts[id];return deg[o.u]<2&&deg[o.v]<2&&!used[o.d]&&!used[o.d+o.u]&&!used[o.d+o.v];}
 bool topo(){vector<int>seen(n+1,0),closed(n+1,0),wanted(n+1,0),opens;for(int p:parts)wanted[p]++;
 for(int v=1;v<=n;++v)if(deg[v]&&!seen[v]){vector<int>todo{v};seen[v]=1;int sz=0;bool done=true;while(!todo.empty()){int x=todo.back();todo.pop_back();sz++;if(deg[x]!=2)done=false;for(int y:adj[x])if(!seen[y]){seen[y]=1;todo.push_back(y);}}
 if(done){if(++closed[sz]>wanted[sz])return false;}else opens.push_back(sz);}
 int maxrem=0;for(int i=1;i<=n;++i)if(wanted[i]>closed[i])maxrem=i;for(int z:opens)if(z>maxrem)return false;return true;}
 bool dfs(){if((++nodes&255)==1&&chrono::duration<double>(chrono::steady_clock::now()-start).count()>sec){timed=true;return false;}if(chosen.size()==(size_t)n)return true;
 vector<int>cand;int best=-1;for(int z=3*n;z>=1;--z)if(!used[z]){vector<int>v;for(int id:support[z])if(available(id))v.push_back(id);if(v.empty())return false;if(best<0||v.size()<cand.size()){best=z;cand=v;}if(cand.size()==1)break;}
 for(int id:cand){auto&o=opts[id];for(int z:{o.d,o.d+o.u,o.d+o.v})used[z]=1;deg[o.u]++;deg[o.v]++;adj[o.u].push_back(o.v);adj[o.v].push_back(o.u);chosen.push_back(id);
 if(topo()&&dfs())return true;chosen.pop_back();adj[o.u].pop_back();adj[o.v].pop_back();deg[o.u]--;deg[o.v]--;for(int z:{o.d,o.d+o.u,o.d+o.v})used[z]=0;if(timed)return false;}return false;}
 void run(){start=chrono::steady_clock::now();bool ok=false;if(n%3!=1)ok=dfs();cout<<"{\"status\":\""<<(n%3==1?"DIVISIBILITY_OBSTRUCTION":ok?"FOUND":timed?"UNKNOWN":"EXHAUSTED_TEMPLATE")<<"\",\"nodes\":"<<nodes<<",\"triples\":[";if(ok)for(size_t i=0;i<chosen.size();++i){auto&o=opts[chosen[i]];cout<<(i?",":"")<<"["<<o.d<<","<<o.u<<","<<o.v<<"]";}cout<<"]}\n";}
};int main(int argc,char**argv){if(argc<2)return 2;vector<int>p;string a;istringstream ss(argv[1]);while(getline(ss,a,','))p.push_back(stoi(a));Search s(p,argc>2?stod(argv[2]):0.5);s.run();}
