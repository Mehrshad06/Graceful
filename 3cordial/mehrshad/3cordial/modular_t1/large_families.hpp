#pragma once
#include "arithmetic.hpp"
namespace largefamily {
using modt1::ll;using modt1::V;
struct Certificate {bool yes=false,mirrored=false;ll m=0,n=0,k=0,q=0;array<V,4>L;V vc{},ec{};};
inline vector<V> targets(ll total){vector<V>v;ll R=total/3;for(int i=0;i<2;i++)for(int j=0;j<2;j++)for(int l=0;l<2;l++)if(3*R+i+j+l==total)v.push_back({R+i,R+j,R+l});return v;}
inline ll bound(ll n){return 4*n*n+12*n+12;}
inline Certificate make(ll m,ll n,ll k){
 ll originalM=m,originalK=k,pow2=n&-n;
 for(int flip=0;flip<2;flip++){if(flip)swap(m,k);ll N=m+2*n+k,E=n*(m+k+1);
 for(auto v:targets(N))for(auto e:targets(E))for(ll q:{1LL,pow2}){
  ll Z=n*v[0]-e[2],K=n*v[1]-e[1],num=K+q*(m+1-n);if(Z%q||num%(2*q))continue;
  ll x0=Z/q,p=num/(2*q),x2=m-x0-p,s=v[1]-q-p,w0=v[0]-x0,w2=k-s-w0;
  if(min({x0,p,x2,s,w0,w2})<0)continue;
  Certificate a;a.yes=true;a.mirrored=flip;a.m=originalM;a.n=n;a.k=originalK;a.q=q;a.L={V{x0,p,x2},V{0,q,n-q},V{0,0,n},V{w0,s,w2}};
  V actualV{},actualE{};for(auto l:a.L)for(int i=0;i<3;i++)actualV[i]+=l[i];for(int i=0;i<3;i++)for(int j=0;j<3;j++)actualE[abs(i-j)]+=a.L[0][i]*a.L[1][j]+a.L[2][i]*a.L[3][j];actualE[1]+=q;actualE[0]+=n-q;
  if(actualV!=v||actualE!=e)throw runtime_error("Fq certificate failed");a.vc=v;a.ec=e;if(flip)reverse(a.L.begin(),a.L.end());return a;
 }}return {};
}
}
