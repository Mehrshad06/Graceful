#include "universal.hpp"
#include <iostream>
#include <string>
#include <stdexcept>
int main(int argc,char**argv){try{
 if(argc!=5)throw std::runtime_error("Usage: universal.exe m n k t (counts, every t-regular core)");
 long long m=std::stoll(argv[1]),n=std::stoll(argv[2]),k=std::stoll(argv[3]),t=std::stoll(argv[4]);
 if(m<1||n<1||k<1||t<1||t>n||m>1000000||n>1000000||k>1000000)throw std::runtime_error("positive m,n,k<=1000000 and 1<=t<=n required");
 universal::Certificate a;bool mirror=false;if(!universal::make(m,n,k,t,a)){mirror=true;if(!universal::make(k,n,m,t,a)){std::cout<<"NOT_APPLICABLE (this sufficient family does not decide this input)\n";return 0;}}
 auto [v,e]=universal::counts(a);if(v[0]!=v[1]||v[1]!=v[2]||e[0]!=e[1]||e[1]!=e[2])throw std::runtime_error("verification failed");
 std::array<long long,3>B={0,n,0},C={0,0,n};std::array<universal::V,4>L={a.x,B,C,a.w};if(mirror)std::reverse(L.begin(),L.end());
 std::cout<<"YES for EVERY t-regular core; edge=abs(u-v)\n";for(int i=0;i<4;i++){std::cout<<"ABCD"[i]<<":";for(auto x:L[i])std::cout<<' '<<x;std::cout<<'\n';}std::cout<<"V:";for(auto x:v)std::cout<<' '<<x;std::cout<<"\nE:";for(auto x:e)std::cout<<' '<<x;std::cout<<'\n';return 0;
 }catch(std::exception&e){std::cerr<<e.what()<<'\n';return 2;}}
