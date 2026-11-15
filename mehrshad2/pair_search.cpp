// Exact-cover search for beta, with gamma fixed first. A negative result here
// rejects only that gamma, not gracefulness and not existence of another pair.
#include <algorithm>
#include <chrono>
#include <iostream>
#include <numeric>
#include <random>
#include <sstream>
#include <string>
#include <vector>
using namespace std;
struct Search {
 vector<int>p,g,b,usedB,usedD;vector<pair<int,int>>ends;int n,L;long long nodes=0;bool timed=false;double seconds;chrono::steady_clock::time_point start;
 Search(vector<int>P,double sec):p(P),seconds(sec){n=accumulate(p.begin(),p.end(),0);L=-n/2;int o=0;for(int r:p){for(int i=0;i<r;++i)ends.push_back({o+i,o+(i+1)%r});o+=r;}g.resize(n);iota(g.begin(),g.end(),0);}
 bool dfs(int depth){
  if((++nodes&1023)==1 && chrono::duration<double>(chrono::steady_clock::now()-start).count()>seconds){timed=true;return false;}
  if(depth==n)return true;
  int best=-1;vector<int>opts;
  for(int i=0;i<n;++i)if(b[i]<0){vector<int>cur;auto[u,v]=ends[i];
   for(int x=0;x<n;++x)if(!usedB[x]){int a=2*g[u]-x-L,c=2*g[v]-x-L;if(a>=0&&a<2*n&&c>=0&&c<2*n&&!usedD[a]&&!usedD[c])cur.push_back(x);}
   if(cur.empty())return false;if(best<0||cur.size()<opts.size()){best=i;opts=cur;}if(opts.size()==1)break;
  }
  auto[u,v]=ends[best];for(int x:opts){int a=2*g[u]-x-L,c=2*g[v]-x-L;b[best]=x;usedB[x]=usedD[a]=usedD[c]=1;
   if(dfs(depth+1))return true;usedB[x]=usedD[a]=usedD[c]=0;b[best]=-1;if(timed)return false;
  }return false;
 }
 bool run(){start=chrono::steady_clock::now();b.assign(n,-1);usedB.assign(n,0);usedD.assign(2*n,0);return dfs(0);}
};
int main(int argc,char**argv){if(argc<2)return 2;vector<int>p;string z;istringstream ss(argv[1]);while(getline(ss,z,','))p.push_back(stoi(z));Search s(p,argc>2?stod(argv[2]):0.2);if(s.n%2){cerr<<"n must be even\n";return 2;}int tries=argc>3?stoi(argv[3]):1;mt19937 rng(12345);bool ok=false;int trial=0;long long total=0;
 for(;trial<tries;++trial){if(trial)shuffle(s.g.begin(),s.g.end(),rng);s.timed=false;ok=s.run();total+=s.nodes;if(ok)break;}
 cout<<"{\"status\":\""<<(ok?"FOUND":"NO_PAIR_FOUND")<<"\",\"trials\":"<<min(trial+1,tries)<<",\"last_timed_out\":"<<(s.timed?"true":"false")<<",\"nodes\":"<<total<<",\"beta\":[";
 if(ok)for(int i=0;i<s.n;++i)cout<<(i?",":"")<<s.b[i];cout<<"],\"gamma\":[";if(ok)for(int i=0;i<s.n;++i)cout<<(i?",":"")<<s.g[i];cout<<"]}\n";
}
