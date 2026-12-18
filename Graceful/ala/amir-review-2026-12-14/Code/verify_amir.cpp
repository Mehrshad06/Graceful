#include <algorithm>
#include <array>
#include <cstdlib>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>
using namespace std;
using I=long long;
struct Graph {int p,t,h,k,n,m; I q; array<vector<I>,4> labels;};
Graph construct(int p,int t,int h,int k,bool message=false){
 if(p<=0 || p%2==0 || min({t,h,k})<=0) throw runtime_error("p must be positive odd; t,h,k must be positive");
 __int128 nn=(__int128)p*t,mm=(__int128)t*h,qq=nn*(mm+t+k);
 if(nn>1000000 || mm>1000000 || qq>3000000) throw runtime_error("verification resource limit: q<=3000000");
 Graph g{p,t,h,k,(int)nn,(int)mm,(I)qq,{}};I H=(I)g.n*g.m+(I)t*(p+1)/2;
 for(int u=0;u<h;u++)for(int r=1;r<=t;r++)g.labels[0].push_back(H-(I)u*g.n*t-r);
 for(int j=0;j<p;j++)for(int l=0;l<t;l++)g.labels[1].push_back(H+(I)t*(p*l+(2*j)%p));
 for(int j=0;j<p;j++)for(int s=0;s<t;s++)g.labels[2].push_back((I)j*t+s);
 for(int i=1;i<=k;i++)g.labels[3].push_back(message?(I)t*(g.n+g.m+i):(I)g.n*(g.m+t+i));
 return g;
}
bool check(const Graph&g,string&why){
 const auto&A=g.labels[0];const auto&B=g.labels[1];const auto&C=g.labels[2];const auto&D=g.labels[3];
 if(A.size()!=size_t(g.m)||B.size()!=size_t(g.n)||C.size()!=size_t(g.n)||D.size()!=size_t(g.k)){why="layer size mismatch";return false;}
 vector<unsigned char> used(g.q+1),edges(g.q+1);I count=0;
 for(auto&layer:g.labels)for(I x:layer){if(x<0||x>g.q){why="vertex label out of range";return false;}if(used[x]){why="repeated vertex label "+to_string(x);return false;}used[x]=1;}
 auto edge=[&](I a,I b){I d=llabs(a-b);if(d<=0||d>g.q){why="edge difference out of range";return false;}if(edges[d]){why="repeated edge difference "+to_string(d);return false;}edges[d]=1;count++;return true;};
 for(I a:A)for(I b:B)if(!edge(a,b))return false;
 vector<int> degB(g.n),degC(g.n);
 for(int j=0;j<g.p;j++)for(int l=0;l<g.t;l++)for(int s=0;s<g.t;s++){
  int b=j*g.t+l,c=j*g.t+s;degB[b]++;degC[c]++;if(!edge(B[b],C[c]))return false;
 }
 for(int i=0;i<g.n;i++)if(degB[i]!=g.t||degC[i]!=g.t){why="core degree mismatch";return false;}
 for(I c:C)for(I d:D)if(!edge(c,d))return false;
 if(count!=g.q){why="edge count mismatch";return false;}
 for(I d=1;d<=g.q;d++)if(!edges[d]){why="missing edge difference";return false;}
 why="all vertex and edge conditions verified";return true;
}
void emit(const Graph&g){string why;bool ok=check(g,why);cout<<"{\"p\":"<<g.p<<",\"t\":"<<g.t<<",\"h\":"<<g.h<<",\"k\":"<<g.k<<",\"n\":"<<g.n<<",\"m\":"<<g.m<<",\"q\":"<<g.q<<",\"verified\":"<<(ok?"true":"false")<<",\"reason\":\""<<why<<"\",\"layers\":[";
 for(int z=0;z<4;z++){if(z)cout<<',';cout<<'[';for(size_t i=0;i<g.labels[z].size();i++){if(i)cout<<',';cout<<g.labels[z][i];}cout<<']';}cout<<"]}\n";}
int main(int argc,char**argv){try{
 if(argc==2&&string(argv[1])=="--test"){
  int checks=0;string why;
  for(int p=1;p<=19;p+=2)for(int t=1;t<=8;t++)for(int h=1;h<=8;h++)for(int k=1;k<=8;k++){
   auto g=construct(p,t,h,k);if(!check(g,why))throw runtime_error(why);checks++;
  }
  if(check(construct(3,1,1,1,true),why))throw runtime_error("incorrect message formula unexpectedly accepted");
  if(!check(construct(3,2,2,5),why))throw runtime_error("handwritten example failed");
  cout<<"{\"correct_formula_graphs\":"<<checks<<",\"handwritten_example_verified\":true,\"message_counterexample_rejected\":true,\"failures\":0}\n";return 0;
 }
 if((argc==6||argc==7)&&string(argv[1])=="--construct"){
  bool message=argc==7&&string(argv[6])=="--message";if(argc==7&&!message)throw runtime_error("unknown option");
  emit(construct(stoi(argv[2]),stoi(argv[3]),stoi(argv[4]),stoi(argv[5]),message));return 0;
 }
 throw runtime_error("usage: --test | --construct p t h k [--message]");
}catch(const exception&e){cerr<<e.what()<<'\n';return 1;}}
