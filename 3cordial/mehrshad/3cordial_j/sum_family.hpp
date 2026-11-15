#pragma once
#include <algorithm>
#include <array>
#include <fstream>
#include <iostream>
#include <numeric>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>
namespace sf {
using I=long long;using V=std::array<I,3>;using P=std::array<int,9>;using std::vector;using std::string;
inline V add(V a,V b){for(int i=0;i<3;i++)a[i]+=b[i];return a;}
inline V neg(V a){for(auto&x:a)x=-x;return a;}
inline V conv(V a,V b){V c{};for(int i=0;i<3;i++)for(int j=0;j<3;j++)c[(i+j)%3]+=a[i]*b[j];return c;}
inline bool bal(V a){return *std::max_element(a.begin(),a.end())-*std::min_element(a.begin(),a.end())<=1;}
inline vector<V> small(int r){vector<V>v;for(int i=0;i<8;i++){V a{(i&1)!=0,(i&2)!=0,(i&4)!=0};if(a[0]+a[1]+a[2]==r)v.push_back(a);}return v;}
inline vector<V> comps(int n){vector<V>v;for(int a=0;a<=n;a++)for(int b=0;b<=n-a;b++)v.push_back({a,b,n-a-b});return v;}
struct Patch{V a{},d{},b{},c{},h{},v{},e{};P Q{};int bi=0,ci=0,alt=0;};
// kind: 0 full, 1 complement of matching, 2 degree two, 3 complement of degree two.
inline std::array<Patch,27> table(int kind){std::array<Patch,27> out{};for(int r=0;r<3;r++)for(int s=0;s<3;s++)for(int l=0;l<3;l++){bool found=false;auto aa=kind>=2?comps(r?r:3):small(r),dd=kind>=2?comps(l?l:3):small(l);for(auto a:aa){for(auto d:dd){for(int z=0;z<(kind>=2?18:81);z++){Patch p;p.a=a;p.d=d;p.bi=(z%9)/3;p.ci=z%3;p.alt=s==1&&z>=9;if(kind>=2){if(s){int eps=s==1?1:-1;p.b[p.bi]=eps;p.c[p.ci]=eps;p.h[(p.bi+p.ci)%3]=kind==2?(p.alt?2:-eps):(s==1?(p.alt?-1:2):0);}}else{if(s>0)p.Q[z/9]++;if(s>1)p.Q[z%9]++;for(int i=0;i<3;i++)for(int j=0;j<3;j++){p.b[i]+=p.Q[3*i+j];p.c[j]+=p.Q[3*i+j];p.h[(i+j)%3]+=p.Q[3*i+j];}p.h=kind==0?conv(p.b,p.c):add(conv(p.b,p.c),neg(p.h));}p.v=add(add(a,p.b),add(p.c,d));p.e=add(add(conv(a,p.b),p.h),conv(p.c,d));if(!bal(p.v)||!bal(p.e))continue;out[9*r+3*s+l]=p;found=true;break;}if(found)break;}if(found)break;}if(!found)throw std::runtime_error("missing finite certificate");}return out;}
inline const Patch& patch(int kind,int m,int n,int k){static const std::array<std::array<Patch,27>,4> ts={table(0),table(1),table(2),table(3)};return ts.at(kind).at(9*(m%3)+3*(n%3)+k%3);}
struct Graph{int n=0,t=0;vector<string> rows;};
struct Labels{vector<int>A,B,C,D;V v{},e{};};
inline vector<int> layer(V a){vector<int>v;for(int i=0;i<3;i++){if(a[i]<0)throw std::runtime_error("negative count");v.insert(v.end(),a[i],i);}return v;}
inline Graph parse(string line){std::istringstream in(line);Graph g;string s;while(in>>s)g.rows.push_back(s);g.n=g.rows.size();if(!g.n)throw std::runtime_error("empty matrix");g.t=std::count(g.rows[0].begin(),g.rows[0].end(),'1');vector<int>cols(g.n);for(auto row:g.rows){if((int)row.size()!=g.n)throw std::runtime_error("not square");int d=0;for(int j=0;j<g.n;j++){if(row[j]!='0'&&row[j]!='1')throw std::runtime_error("not binary");if(row[j]=='1'){d++;cols[j]++;}}if(d!=g.t)throw std::runtime_error("row not regular");}for(int x:cols)if(x!=g.t)throw std::runtime_error("column not regular");return g;}
inline Graph complete(int n,bool minusMatching){Graph g{n,n-(int)minusMatching,vector<string>(n,string(n,'1'))};if(minusMatching)for(int i=0;i<n;i++)g.rows[i][i]='0';return g;}
inline bool verify(const Graph&g,int m,int k,Labels&L){if((int)L.A.size()!=m||(int)L.B.size()!=g.n||(int)L.C.size()!=g.n||(int)L.D.size()!=k)return false;L.v={};L.e={};for(auto*p:{&L.A,&L.B,&L.C,&L.D})for(int x:*p){if(x<0||x>2)return false;L.v[x]++;}for(int a:L.A)for(int b:L.B)L.e[(a+b)%3]++;for(int i=0;i<g.n;i++)for(int j=0;j<g.n;j++)if(g.rows[i][j]=='1')L.e[(L.B[i]+L.C[j])%3]++;for(int c:L.C)for(int d:L.D)L.e[(c+d)%3]++;return bal(L.v)&&bal(L.e);}
inline Labels dense(const Graph&g,int m,int k){int kind=g.t==g.n?0:1;if(g.t!=g.n&&g.t!=g.n-1)throw std::runtime_error("wrong dense degree");auto p=patch(kind,m,g.n,k);V a=p.a,d=p.d;for(int i=0;i<3;i++){a[i]+=m/3;d[i]+=k/3;}Labels L;L.A=layer(a);L.D=layer(d);vector<int>bb,cc;P Q=p.Q;for(int i=0;i<3;i++)Q[3*i+i]+=g.n/3;for(int i=0;i<3;i++)for(int j=0;j<3;j++)for(int h=0;h<Q[3*i+j];h++){bb.push_back(i);cc.push_back(j);}L.B=bb;L.C.resize(g.n);if(kind==0)L.C=cc;else{vector<int>used(g.n);for(int i=0;i<g.n;i++){int miss=-1;for(int j=0;j<g.n;j++)if(g.rows[i][j]=='0'){if(miss!=-1)throw std::runtime_error("missing matching");miss=j;}if(miss<0||used[miss]++)throw std::runtime_error("missing matching not bijective");L.C[miss]=cc[i];}}return L;}
struct Block{vector<int>B,C;int eps=0;};
inline void shift(Block&x,int b,int c){b=(b%3+3)%3;c=(c%3+3)%3;for(auto&v:x.B)v=(v+b)%3;for(auto&v:x.C)v=(v+c)%3;}
inline Block block(int len,bool alternative=false){if(len<2)throw std::runtime_error("cycle half-length below two");int s=len%3;Block x;if(s==0){x.B={0,1,2};x.C=x.B;}if(s==1){x.eps=1;if(alternative){x.B={2,1,0,0};x.C=x.B;}else{x.B={0,1,2,0};x.C={1,2,0,0};}}if(s==2){x.eps=-1;x.B={1,2};x.C=x.B;}while((int)x.B.size()<len){int a=x.B[0],d=x.C[0];x.B.insert(x.B.end(),{(a+2)%3,(a+1)%3,a});x.C.insert(x.C.end(),{d,(d+2)%3,(d+1)%3});}return x;}
// Each ordered component is indexed so its edges are B_i C_i and B_i C_(i+1).
inline vector<Block> core2(const vector<int>&lengths,int bi,int ci,bool alternative){vector<Block>blocks;vector<int>pos,neg;for(int l:lengths){int id=blocks.size();blocks.push_back(block(l));if(l%3==1)pos.push_back(id);if(l%3==2)neg.push_back(id);}int cancel=std::min(pos.size(),neg.size());pos.erase(pos.begin(),pos.begin()+cancel);neg.erase(neg.begin(),neg.begin()+cancel);auto triples=[&](vector<int>&v){while(v.size()>=3){for(int i=0;i<3;i++){shift(blocks[v.back()],i,i);v.pop_back();}}};triples(pos);triples(neg);int effective=0;if(pos.size()==1){if(alternative){int i=pos[0];blocks[i]=block(lengths[i],true);}}else if(pos.size()==2){shift(blocks[pos[1]],1,1);effective=2;}else if(neg.size()==2){shift(blocks[neg[1]],1,alternative?0:1);if(alternative)shift(blocks[neg[0]],0,1);effective=2;}for(auto&b:blocks)shift(b,bi-effective,ci-effective);return blocks;}
struct Component{vector<int>b,c;};
inline vector<Component> components2(const Graph&g,bool complement){int n=g.n;vector<vector<int>>bn(n),cn(n);for(int i=0;i<n;i++)for(int j=0;j<n;j++)if((g.rows[i][j]=='1')!=complement){bn[i].push_back(j);cn[j].push_back(i);}for(int i=0;i<n;i++)if(bn[i].size()!=2||cn[i].size()!=2)throw std::runtime_error("not a two-regular graph");vector<bool>seen(n);vector<Component>out;for(int st=0;st<n;st++)if(!seen[st]){vector<int>bs,cs;int cur=st,prev=-1;do{if(seen[cur])throw std::runtime_error("cycle traversal collision");seen[cur]=true;int c=bn[cur][0]==prev?bn[cur][1]:bn[cur][0];bs.push_back(cur);cs.push_back(c);int next=cn[c][0]==cur?cn[c][1]:cn[c][0];prev=c;cur=next;}while(cur!=st);int l=bs.size();Component cp;for(int i=0;i<l;i++){cp.b.push_back(bs[(l-i)%l]);cp.c.push_back(cs[(l-i)%l]);}out.push_back(cp);}return out;}
inline Labels two(const Graph&g,int m,int k,bool complement){if(complement?g.t!=g.n-2:g.t!=2)throw std::runtime_error("wrong cycle degree");int kind=complement?3:2;auto p=patch(kind,m,g.n,k);auto cp=components2(g,complement);vector<int>lengths;for(auto&c:cp)lengths.push_back(c.b.size());auto blocks=core2(lengths,p.bi,p.ci,p.alt);Labels L;L.B.resize(g.n);L.C.resize(g.n);for(size_t h=0;h<cp.size();h++)for(size_t i=0;i<cp[h].b.size();i++){L.B[cp[h].b[i]]=blocks[h].B[i];L.C[cp[h].c[i]]=blocks[h].C[i];}V a=p.a,d=p.d;int mb=(m-1)%3+1,kb=(k-1)%3+1;for(int i=0;i<3;i++){a[i]+=(m-mb)/3;d[i]+=(k-kb)/3;}L.A=layer(a);L.D=layer(d);return L;}
inline Labels construct(const Graph&g,int m,int k){if(m<1||k<1)throw std::runtime_error("positive outer sizes required");if(g.t==g.n||g.t==g.n-1)return dense(g,m,k);if(g.t==2)return two(g,m,k,false);if(g.t==g.n-2&&g.t>=1)return two(g,m,k,true);throw std::runtime_error("not implemented by this constructor; use sum_t1 for degree one");}
inline Graph cycleGraph(const vector<int>&ls,bool complement){int n=std::accumulate(ls.begin(),ls.end(),0);Graph g{n,complement?n-2:2,vector<string>(n,string(n,complement?'1':'0'))};int off=0;for(int l:ls){if(l<2)throw std::runtime_error("cycle half-length below two");for(int i=0;i<l;i++)for(int j:{i,(i+1)%l})g.rows[off+i][off+j]=complement?'0':'1';off+=l;}return g;}
inline void printV(std::ostream&o,V a){o<<a[0]<<','<<a[1]<<','<<a[2];}
inline string labelString(const vector<int>&a){string s;for(int i:a)s+=char('0'+i);return s;}
inline void record(std::ostream&o,const Graph&g,int id,int m,int k,Labels L){if(!verify(g,m,k,L))throw std::runtime_error("independent edge walk failed");o<<g.n<<'\t'<<g.t<<'\t'<<id<<'\t'<<m<<'\t'<<k<<'\t';for(int i=0;i<g.n;i++)o<<g.rows[i]<<(i+1==g.n?'\t':'/');o<<labelString(L.A)<<'\t'<<labelString(L.B)<<'\t'<<labelString(L.C)<<'\t'<<labelString(L.D)<<'\t';printV(o,L.v);o<<'\t';printV(o,L.e);o<<'\n';}
} // namespace sf

