#pragma once
#include "sum_balanced_core.hpp"
namespace pk {
using namespace sf;
// Sufficient remainder criterion: balanced B and C and core counts
// (K+r,K,K), up to a common rotation, where nt=3K+r. For r=2
// the core itself need not be cordial; its two extra edges are compensated outside.
struct Witness{std::vector<int>B,C;bool ok=false;};
using Package=Witness;
inline V edgeTarget(const Graph&g){I K=1LL*g.n*g.t/3;return {K+g.n*g.t%3,K,K};}
inline Package find(const Graph&g){if(g.n>10)throw std::runtime_error("remainder-criterion search n<=10");auto target=edgeTarget(g),canon=sb::canonical(g.n);auto B=layer(canon),C=B;std::vector<std::vector<int>>Cs;do{Cs.push_back(C);}while(std::next_permutation(C.begin(),C.end()));do{std::vector<std::array<int,3>>nb(g.n);for(int i=0;i<g.n;i++)for(int j=0;j<g.n;j++)if(g.rows[i][j]=='1')nb[j][B[i]]++;for(auto&cc:Cs){V e{};bool good=true;for(int j=0;j<g.n;j++){for(int i=0;i<3;i++)e[(i+cc[j])%3]+=nb[j][i];for(int i=0;i<3;i++)if(e[i]>target[i])good=false;if(!good)break;}if(good&&e==target)return {B,cc,true};}}while(std::next_permutation(B.begin(),B.end()));return {};}
inline bool check(const Graph&g,const Witness&w){if(!w.ok||(int)w.B.size()!=g.n||(int)w.C.size()!=g.n)return false;V B{},C{},e{};for(int x:w.B){if(x<0||x>2)return false;B[x]++;}for(int x:w.C){if(x<0||x>2)return false;C[x]++;}for(int i=0;i<g.n;i++)for(int j=0;j<g.n;j++)if(g.rows[i][j]=='1')e[(w.B[i]+w.C[j])%3]++;return B==sb::canonical(g.n)&&C==B&&e==edgeTarget(g);}
struct Patch{V a{},d{},v{},e{};int b=0,c=0,remainder=0;};
inline std::array<Patch,27> table(int tm){std::array<Patch,27>ts{};for(int r=0;r<3;r++)for(int s=0;s<3;s++)for(int l=0;l<3;l++){int eps=s==0?0:(s==1?1:-1),er=s*tm%3,mb=r?r:3,kb=l?l:3;bool found=false;for(auto a:comps(mb)){for(auto d:comps(kb)){for(int b=0;b<3;b++){for(int c=0;c<3;c++){V B{},C{},h{};B[b]=eps;C[c]=eps;h[(b+c)%3]=er;auto v=add(add(a,B),add(C,d)),e=add(add(conv(a,B),h),conv(C,d));if(bal(v)&&bal(e)){ts[9*r+3*s+l]={a,d,v,e,b,c,er};found=true;break;}}if(found)break;}if(found)break;}if(found)break;}if(!found)throw std::runtime_error("remainder completion missing");}return ts;}
inline Labels complete(const Graph&g,const Package&w,int m,int k){if(!check(g,w))throw std::runtime_error("invalid remainder witness");static const std::array<std::array<Patch,27>,3>ts={table(0),table(1),table(2)};auto p=ts[g.t%3][9*(m%3)+3*(g.n%3)+k%3];Labels L;L.B=w.B;L.C=w.C;for(auto&x:L.B)x=(x+p.b)%3;for(auto&x:L.C)x=(x+p.c)%3;int mb=(m-1)%3+1,kb=(k-1)%3+1;for(int i=0;i<3;i++){p.a[i]+=(m-mb)/3;p.d[i]+=(k-kb)/3;}L.A=layer(p.a);L.D=layer(p.d);return L;}
} // namespace pk
