#pragma once
#include <array>
#include <algorithm>
#include <cstdlib>
namespace universal {
using V=std::array<long long,3>;
struct Certificate {long long m,n,k,t;V x,w;};
// Sufficient family only: false is NOT a proof of nonexistence.
inline bool make(long long m,long long n,long long k,long long t,Certificate&a){
 if(m<1||n<1||k<1||t<1||t>n||m>1000000||n>1000000||k>1000000)return false;
 std::array<long long,6>nums={2*(2*n-t),3*m+2*t-n,3*(m-n),2*(m+k+t),-m+2*k-n-2*t,-m+2*k+n};
 for(auto v:nums)if(v<0||v%6)return false;
 a={m,n,k,t,{nums[0]/6,nums[1]/6,nums[2]/6},{nums[3]/6,nums[4]/6,nums[5]/6}};return true;
}
inline std::pair<V,V> counts(const Certificate&a){
 V v=a.x;for(int i=0;i<3;i++)v[i]+=a.w[i];v[1]+=a.n;v[2]+=a.n;
 V e={a.n*(a.x[1]+a.w[2]),a.n*(a.x[0]+a.x[2]+a.w[1]+a.t),a.n*a.w[0]};return {v,e};
}
}
