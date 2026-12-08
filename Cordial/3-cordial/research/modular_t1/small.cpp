#include "small_formulas.hpp"
#include <iostream>
#include <string>
int main(int argc,char**argv){try{if(argc!=4)throw std::runtime_error("Usage: small.exe m n k; exact closed classification n=1..6");long long m=std::stoll(argv[1]),k=std::stoll(argv[3]);int n=std::stoi(argv[2]);if(m<1||k<1||m>1000000000000LL||k>1000000000000LL||n<1||n>6)throw std::runtime_error("1<=n<=6; 1<=m,k<=10^12");std::cout<<(smallrule::no(n,m,k)?"NO":"YES")<<" m="<<m<<" n="<<n<<" k="<<k<<" t=1 edge=abs(u-v); global certified formula\n";return 0;}catch(std::exception&e){std::cerr<<e.what()<<'\n';return 2;}}
