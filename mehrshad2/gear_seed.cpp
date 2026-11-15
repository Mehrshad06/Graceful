// A gear seed with A=n, C_i=i, B_i>n. Each B gives three differences.
// Exact-cover search; EXHAUSTED means only this fixed C order fails.
#include <algorithm>
#include <chrono>
#include <iostream>
#include <vector>
using namespace std;
struct Option{int x;vector<int>d;};
struct Gear{int n;double sec;vector<vector<Option>>opts;vector<int>b,used;long long nodes=0;bool timed=false;chrono::steady_clock::time_point start;
 Gear(int N,double S):n(N),sec(S){opts.resize(n);b.assign(n,-1);used.assign(3*n+1,0);for(int i=0;i<n;++i)for(int x=n+1;x<=3*n;++x){int j=(i+1)%n;vector<int>d{x-n,x-i,x-j};if(d[0]!=d[1]&&d[0]!=d[2]&&d[1]!=d[2])opts[i].push_back({x,d});}}
 bool dfs(int depth){if((++nodes&1023)==1&&chrono::duration<double>(chrono::steady_clock::now()-start).count()>sec){timed=true;return false;}if(depth==n)return true;int best=-1;vector<int>choices;for(int i=0;i<n;++i)if(b[i]<0){vector<int>v;for(int a=0;a<(int)opts[i].size();++a){bool ok=true;for(int d:opts[i][a].d)if(used[d])ok=false;if(ok)v.push_back(a);}if(v.empty())return false;if(best<0||v.size()<choices.size()){best=i;choices=v;}}
 // Every unused difference must have an available support.
 for(int d=3*n;d>=1;--d)if(!used[d]){bool has=false;for(int i=0;i<n&&!has;++i)if(b[i]<0)for(auto&o:opts[i]){bool ok=true,contains=false;for(int z:o.d){if(used[z])ok=false;if(z==d)contains=true;}if(ok&&contains){has=true;break;}}if(!has)return false;}
 for(int a:choices){auto&o=opts[best][a];b[best]=o.x;for(int d:o.d)used[d]=1;if(dfs(depth+1))return true;for(int d:o.d)used[d]=0;b[best]=-1;if(timed)return false;}return false;}
 void run(){start=chrono::steady_clock::now();bool f=dfs(0);cout<<"{\"n\":"<<n<<",\"status\":\""<<(f?"FOUND":timed?"UNKNOWN":"EXHAUSTED_FIXED_ORDER")<<"\",\"nodes\":"<<nodes<<",\"B\":[";if(f)for(int i=0;i<n;++i)cout<<(i?",":"")<<b[i];cout<<"]}\n";}
};int main(int argc,char**argv){if(argc<2)return 2;Gear g(stoi(argv[1]),argc>2?stod(argv[2]):0.2);g.run();}
