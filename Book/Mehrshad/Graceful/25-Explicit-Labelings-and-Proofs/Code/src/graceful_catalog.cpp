// Search-free constructions from independently verified finite core certificates.
// All mathematical domains are stated in the accompanying Persian reports.
#include <algorithm>
#include <array>
#include <iostream>
#include <numeric>
#include <sstream>
#include <stdexcept>
#include <string>
#include <tuple>
#include <vector>
using namespace std;using ll=long long;
struct Certificate{int n,mode;vector<int>parts,b,c;};
#include "core_catalog.hpp"
struct Unsupported:runtime_error{using runtime_error::runtime_error;};
struct Graph{int m,k,n,mode,certificate;vector<int>parts;array<vector<ll>,4>L;};
void need(bool ok,const string&message){if(!ok)throw runtime_error(message);}
vector<int> parse(const string&s){vector<int>p;string x;istringstream ss(s);while(getline(ss,x,','))p.push_back(stoi(x));need(!p.empty(),"nonempty cycle partition required");for(int r:p)need(r>=2,"half-length >=2 required");need(is_sorted(p.begin(),p.end()),"sorted cycle half-lengths required");return p;}
bool valid_certificate(const Certificate&c){
 int n=c.n;if(n<2||c.mode<0||c.mode>2||int(c.b.size())!=n||int(c.c.size())!=n||accumulate(c.parts.begin(),c.parts.end(),0)!=n||!is_sorted(c.parts.begin(),c.parts.end()))return false;
 for(int r:c.parts)if(r<2)return false;
 if(c.mode==2?(n%2!=0):(n<5||n%2==0))return false;
 vector<int>b=c.b,cc=c.c,wantC,diffs,target;sort(b.begin(),b.end());sort(cc.begin(),cc.end());for(int i=0;i<n;++i)if(b[i]!=i)return false;
 int shift=(n+(c.mode==0?3:c.mode==1?1:2))/2;
 for(int i=0;i<n;++i)wantC.push_back(c.mode==2?shift+2*i:shift+4*(i/2)+(i%2)*(c.mode==0?1:3));
 if(cc!=wantC)return false;
 int off=0;for(int r:c.parts){for(int i=0;i<r;++i)for(int j:{i,(i+1)%r})diffs.push_back(c.c[off+j]-c.b[off+i]);off+=r;}
 if(c.mode==0){for(int d=1;d<2*n;++d)target.push_back(d);target.push_back(2*n+1);}else if(c.mode==1){target.push_back(0);for(int d=2;d<=2*n;++d)target.push_back(d);}else for(int d=1;d<=2*n;++d)target.push_back(d);
 sort(diffs.begin(),diffs.end());return diffs==target;
}
bool verify(const Graph&g){
 ll q=ll(g.n)*(ll(g.m)+g.k+2);if(q>50000000)throw runtime_error("verification resource limit q>50000000; no mathematical conclusion");
 if(g.m<1||g.k<1||g.n<2||accumulate(g.parts.begin(),g.parts.end(),0)!=g.n)return false;
 if(g.L[0].size()!=size_t(g.m)||g.L[1].size()!=size_t(g.n)||g.L[2].size()!=size_t(g.n)||g.L[3].size()!=size_t(g.k))return false;
 vector<unsigned char> seen(q+1),used(q+1);ll count=0;
 for(const auto&layer:g.L)for(ll x:layer){if(x<0||x>q||seen[x])return false;seen[x]=1;}
 auto edge=[&](ll x,ll y){ll d=llabs(x-y);if(d<1||d>q||used[d])return false;used[d]=1;++count;return true;};
 for(ll a:g.L[0])for(ll b:g.L[1])if(!edge(a,b))return false;
 int off=0;for(int r:g.parts){if(r<2)return false;for(int i=0;i<r;++i)for(int j:{i,(i+1)%r})if(!edge(g.L[1][off+i],g.L[2][off+j]))return false;off+=r;}
 for(ll c:g.L[2])for(ll d:g.L[3])if(!edge(c,d))return false;
 return count==q;
}
Graph reverse_layers(Graph g){
 swap(g.L[0],g.L[3]);vector<ll>b,c;int off=0;for(int r:g.parts){for(int i=0;i<r;++i){b.push_back(g.L[2][off+(r-i)%r]);c.push_back(g.L[1][off+(r-i)%r]);}off+=r;}g.L[1]=move(b);g.L[2]=move(c);swap(g.m,g.k);return g;
}
Graph direct(const Certificate&c,int id,int m,int k){
 need(valid_certificate(c),"invalid core certificate");int n=c.n;Graph g{m,k,n,c.mode,id,c.parts,{}};
 for(int b:c.b)g.L[1].push_back(b);
 if(c.mode==2){need(k>=2&&k%2==0,"positive even last order required");ll X=ll(k)*n+n/2+1;for(int x:c.c)g.L[2].push_back(ll(k)*n+x);for(int j=0;j<k/2;++j)for(int e=0;e<2;++e)g.L[3].push_back(X-1-e-2LL*n*j);}
 else if(c.mode==0){need(k>=6&&k%4==2&&m>=k-1,"k=4s+2>=6 and m>=k-1 required");ll s=(k-2)/4,x=(n+3)/2;for(int v:c.c)g.L[2].push_back(4LL*n*s+v);for(int j=0;j<s;++j){g.L[3].push_back(4*n+x-3+4LL*n*j);g.L[3].push_back(4*n+x-1+4LL*n*j);}for(int j=0;j<=s;++j){g.L[3].push_back(4LL*n*s+x+4*n-2+4LL*n*j);g.L[3].push_back(4LL*n*s+x+4*n+4LL*n*j);}}
 else{need(k>=4&&k%4==0&&m>=k-1,"k=4s>=4 and m>=k-1 required");ll s=k/4,x=(n+1)/2;for(int v:c.c)g.L[2].push_back(4LL*n*s+v);for(int j=0;j<=2*s-2;++j){g.L[3].push_back(4*n+x-1+2LL*n*j);g.L[3].push_back(4LL*n*s+x+2*n+2LL*n*j);}g.L[3].push_back(8LL*n*s+x-1);g.L[3].push_back(8LL*n*s+x+1);}
 for(int j=0;j<m;++j)g.L[0].push_back(ll(n)*(ll(k)+3+j));return g;
}
Graph prior_small(int m,int k,const vector<int>&p){
 int n=accumulate(p.begin(),p.end(),0);Graph g{m,k,n,-1,-1,p,{}};
 if(p==vector<int>{3}){
  g.L[1]={0,2,4};int a=(m-1)/2;ll q0=3LL*k+(m%2?9:12);g.L[0].push_back(q0);if(m%2==0)g.L[0].push_back(q0-1);for(int v=1;v<=a;++v)for(int e=0;e<2;++e)g.L[0].push_back(q0+6LL*v-e);
  if(m%2){g.L[2]={1,3LL*k+8,3LL*k+6};for(int l=0;l<k;++l)g.L[3].push_back(7+3LL*l);}else{g.L[2]={3LL*k+5,3LL*k+6,1};g.L[3].push_back(3);for(int l=0;l<k-1;++l)g.L[3].push_back(7+3LL*l);}
 }else if(p==vector<int>{3,3}){g.L[1]={0,2,4,1,3,5};g.L[2]={3LL*k+7,6LL*k+12,6LL*k+10,3LL*k+6,3LL*k+5,6LL*k+14};for(int j=0;j<m;++j)g.L[0].push_back(6LL*(k+3+j));for(int l=0;l<k;++l)g.L[3].push_back(7+3LL*l);}
 else throw Unsupported("no prior small-core formula");return g;
}
int lookup(const vector<int>&p,int mode){for(int i=0;i<int(CATALOG.size());++i)if(CATALOG[i].mode==mode&&CATALOG[i].parts==p)return i;return -1;}
Graph construct(int m,int k,const vector<int>&p){
 need(m>=1&&k>=1,"positive outer orders required");int n=accumulate(p.begin(),p.end(),0);
 if(p==vector<int>{3}||p==vector<int>{3,3})return prior_small(m,k,p);
 if(n%2==0){int id=lookup(p,2);if(id<0)throw Unsupported("core absent from the even-core certificate catalog");if(k%2==0)return direct(CATALOG[id],id,m,k);if(m%2==0)return reverse_layers(direct(CATALOG[id],id,k,m));throw Unsupported("this family requires an even outer order");}
 for(bool rev:{false,true}){int first=rev?k:m,last=rev?m:k;if(last<4||last%2||first<last-1)continue;int mode=last%4==2?0:1;int id=lookup(p,mode);if(id>=0){Graph g=direct(CATALOG[id],id,first,last);return rev?reverse_layers(move(g)):g;}}
 throw Unsupported("no certificate/domain combination for this input; no nongracefulness conclusion");
}
Graph mix(int m,int k,const vector<vector<int>>&groups){
 need(!groups.empty(),"nonempty equal-order base groups required");int s=groups.size(),r=accumulate(groups[0].begin(),groups[0].end(),0),n=s*r;
 bool rev=k%2!=0;if(rev&&m%2!=0)throw Unsupported("mixed family requires an even outer order");int M=rev?k:m,K=rev?m:k;
 Graph g{M,K,n,3,-1,{}, {}};ll X=ll(K)*n+n/2+1;vector<tuple<int,vector<ll>,vector<ll>>>components;
 for(int a=0;a<s;++a){need(accumulate(groups[a].begin(),groups[a].end(),0)==r,"all base groups must have the same order per side");int id=lookup(groups[a],2);if(id<0)throw Unsupported("base group lacks a verified even-core pair");const auto&c=CATALOG[id];need(valid_certificate(c),"invalid mixed base");int off=0;for(int len:c.parts){vector<ll>b,cc;for(int j=0;j<len;++j){int idx=off+j;int gamma=(c.c[idx]-(r/2+1))/2;b.push_back(ll(s)*c.b[idx]+a);cc.push_back(X+2*(ll(s)*gamma+a));}components.emplace_back(len,b,cc);off+=len;}}
 sort(components.begin(),components.end());for(auto&[len,b,c]:components){g.parts.push_back(len);g.L[1].insert(g.L[1].end(),b.begin(),b.end());g.L[2].insert(g.L[2].end(),c.begin(),c.end());}
 for(int j=0;j<M;++j)g.L[0].push_back(ll(n)*(ll(K)+3+j));for(int j=0;j<K/2;++j)for(int e=0;e<2;++e)g.L[3].push_back(X-1-e-2LL*n*j);
 return rev?reverse_layers(move(g)):g;
}
void output(const Graph&g){
 bool ok=verify(g);need(ok,"constructed graph failed independent edge verification");cout<<"{\"status\":\"VERIFIED\",\"m\":"<<g.m<<",\"k\":"<<g.k<<",\"n\":"<<g.n<<",\"t\":2,\"q\":"<<ll(g.n)*(ll(g.m)+g.k+2)<<",\"mode\":"<<g.mode<<",\"certificate\":"<<g.certificate<<",\"parts\":[";
 for(size_t i=0;i<g.parts.size();++i)cout<<(i?",":"")<<g.parts[i];cout<<"],\"layers\":[";for(int j=0;j<4;++j){cout<<(j?",":"")<<'[';for(size_t i=0;i<g.L[j].size();++i)cout<<(i?",":"")<<g.L[j][i];cout<<']';}cout<<"]}\n";
}
void tests(){
 long long checks=0,negative=0,mixed=0;for(int id=0;id<int(CATALOG.size());++id){const auto&c=CATALOG[id];need(valid_certificate(c),"certificate rejected");Certificate bad=c;++bad.c[0];need(!valid_certificate(bad),"corrupt certificate accepted");++negative;
  vector<int>evens=c.mode==2?vector<int>{2,4,6,10,50,1000}:c.mode==0?vector<int>{6,10,14,22,102,1002}:vector<int>{4,8,12,20,100,1000};
  for(int e:evens){vector<int>others=c.mode==2?vector<int>{1,2,3,7,51}:vector<int>{e-1,e,e+1,2*e,e+101};for(int o:others){Graph g=direct(c,id,o,e);need(verify(g),"full graph check failed");need(verify(reverse_layers(g)),"reversed graph failed");checks+=2;}}
 }
 for(int m=1;m<=30;++m)for(int k=1;k<=30;++k)for(auto p:{vector<int>{3},vector<int>{3,3}}){need(verify(prior_small(m,k,p)),"prior formula failed");++checks;}
 for(int n=2;n<=18;n+=2){vector<vector<int>>bases;for(auto&c:CATALOG)if(c.mode==2&&c.n==n)bases.push_back(c.parts);if(bases.empty())continue;for(int s:{1,2,3,7,20,101}){vector<vector<int>>groups;for(int a=0;a<s;++a)groups.push_back(bases[a%bases.size()]);for(auto orders:{pair<int,int>{1,2},{3,4},{8,5},{21,10}}){Graph g=mix(orders.first,orders.second,groups);need(verify(g),"mixed construction failed");++mixed;}}}
 Graph g=construct(4,5,{2,2,3});g.L[0][0]=g.L[1][0];need(!verify(g),"colliding vertices accepted");++negative;
 try{construct(3,3,{2,2});throw runtime_error("unsupported family silently accepted");}catch(const Unsupported&){++negative;}
 cout<<"{\"certificates\":"<<CATALOG.size()<<",\"graph_checks\":"<<checks<<",\"mixed_graph_checks\":"<<mixed<<",\"negative_tests_rejected\":"<<negative<<",\"failures\":0}\n";
}
#ifndef GRACEFUL_CATALOG_LIBRARY
int main(int argc,char**argv){try{
 if(argc==1||string(argv[1])=="--test"){tests();return 0;}
 if(string(argv[1])=="--batch"){string line;while(getline(cin,line)){try{istringstream ss(line);int m,k;string p;ss>>m>>k>>p;output(construct(m,k,parse(p)));}catch(const Unsupported&e){cout<<"{\"status\":\"UNSUPPORTED\"}\n";}}return 0;}
 if(string(argv[1])=="--construct"&&argc==5){output(construct(stoi(argv[2]),stoi(argv[3]),parse(argv[4])));return 0;}
 if(string(argv[1])=="--mix"&&argc==5){vector<vector<int>>groups;string x;istringstream ss(argv[4]);while(getline(ss,x,';'))groups.push_back(parse(x));output(mix(stoi(argv[2]),stoi(argv[3]),groups));return 0;}
 throw runtime_error("usage: --test | --construct m k sorted_half_lengths_csv | --mix m k 'base1;base2;...' | --batch");
 }catch(const Unsupported&e){cout<<"{\"status\":\"UNSUPPORTED\",\"reason\":\""<<e.what()<<"\"}\n";return 0;}catch(const exception&e){cerr<<e.what()<<'\n';return 1;}}
#endif
