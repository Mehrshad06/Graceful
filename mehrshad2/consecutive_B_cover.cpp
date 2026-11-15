// Exact cover with B_i=i, A_0=4n, k=1, connected core. A failed
// bounded search does not decide gracefulness, even within this template.
#include <algorithm>
#include <chrono>
#include <cstdlib>
#include <iostream>
#include <numeric>
#include <vector>
using namespace std;
struct Row{int j,c,e[3];};
int n,d;long long nodes=0;bool timed=false;double seconds;
vector<Row> rows;vector<vector<int>> cols;vector<int> used,vc,done,answer;
auto start=chrono::steady_clock::now();
bool ok(int i){auto&r=rows[i];return !done[r.j]&&!vc[r.c]&&!used[r.e[0]]&&!used[r.e[1]]&&!used[r.e[2]];}
bool dfs(int depth){
 ++nodes;if((nodes&4095)==0&&chrono::duration<double>(chrono::steady_clock::now()-start).count()>seconds){timed=true;return false;}
 if(depth==n)return true;
 vector<int> options;int best=100000;
 for(int j=0;j<4*n;j++){
  if(j<n?done[j]:used[j-n+1])continue;
  vector<int> v;for(int i:cols[j])if(ok(i)){v.push_back(i);if((int)v.size()>=best)break;}
  if(v.empty())return false;
  if((int)v.size()<best){best=v.size();options=move(v);if(best==1)break;}
 }
 for(int i:options){auto&r=rows[i];done[r.j]=vc[r.c]=1;for(int e:r.e)used[e]=1;answer[r.j]=r.c;
  if(dfs(depth+1))return true;
  done[r.j]=vc[r.c]=0;for(int e:r.e)used[e]=0;if(timed)return false;
 }return false;
}
int main(int argc,char**argv){
 n=atoi(argv[1]);seconds=argc>2?atof(argv[2]):2;start=chrono::steady_clock::now();
 vector<int> ds;for(int x=n;x<4*n;x++)ds.push_back(x);
 stable_sort(ds.begin(),ds.end(),[](int a,int b){return abs(2*a-9*n/2)<abs(2*b-9*n/2);});
 bool found=false;int tried=0;
 for(int dd:ds){d=dd;++tried;rows.clear();cols.assign(4*n,{});used.assign(3*n+1,0);vc.assign(4*n+1,0);done.assign(n,0);answer.assign(n,-1);
  for(int j=0;j<n;j++)for(int c=n;c<4*n;c++)if(c!=d){
   Row r{j,c,{abs(c-j),abs(c-(j+n-1)%n),abs(c-d)}};
   if(*max_element(r.e,r.e+3)>3*n||*min_element(r.e,r.e+3)<1||r.e[0]==r.e[1]||r.e[0]==r.e[2]||r.e[1]==r.e[2])continue;
   int i=rows.size();rows.push_back(r);cols[j].push_back(i);for(int e:r.e)cols[n+e-1].push_back(i);
  }
  if(dfs(0)){found=true;break;}if(timed)break;
 }
 cout<<"{\"n\":"<<n<<",\"status\":\""<<(found?"FOUND":timed?"UNKNOWN":"EXHAUSTED_TEMPLATE")<<"\",\"nodes\":"<<nodes<<",\"D_tried\":"<<tried<<",\"D\":"<<d<<",\"C\":[";
 if(found)for(int i=0;i<n;i++)cout<<(i?",":"")<<answer[i];cout<<"]}\n";
}
