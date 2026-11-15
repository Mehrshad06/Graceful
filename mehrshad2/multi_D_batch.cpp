// Exact feasibility search for Ala(m,G,k), G a union of even cycles.
// Wavefront idea follows old tgen/gsearch.h; graph construction and solver rewritten.
// No core rotation symmetry is assumed. Outputs FOUND / EXHAUSTED / UNKNOWN.
#include <algorithm>
#include <chrono>
#include <cmath>
#include <iostream>
#include <numeric>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>
using namespace std;
struct Solver {
 int parameter=20; vector<int> dOffsets,dPrefix,aFixed,dLabels; int gStep=1; vector<int> bOrder; int m,n,k,V,q; vector<int> parts,lab,who,used; vector<vector<int>> adj;
 long long nodes=0; bool found=false,timed=false,sym=true; double limit;
 chrono::steady_clock::time_point start;
 Solver(int M,int K,vector<int> P,double T,bool symmetry):m(M),k(K),parts(P),sym(symmetry),limit(T){
  n=accumulate(parts.begin(),parts.end(),0); V=m+2*n+k; q=n*(m+k+2);
  if(m<1||k<1||n<3||V>q+1||q>10000) throw runtime_error("invalid parameters or q>10000");
  adj.resize(V); lab.assign(V,-1); who.assign(q+1,-1); used.assign(q+1,0);
  auto add=[&](int u,int v){adj[u].push_back(v);adj[v].push_back(u);};
  for(int a=0;a<m;++a)for(int b=0;b<n;++b)add(a,m+b);
  int off=0;
  for(int r:parts){if(r<2)throw runtime_error("cycle half-length must be >=2");
   for(int i=0;i<r;++i){add(m+off+i,m+n+off+i);add(m+off+i,m+n+off+(i+1)%r);} off+=r;
  }
  for(int c=0;c<n;++c)for(int d=0;d<k;++d)add(m+n+c,m+2*n+d);
 }
 bool allowed(int v){
  if(!sym)return true;
  int base=v<m?0:v>=m+2*n?m+2*n:-1;
  if(base>=0)for(int u=base;u<v;++u)if(lab[u]<0)return false;
  return true;
 }
 bool assign(int v,int x){
 if(x<0||x>q)return false;
 if(v>=m+n && v<m+2*n && !dLabels.empty() && x>=*min_element(dLabels.begin()+dPrefix.size(),dLabels.end()) && x<=*max_element(dLabels.begin()+dPrefix.size(),dLabels.end()))return false;
  if(lab[v]>=0||who[x]>=0)return false;
  vector<int> ds;
  for(int w:adj[v])if(lab[w]>=0){int d=abs(x-lab[w]);
   if(d==0||used[d]||find(ds.begin(),ds.end(),d)!=ds.end())return false;
   ds.push_back(d);
  }
  lab[v]=x;who[x]=v;for(int d:ds)++used[d];return true;
 }
 void undo(int v){int x=lab[v];for(int w:adj[v])if(lab[w]>=0)--used[abs(x-lab[w])];who[x]=-1;lab[v]=-1;}
 bool stop(){return found||timed;}
 void dfs(int top,int count){
  if(stop())return;
  ++nodes;
  if((nodes&1023)==1 && chrono::duration<double>(chrono::steady_clock::now()-start).count()>=limit){timed=true;return;}
  int d=top;while(d>0&&used[d])--d;
  if(d==0){if(count==V)found=true;return;}
  if(count==V)return;
  for(int x=0;x+d<=q&&!stop();++x){int y=x+d,u=who[x],v=who[y];
   if(u>=0&&v>=0)continue;
   if(u>=0||v>=0){int a=u>=0?u:v,z=u>=0?y:x;
    for(int b:adj[a])if(lab[b]<0&&allowed(b)&&assign(b,z)){
     dfs(d-1,count+1);if(found)return;undo(b);if(stop())return;
    }
   }else{
    for(int a=0;a<V&&!stop();++a)if(lab[a]<0&&allowed(a))
     for(int b:adj[a])if(lab[b]<0){
      // At the empty root complement f -> q-f swaps the endpoint orientation.
      if(count==0&&sym&&b<a)continue;
      if(!assign(a,x))continue;
      if(allowed(b)&&assign(b,y)){dfs(d-1,count+2);if(found)return;undo(b);}
      undo(a);if(stop())return;
     }
   }
  }
 }
 void run(){start=chrono::steady_clock::now();
 if(gStep<1)throw runtime_error("positive B step required");
 if(bOrder.empty()){bOrder.resize(n);iota(bOrder.begin(),bOrder.end(),0);}
 auto sortedOrder=bOrder;sort(sortedOrder.begin(),sortedOrder.end());
 if((int)sortedOrder.size()!=n)throw runtime_error("B order size");
 for(int i=0;i<n;i++)if(sortedOrder[i]!=i)throw runtime_error("B order permutation");
 if(gStep*(n-1)>q)return;
 if(parameter<1 || dOffsets.empty())throw runtime_error("positive parameter and nonempty streams required");
 dLabels=dPrefix;int period=n*(int)dOffsets.size();
 for(int d:dOffsets)for(int t=0;t<parameter;t++)dLabels.push_back(d+period*t);
 if((int)dLabels.size()!=k)throw runtime_error("D count");
 if(!aFixed.empty() && (int)aFixed.size()!=m)throw runtime_error("A size");
 for(int a=0;a<m;a++)if(!assign(a,aFixed.empty()?q-a:aFixed[a]))return;
 for(int i=0;i<n;i++)if(!assign(m+i,gStep*bOrder[i]))return;
 for(int i=0;i<k;i++)if(!assign(m+2*n+i,dLabels[i]))return;
 dfs(q,n+m+k);
}
 void output(){
  cout<<"{\"status\":\""<<(found?"FOUND":timed?"UNKNOWN":"EXHAUSTED")<<"\",\"m\":"<<m<<",\"n\":"<<n<<",\"k\":"<<k<<",\"parts\":[";
  for(size_t i=0;i<parts.size();++i)cout<<(i?",":"")<<parts[i];
  cout<<"],\"q\":"<<q<<",\"nodes\":"<<nodes<<",\"seconds\":"<<chrono::duration<double>(chrono::steady_clock::now()-start).count()<<",\"labels\":[";
  if(found)for(int i=0;i<V;++i)cout<<(i?",":"")<<lab[i];
  cout<<"]}\n";
 }
};
int single_main(int argc,char**argv){try{
 if(argc<4){cerr<<"usage: t2_exact m k cycle_half_lengths_csv [seconds=2] [sym=1]\n";return 2;}
 vector<int>p;string s;istringstream ss(argv[3]);while(getline(ss,s,','))p.push_back(stoi(s));
 Solver z(stoi(argv[1]),stoi(argv[2]),p,argc>4?stod(argv[4]):2,argc>5?stoi(argv[5])!=0:true);if(argc>6)z.gStep=stoi(argv[6]);
if(argc>7){istringstream os(argv[7]);while(getline(os,s,','))z.bOrder.push_back(stoi(s));}
if(argc>8){istringstream os(argv[8]);while(getline(os,s,','))z.dOffsets.push_back(stoi(s));}
if(argc>9 && string(argv[9])!="-"){istringstream os(argv[9]);while(getline(os,s,','))z.dPrefix.push_back(stoi(s));}
if(argc>10 && string(argv[10])!="-"){istringstream os(argv[10]);while(getline(os,s,','))z.aFixed.push_back(stoi(s));}
if(argc>11)z.parameter=stoi(argv[11]);
z.run();z.output();return 0;
}catch(const exception&e){cerr<<e.what()<<'\n';return 2;}}


int main(){string line;while(getline(cin,line)){
 vector<string> args={"multi_D_batch"};istringstream ss(line);string x;
 while(ss>>x)args.push_back(x);vector<char*> av;
 for(auto&arg:args)av.push_back(arg.data());
 if(single_main((int)av.size(),av.data()))return 2;
}return 0;}
