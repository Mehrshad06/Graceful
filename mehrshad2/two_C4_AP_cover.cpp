// Connected core, B_i=i, A=(k+3)n, D an AP. Restricted exact cover.
#include <algorithm>
#include <chrono>
#include <cstdlib>
#include <iostream>
#include <numeric>
#include <vector>
using namespace std;
struct Row{int j,c;vector<int> e;};
int n,k,q,E,db,step,matchmask=1;long long nodes=0;bool timed=false;double seconds;
vector<Row> rows;vector<vector<int>> cols;vector<int> used,vc,done,answer,D;
auto start=chrono::steady_clock::now();
bool ok(int i){auto&r=rows[i];if(done[r.j]||vc[r.c])return false;for(int e:r.e)if(used[e])return false;return true;}
bool dfs(int depth){
 ++nodes;if((nodes&4095)==0&&chrono::duration<double>(chrono::steady_clock::now()-start).count()>seconds){timed=true;return false;}
 if(depth==n)return true;vector<int> options;int best=100000;
 for(int j=0;j<q;j++){
  if(j<n?done[j]:used[j-n+1])continue;
  vector<int> v;for(int i:cols[j])if(ok(i)){v.push_back(i);if((int)v.size()>=best)break;}
  if(v.empty())return false;
  if((int)v.size()<best){best=v.size();options=move(v);if(best==1)break;}
 }
 for(int i:options){auto&r=rows[i];done[r.j]=vc[r.c]=1;for(int e:r.e)used[e]=1;answer[r.j]=r.c;
  if(dfs(depth+1))return true;done[r.j]=vc[r.c]=0;for(int e:r.e)used[e]=0;if(timed)return false;
 }return false;
}
int main(int argc,char**argv){
 if(argc<3||atoi(argv[1])!=4||atoi(argv[2])<1||(argc>4&&(atoi(argv[4])<1||atoi(argv[4])>3))){cerr<<"usage: two_C4_AP_cover 4 k>=1 [seconds] [xor_pairing=1,2,3]\n";return 2;}
 n=atoi(argv[1]);k=atoi(argv[2]);if(argc>4)matchmask=atoi(argv[4]);seconds=argc>3?atof(argv[3]):2;q=(k+3)*n;E=q-n;start=chrono::steady_clock::now();
 vector<int> steps;for(int s=1;s<q-n and s*(k-1)<q-n;s++)steps.push_back(s);
 stable_sort(steps.begin(),steps.end(),[](int a,int b){return abs(2*a-n)<abs(2*b-n);});
 bool found=false;int tried=0;
 for(int s:steps){step=s;for(int x=n;x+(k-1)*s<q;x++){
  db=x;D.clear();for(int l=0;l<k;l++)D.push_back(x+l*s);++tried;
  rows.clear();cols.assign(q,{});used.assign(E+1,0);vc.assign(q+1,0);done.assign(n,0);answer.assign(n,-1);
  for(int j=0;j<n;j++)for(int c=n;c<q;c++)if(find(D.begin(),D.end(),c)==D.end()){
   Row r{j,c,{abs(c-j),abs(c-(j^matchmask))}};for(int d:D)r.e.push_back(abs(c-d));
   vector<int> es=r.e;sort(es.begin(),es.end());if(es.front()<1||es.back()>E||adjacent_find(es.begin(),es.end())!=es.end())continue;
   int i=rows.size();rows.push_back(r);cols[j].push_back(i);for(int e:r.e)cols[n+e-1].push_back(i);
  }
  if(dfs(0)){found=true;break;}if(timed)break;
 }if(found||timed)break;}
 cout<<"{\"n\":"<<n<<",\"k\":"<<k<<",\"status\":\""<<(found?"FOUND":timed?"UNKNOWN":"EXHAUSTED_AP_TEMPLATE")<<"\",\"nodes\":"<<nodes<<",\"D_sets_tried\":"<<tried<<",\"D\":[";
 if(found)for(int i=0;i<k;i++)cout<<(i?",":"")<<D[i];cout<<"],\"C\":[";
 if(found)for(int i=0;i<n;i++)cout<<(i?",":"")<<answer[i];cout<<"]}\n";
}
