#pragma once
#include <array>
#include <vector>
#include <stdexcept>
#include <cstdlib>
#include <algorithm>
namespace diagonal {
using V=std::array<long long,3>; using P=std::array<long long,9>;
struct Certificate {long long n; V x,y,z,w; P p;};
inline Certificate make(long long n){
 if(n<1 || n>100000000)throw std::runtime_error("n must be in 1..100000000 (64-bit arithmetic bound)");
 long long q=n/3; Certificate a{};a.n=n;
 if(n%3==0){a.x={0,0,n};a.y={2*q,0,q};a.z={2*q,q,0};a.w={0,n,0};a.p={q,q,0,0,0,0,q,0,0};}
 if(n%3==1){a.x={0,0,n};a.y={2*q+1,0,q};a.z={0,n,0};a.w={2*q,q+1,0};a.p={0,2*q+1,0,0,0,0,0,q,0};}
 if(n%3==2){a.x={1,3*q,1};a.y={0,q+1,2*q+1};a.z={q,1,2*q+1};a.w={n,0,0};a.p={0,0,0,q,1,0,0,0,2*q+1};}
 return a;
}
inline std::pair<V,V> counts(const Certificate&a){
 V v{},e{},rows{},cols{};
 for(auto z:{a.x,a.y,a.z,a.w}){long long sum=0;for(int i=0;i<3;i++){if(z[i]<0)throw std::runtime_error("negative count");sum+=z[i];v[i]+=z[i];}if(sum!=a.n)throw std::runtime_error("layer size");}
 for(int i=0;i<3;i++)for(int j=0;j<3;j++){auto p=a.p[3*i+j];if(p<0)throw std::runtime_error("negative P");rows[i]+=p;cols[j]+=p;e[std::abs(i-j)]+=a.x[i]*a.y[j]+a.z[i]*a.w[j]+p;}
 if(rows!=a.y||cols!=a.z)throw std::runtime_error("margins");
 for(auto z:{v,e})if(*std::max_element(z.begin(),z.end())-*std::min_element(z.begin(),z.end())>1)throw std::runtime_error("balance");
 return {v,e};
}
inline std::array<std::vector<int>,4> expand(const Certificate&a){
 if(a.n>10000)throw std::runtime_error("explicit labels limited to n<=10000; counts remain available");
 std::array<std::vector<int>,4>L;
 for(int i=0;i<3;i++){L[0].insert(L[0].end(),a.x[i],i);L[3].insert(L[3].end(),a.w[i],i);}
 for(int i=0;i<3;i++)for(int j=0;j<3;j++){L[1].insert(L[1].end(),a.p[3*i+j],i);L[2].insert(L[2].end(),a.p[3*i+j],j);}
 return L;
}
// Independent graph traversal: no use of the compressed edge-count formula.
inline std::pair<V,V> direct(const std::array<std::vector<int>,4>&L){
 V v{},e{};for(auto&z:L)for(int c:z){if(c<0||c>2)throw std::runtime_error("label");v[c]++;}
 for(int x:L[0])for(int y:L[1])e[std::abs(x-y)]++;
 for(size_t i=0;i<L[1].size();i++)e[std::abs(L[1][i]-L[2].at(i))]++;
 for(int x:L[2])for(int y:L[3])e[std::abs(x-y)]++;
 return {v,e};
}
}
