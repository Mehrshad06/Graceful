#pragma once
#include "diagonal.hpp"
namespace image_lift {
struct Certificate {long long n,m,k;std::array<diagonal::V,4>L;diagonal::P p;};
inline Certificate make(long long n,long long a,long long b){
 if(n<1||n%3==2||a<0||b<0||n>1000000||a>1000||b>1000)throw std::runtime_error("requires n%3=0 or 1, 1<=n<=1000000, 0<=a,b<=1000");
 if(n%3==1 && a!=0)throw std::runtime_error("for n%3=1 this lift requires a=0; use b to vary m");
 auto d=diagonal::make(n);Certificate z{n,n,n,{d.x,d.y,d.z,d.w},d.p};
 if(n%3==0){z.L[0]={a+b,b,n+b};z.L[3]={0,n+a,a};z.m=n+a+3*b;z.k=n+2*a;}
 else {z.L[0]={b,b,n+b};z.m=n+3*b;}
 return z;
}
inline std::pair<diagonal::V,diagonal::V> counts(const Certificate&z){
 diagonal::V v{},e{};for(auto s:z.L)for(int i=0;i<3;i++)v[i]+=s[i];
 for(int i=0;i<3;i++)for(int j=0;j<3;j++)e[std::abs(i-j)]+=z.L[0][i]*z.L[1][j]+z.L[2][i]*z.L[3][j]+z.p[3*i+j];return {v,e};
}
inline std::array<std::vector<int>,4> expand(const Certificate&z){
 if(z.m>10000||z.k>10000||z.n>10000)throw std::runtime_error("explicit test size limit");std::array<std::vector<int>,4>L;
 for(int i=0;i<3;i++){L[0].insert(L[0].end(),z.L[0][i],i);L[3].insert(L[3].end(),z.L[3][i],i);}
 for(int i=0;i<3;i++)for(int j=0;j<3;j++){L[1].insert(L[1].end(),z.p[3*i+j],i);L[2].insert(L[2].end(),z.p[3*i+j],j);}return L;
}
}


