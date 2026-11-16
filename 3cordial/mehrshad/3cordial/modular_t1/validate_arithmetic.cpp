#include "arithmetic.hpp"
using namespace modt1;
bool class3(ll m,ll k){if(m>k)swap(m,k);return (m%2==0&&k%2==0&&(m+k)%6==0)||(m>=4&&m%2==0&&k>=2*m+3&&(k-2*m-3)%6==0)||(m==1&&((k>=9&&k%3==0)||(k>=11&&k%3==2)))||(m==2&&k>=10&&k%3==1)||(m==3&&(k==7||(k>=13&&k%3==1)));}
int main(){try{ll count=0;for(int n=1;n<=8;n++){auto core=buildCore(n);for(int m=1;m<=40;m++)for(int k=1;k<=40;k++){auto a=solve(m,n,k,core);Witness w;bool old=solveAla(m,n,k,core,&w);if(a.yes!=old)throw runtime_error("old comparison");if(a.yes){certificate(a,core);if(!verifyLabeling(m,n,k,buildLabeling(w)))throw runtime_error("old witness");}count++;}}
 cout<<"arithmetic elimination vs reference: "<<count<<" inputs n<=8, m,k<=40, zero differences\n";
 ll tails=0;for(int n=1;n<=10;n++){auto core=buildCore(n);for(int m=1;m<=20;m++){ll K=rowThreshold(m,n);for(int r=0;r<3;r++){ll k=K+(r-K%3+3)%3;bool v=solve(m,n,k,core).yes;for(ll off:{0LL,3LL,6LL,30LL,3000LL,300000000000LL}){auto a=solve(m,n,k+off,core);if(a.yes!=v)throw runtime_error("tail periodicity");if(a.yes)certificate(a,core);tails++;}}}}
 cout<<"row period-3 checks including huge k: "<<tails<<" passed\n";
 auto c3=buildCore(3);ll c=0;for(int m=1;m<=300;m++)for(int k=m;k<=300;k++){auto a=solve(m,3,k,c3);if(a.yes==class3(m,k))throw runtime_error("n3 proposed classification");if(a.yes)certificate(a,c3);c++;}cout<<"n=3 formula vs exact: "<<c<<" finite-grid cases passed (global proof is separate)\nALL CHECKS PASSED\n";
 }catch(exception&e){cerr<<"FAIL "<<e.what()<<'\n';return 1;}}
