#pragma once
#include "../matching_reference.hpp"
namespace modt1 {
using ll=long long;using V=array<ll,3>;
struct Answer {bool yes=false;ll m,n,k,p,s,a,d;int coreIndex=-1;int X=0;};
inline vector<pair<ll,int>> targets(ll total){vector<pair<ll,int>>out;ll r=total/3;for(int i=0;i<2;i++)for(int j=0;j<2;j++)for(int z=0;z<2;z++)if(3*r+i+j+z==total)out.push_back({r+j,i-z});return out;}
inline bool par(ll x,ll size){return size>=0&&llabs(x)<=size&&(x-size)%2==0;}
inline Answer solve(ll m,int n,ll k,const vector<CoreEntry>&core){
 ll N=m+2LL*n+k,E=ll(n)*(m+k+1);auto vt=targets(N),et=targets(E);
 for(int idx=0;idx<int(core.size());idx++){auto&ce=core[idx];ll q=ce.q,r=ce.r,b=ce.b,c=ce.c,mu=ce.mu;
 for(auto[v1,dl]:vt){ll W=v1-q-r;if(W<0||W>m+k)continue;ll sg=dl-b-c;
 for(auto[e1,De]:et){ll num=n*W+(m+1)*q+(k+1)*r-2*mu-e1;if(num<0||num%2)continue;ll H=num/2;
 if(q==r&&H!=r*W)continue;
 for(int X:ce.Xs){ll p,s,a,d;
 if(q!=r){ll pn=H-r*W;if(pn%(q-r))continue;p=pn/(q-r);s=W-p;if(p<0||p>m||s<0||s>k)continue;ll rhs=De-p*q-r*s-mu-X-c*sg;
  if(b!=c){if(rhs%(b-c))continue;a=rhs/(b-c);d=sg-a;if(!par(a,m-p)||!par(d,k-s))continue;}
  else {if(rhs)continue;ll M=m-p,K=k-s;if(llabs(sg)>M+K||(sg-M-K)%2)continue;a=max(-M,sg-K);if((a-M)%2)a++;d=sg-a;if(!par(a,M)||!par(d,K))throw runtime_error("interval error");}
 }else {ll rhs=De-H-mu-X-c*sg;
  if(b!=c){if(rhs%(b-c))continue;a=rhs/(b-c);d=sg-a;ll hi=min(W,m-llabs(a)),lo=max(0LL,W-k+llabs(d));if(lo>hi||(W-m-k+sg)%2)continue;p=lo;if((p-m+a)%2)p++;if(p>hi)continue;s=W-p;if(!par(a,m-p)||!par(d,k-s))throw runtime_error("free p error");}
  else {if(rhs||llabs(sg)>m+k-W||(sg-m-k+W)%2)continue;
   ll zeros=(m+k-W+sg)/2,ones=W;ll az=min(m,zeros),ap=min(m-az,ones),at=m-az-ap;p=ap;s=W-p;a=2*az+p-m;d=sg-a;
   (void)at;if(!par(a,m-p)||!par(d,k-s))throw runtime_error("free p,a error");}
 }
 return {true,m,n,k,p,s,a,d,idx,X};
 }}}}return {};
}
struct Counts {V A,B,C,D,Vcount,Ecount;array<ll,9>P;};
inline Counts certificate(const Answer&w,const vector<CoreEntry>&core){
 if(!w.yes)throw runtime_error("no witness");auto&ce=core.at(w.coreIndex);int Xchosen=w.X;int be,ga;if(!coreBG(w.n,ce.q,ce.r,ce.mu,ce.b,ce.c,Xchosen,be,ga))throw runtime_error("coreBG");
 ll L=w.n-ce.q-ce.r+ce.mu,rho=ce.r-ce.mu,kap=ce.q-ce.mu,i=(ce.b+rho-be)/2,j=(ce.c+kap-ga)/2,be0=(L+be)/2,ga0=(L+ga)/2,th=(Xchosen+L+be+ga)/4;
 auto layer=[](ll n,ll p,ll a)->V{return {(n-p+a)/2,p,(n-p-a)/2};};
 Counts z{};z.A=layer(w.m,w.p,w.a);z.D=layer(w.k,w.s,w.d);z.P={th,i,be0-th,j,ce.mu,kap-j,ga0-th,rho-i,L-be0-ga0+th};
 for(int u=0;u<3;u++)for(int v=0;v<3;v++){if(z.P[3*u+v]<0)throw runtime_error("negative P");z.B[u]+=z.P[3*u+v];z.C[v]+=z.P[3*u+v];}
 for(int u=0;u<3;u++){z.Vcount[u]=z.A[u]+z.B[u]+z.C[u]+z.D[u];for(int v=0;v<3;v++)z.Ecount[abs(u-v)]+=z.A[u]*z.B[v]+z.C[u]*z.D[v]+z.P[3*u+v];}
 for(auto v:{z.Vcount,z.Ecount})if(*max_element(v.begin(),v.end())-*min_element(v.begin(),v.end())>1)throw runtime_error("certificate balance");return z;
}
inline ll rowThreshold(ll m,int n){return 6*m*n+2*m+6LL*n*n+10*n+6;}
}

