// Exact fixed-B completion probe. A failed profile is NOT a negative Ala graph.
#include <array>
#include <vector>
#include <iostream>
#include <fstream>
#include <algorithm>
#include <numeric>
#include <functional>
using V=std::array<int,3>;
struct Type{V h;int count=0;};
bool bal(V x){return *std::max_element(x.begin(),x.end())-*std::min_element(x.begin(),x.end())<=1;}
bool fixed_completion(std::vector<Type> types,V beta,int n,int t){
 types.erase(std::remove_if(types.begin(),types.end(),[](Type x){return !x.count;}),types.end());
 std::sort(types.begin(),types.end(),[](Type a,Type b){return a.count>b.count;});
 V gamma{},K{};std::vector<int>remaining(types.size()+1);for(int i=int(types.size())-1;i>=0;i--)remaining[i]=remaining[i+1]+types[i].count;
 int vlow=(2*n+2)/3,vhigh=(2*n+4)/3,ehigh=(n*(t+2)+2)/3;
 auto dfs=[&](auto&&self,int pos)->bool{
  for(int c=0;c<3;c++)if(beta[c]+gamma[c]>vhigh || beta[c]+gamma[c]+remaining[pos]+2<vlow || K[c]>ehigh)return false;
  if(pos==int(types.size())){
   for(int a=0;a<3;a++)for(int d=0;d<3;d++){
    V v{},e{};for(int c=0;c<3;c++){v[c]=beta[c]+gamma[c]+(a==c)+(d==c);e[c]=K[c]+beta[(c-a+3)%3]+gamma[(c-d+3)%3];}
    if(bal(v)&&bal(e))return true;
   }return false;
  }
  auto item=types[pos];int L=item.count;
  for(int x0=0;x0<=L;x0++)for(int x1=0;x1<=L-x0;x1++){
   V x{x0,x1,L-x0-x1},e{};for(int c=0;c<3;c++){gamma[c]+=x[c];for(int j=0;j<3;j++)e[c]+=x[j]*item.h[(c-j+3)%3];K[c]+=e[c];}
   if(self(self,pos+1))return true;
   for(int c=0;c<3;c++){gamma[c]-=x[c];K[c]-=e[c];}
  }return false;
 };return dfs(dfs,0);
}
int main(int argc,char**argv){
 int t=argc>1?std::stoi(argv[1]):4,hi=argc>2?std::stoi(argv[2]):12;long long checked=0;
 for(int n=std::max(4,t);n<=hi;n++){
  int q=n/3,s=n%3;V beta=s==0?V{q,q,q}:s==1?V{q+1,q,q}:V{q,q+1,q+1};
  std::vector<Type>types;
  for(int a=0;a<=t;a++)for(int b=0;b<=t-a;b++){int c=t-a-b;if(std::max({a,b,c})==t)continue;if(a<=beta[0]&&b<=beta[1]&&c<=beta[2])types.push_back({V{a,b,c},0});}
  bool found=false;
  auto gen=[&](auto&&self,int pos,int left,int a,int b)->void{
   if(found||a<0||b<0)return;
   if(pos==int(types.size())){
    if(left||a||b)return;int mask=0;for(auto x:types)if(x.count)mask|=1<<((x.h[1]+2*x.h[2])%3);
    if((mask&(mask-1))==0)return; int pmask=0;for(auto x:types)if(x.count)pmask|=1<<((x.h[0]%2)+2*(x.h[1]%2)+4*(x.h[2]%2));if((pmask&(pmask-1))==0)return;
    checked++;
    if(!fixed_completion(types,beta,n,t)){
     found=true;std::cout<<"{\"status\":\"FIXED_B_OBSTRUCTION\",\"n\":"<<n<<",\"t\":"<<t<<",\"beta\":["<<beta[0]<<','<<beta[1]<<','<<beta[2]<<"],\"profiles\":[";bool first=true;for(auto x:types)if(x.count){if(!first)std::cout<<',';first=false;std::cout<<"{\"h\":["<<x.h[0]<<','<<x.h[1]<<','<<x.h[2]<<"],\"count\":"<<x.count<<'}';}std::cout<<"],\"checked\":"<<checked<<",\"not_a_negative_graph\":true}\n";
    }return;
   }
   for(int count=0;count<=left;count++){types[pos].count=count;self(self,pos+1,left-count,a-count*types[pos].h[0],b-count*types[pos].h[1]);if(found)return;}
  };gen(gen,0,n,t*beta[0],t*beta[1]);if(found)return 0;std::cerr<<"n="<<n<<" checked="<<checked<<'\n';
 }
 std::cout<<"{\"status\":\"NO_FIXED_B_OBSTRUCTION_IN_RANGE\",\"checked\":"<<checked<<",\"n_max\":"<<hi<<"}\n";
}

