#include <algorithm>
#include <array>
#include <fstream>
#include <iostream>
#include <numeric>
#include <stdexcept>
#include <string>
#include <vector>
using namespace std;
using ll=long long;
struct Graph { int m,n,t,k; array<vector<ll>,4> L; vector<pair<int,int>> core; };
void require(bool b,const string&s){if(!b)throw runtime_error(s);}
Graph base(int m,int n,int t,int k){require(min({m,n,t,k})>0,"positive parameters required");return {m,n,t,k,{}, {}};}
bool verify(const Graph&g){
 ll q=1LL*g.n*(g.m+g.t+g.k);if(q>50000000)throw runtime_error("verification resource limit q>50000000; no mathematical conclusion");
 if(g.L[0].size()!=size_t(g.m)||g.L[1].size()!=size_t(g.n)||g.L[2].size()!=size_t(g.n)||g.L[3].size()!=size_t(g.k))return false;
 vector<unsigned char> seen(q+1),used(q+1);vector<int>db(g.n),dc(g.n);ll count=0;
 for(auto&layer:g.L)for(ll x:layer){if(x<0||x>q||seen[x])return false;seen[x]=1;}
 auto edge=[&](ll a,ll b){ll d=llabs(a-b);if(d<1||d>q||used[d])return false;used[d]=1;++count;return true;};
 for(ll a:g.L[0])for(ll b:g.L[1])if(!edge(a,b))return false;
 vector<pair<int,int>> es=g.core;sort(es.begin(),es.end());if(adjacent_find(es.begin(),es.end())!=es.end())return false;
 for(auto [i,j]:es){if(i<0||j<0||i>=g.n||j>=g.n)return false;++db[i];++dc[j];if(!edge(g.L[1][i],g.L[2][j]))return false;}
 for(int d:db)if(d!=g.t)return false;for(int d:dc)if(d!=g.t)return false;
 for(ll c:g.L[2])for(ll d:g.L[3])if(!edge(c,d))return false;
 return count==q;
}
Graph n4w(int w){
 require(w>=1,"w>=1 required");int n=4*w;Graph g=base(1,n,2,1);
 g.L[0]={4LL*n};g.L[3]={6LL*w-1};
 for(int i=0;i<n;++i){g.L[1].push_back(i);ll c=i==0?12LL*w:i<2*w?6LL*w-1-i:i==2*w?8LL*w-1:16LL*w-i;g.L[2].push_back(c);g.core.emplace_back(i,i);g.core.emplace_back(i,(i+1)%n);}
 return g;
}
Graph matching_consecutive(int m,int n){
 require(m>=1&&n>=1,"positive parameters required");int k=m+1;bool rev=m%2;int even=rev?k:m,other=rev?m:k;
 Graph g=base(even,n,1,other);
 for(int i=0;i<n;++i){g.L[1].push_back(2LL*i);g.L[2].push_back(1LL*(other+1)*n+i);g.core.emplace_back(i,i);}
 for(int l=0;l<other;++l)g.L[3].push_back(1LL*(other+1-l)*n-1);
 for(int h=0;2*h<even;++h){ll a=1LL*(other+2*h+3)*n;g.L[0].push_back(a);g.L[0].push_back(a-1);}
 if(rev){swap(g.L[0],g.L[3]);swap(g.L[1],g.L[2]);swap(g.m,g.k);}
 return g;
}
Graph amir(int p,int t,int h,int k,bool corrected=true){
 require(p>0&&p%2&&min({t,h,k})>0,"p positive odd; t,h,k positive required");int n=p*t,m=t*h;Graph g=base(m,n,t,k);
 for(int j=0;j<p;++j)for(int s=0;s<t;++s){g.L[2].push_back(1LL*j*t+s);g.L[1].push_back(1LL*n*m+1LL*t*(p*s+(p+1)/2+(2*j)%p));}
 for(int u=0;u<h;++u)for(int r=1;r<=t;++r)g.L[0].push_back(1LL*n*m+1LL*t*(p+1)/2-1LL*u*n*t-r);
 for(int i=1;i<=k;++i)g.L[3].push_back(corrected?1LL*n*(m+t+i):1LL*t*(n+m+i));
 for(int j=0;j<p;++j)for(int l=0;l<t;++l)for(int s=0;s<t;++s)g.core.emplace_back(j*t+l,j*t+s);
 return g;
}
Graph c4_consecutive(int m,int p){
 require(m>=1&&p>=1,"positive m,p required");int k=m+1,n=2*p;bool rev=m%2;int even=rev?k:m,other=rev?m:k;
 Graph g=base(even,n,2,other);
 for(int i=0;i<p;++i){g.L[1].push_back(4LL*p-2-2*i);g.L[1].push_back(2LL*p-2-2*i);g.L[2].push_back(1LL*n*other+5LL*p-1-i);g.L[2].push_back(1LL*n*other+4LL*p-1-i);for(int j=0;j<2;++j)for(int l=0;l<2;++l)g.core.emplace_back(2*i+j,2*i+l);}
 for(int l=0;l<other;++l)g.L[3].push_back(5LL*p-1+1LL*n*l);
 for(int h=0;2*h<even;++h){ll x=1LL*n*(other+4+2*h);g.L[0].push_back(x);g.L[0].push_back(x-1);}
 if(rev){swap(g.L[0],g.L[3]);swap(g.L[1],g.L[2]);swap(g.m,g.k);for(auto&ij:g.core)swap(ij.first,ij.second);}
 return g;
}
Graph c4c6_family(int m,int k){
 if((m==1&&k==2)||(m==2&&k==3)){Graph z=base(m,5,2,k);if(m==1)z.L={vector<ll>{7},vector<ll>{15,14,9,17,10},vector<ll>{0,2,4,8,6},vector<ll>{25,24}};else z.L={vector<ll>{26,12},vector<ll>{24,20,11,22,17},vector<ll>{0,2,4,8,6},vector<ll>{35,34,25}};int off=0;for(int size:{2,3}){for(int i=0;i<size;++i){z.core.emplace_back(off+i,off+i);z.core.emplace_back(off+i,off+(i+1)%size);}off+=size;}return z;}
 if(!(k>=4&&k%2==0&&m>=k-1)){
  require(m>=4&&m%2==0&&k>=m-1,"one even outer size e>=4; other >=e-1 required");
  Graph x=c4c6_family(k,m);swap(x.L[0],x.L[3]);vector<ll>b,c;int off=0;for(int size:{2,3}){for(int i=0;i<size;++i){b.push_back(x.L[2][off+(size-i)%size]);c.push_back(x.L[1][off+(size-i)%size]);}off+=size;}x.L[1]=b;x.L[2]=c;swap(x.m,x.k);return x;
 }
 Graph g=base(m,5,2,k);
 if(k%4==2){int s=(k-2)/4;g.L[1]={0,4,1,2,3};g.L[2]={20LL*s+5,20LL*s+8,20LL*s+12,20LL*s+4,20LL*s+9};for(int i=0;i<m;++i)g.L[0].push_back(20LL*s+25+5LL*i);for(int j=0;j<s;++j){g.L[3].push_back(21+20LL*j);g.L[3].push_back(23+20LL*j);}for(int j=0;j<=s;++j){g.L[3].push_back(20LL*s+22+20LL*j);g.L[3].push_back(20LL*s+24+20LL*j);}}
 else{int s=k/4;g.L[1]={0,3,2,1,4};g.L[2]={20LL*s+3,20LL*s+7,20LL*s+10,20LL*s+11,20LL*s+6};for(int i=0;i<m;++i)g.L[0].push_back(20LL*s+15+5LL*i);for(int j=0;j<=2*s-2;++j){g.L[3].push_back(22+10LL*j);g.L[3].push_back(20LL*s+13+10LL*j);}g.L[3].push_back(40LL*s+2);g.L[3].push_back(40LL*s+4);}
 int off=0;for(int size:{2,3}){for(int i=0;i<size;++i){g.core.emplace_back(off+i,off+i);g.core.emplace_back(off+i,off+(i+1)%size);}off+=size;}return g;
}
void emit(const Graph&g){
 cout<<"{\"m\":"<<g.m<<",\"n\":"<<g.n<<",\"t\":"<<g.t<<",\"k\":"<<g.k<<",\"q\":"<<1LL*g.n*(g.m+g.t+g.k)<<",\"verified\":"<<(verify(g)?"true":"false")<<",\"layers\":[";
 for(int z=0;z<4;++z){if(z)cout<<',';cout<<'[';for(size_t i=0;i<g.L[z].size();++i){if(i)cout<<',';cout<<g.L[z][i];}cout<<']';}cout<<"]}\n";
}
int main(int argc,char**argv){try{
 if(argc>1){string mode=argv[1];if(mode=="n4w"&&argc==3)emit(n4w(stoi(argv[2])));else if(mode=="t1"&&argc==4)emit(matching_consecutive(stoi(argv[2]),stoi(argv[3])));else if(mode=="c4"&&argc==4)emit(c4_consecutive(stoi(argv[2]),stoi(argv[3])));else if(mode=="c4c6"&&argc==4)emit(c4c6_family(stoi(argv[2]),stoi(argv[3])));else if((mode=="amir"||mode=="amir-raw")&&argc==6)emit(amir(stoi(argv[2]),stoi(argv[3]),stoi(argv[4]),stoi(argv[5]),mode=="amir"));else throw runtime_error("usage: n4w w | t1 m n | c4 m p | c4c6 m k | amir p t h k | amir-raw p t h k");return 0;}
 ll a=0,b=0,c=0;for(int w=1;w<=2000;++w){require(verify(n4w(w)),"n4w failure");++a;}for(int w:{5000,10000,100000}){require(verify(n4w(w)),"large n4w failure");++a;}
 for(int n=1;n<=200;++n)for(int m=1;m<=40;++m){require(verify(matching_consecutive(m,n)),"t1 failure");++b;}
 for(int p=1;p<=19;p+=2)for(int t=1;t<=8;++t)for(int h=1;h<=6;++h)for(int k=1;k<=10;++k){require(verify(amir(p,t,h,k)),"amir failure");++c;}
 for(auto z:vector<array<int,4>>{{21,9,11,13},{101,2,7,3},{1,31,2,5},{3,7,1,1000}}){require(verify(amir(z[0],z[1],z[2],z[3])),"large amir failure");++c;}
 ll d=0;for(int p=1;p<=100;++p)for(int m=1;m<=40;++m){require(verify(c4_consecutive(m,p)),"c4 failure");++d;}
 ll f=0;for(int s=1;s<=100;++s){int e=4*s+2;for(int z:{e-1,e,e+1,2*e,e+1000}){require(verify(c4c6_family(z,e)),"c4c6 failure");require(verify(c4c6_family(e,z)),"c4c6 reversed failure");f+=2;}}for(int s:{1000,10000}){require(verify(c4c6_family(4*s+1,4*s+2)),"large c4c6 failure");++f;}
 for(int s=1;s<=100;++s){int e=4*s;for(int z:{e-1,e,e+1,2*e,e+1000}){require(verify(c4c6_family(z,e)),"c4c6 mod0 failure");require(verify(c4c6_family(e,z)),"c4c6 mod0 reversed failure");f+=2;}}for(int s:{1000,10000}){require(verify(c4c6_family(4*s-1,4*s)),"large c4c6 mod0 failure");++f;}
 require(verify(c4c6_family(1,2)),"small c4c6 failure");require(verify(c4c6_family(2,3)),"small c4c6 failure");f+=2;
 int negative=0;Graph bad=n4w(1);bad.L[1][0]=bad.L[1][1];require(!verify(bad),"duplicate accepted");++negative;
 bad=n4w(1);bad.L[0][0]=17;require(!verify(bad),"range accepted");++negative;
 bad=amir(3,2,1,1);bad.core[0]=bad.core[1];require(!verify(bad),"duplicate edge accepted");++negative;
 require(!verify(amir(3,1,1,1,false)),"raw typo example unexpectedly valid");++negative;
 try{n4w(0);throw runtime_error("invalid input accepted");}catch(const runtime_error&e){require(string(e.what())=="w>=1 required","invalid input test failed");}++negative;
 cout<<"{\"n4w_checks\":"<<a<<",\"t1_consecutive_checks\":"<<b<<",\"amir_corrected_checks\":"<<c<<",\"c4_consecutive_checks\":"<<d<<",\"new_c4c6_checks\":"<<f<<",\"negative_tests\":"<<negative<<",\"failures\":0,\"scope\":\"Finite independent full-edge checks; unbounded claims are proved separately in reports.\"}\n";
}catch(const exception&e){cerr<<e.what()<<'\n';return 1;}}
