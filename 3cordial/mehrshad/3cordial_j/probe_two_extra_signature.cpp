#include "sum_family.hpp"
using namespace std;using namespace sf;
int main(){for(int tm=0;tm<3;tm++){int ok=0;cout<<"tmod="<<tm<<'\n';for(int s=0;s<3;s++)for(int m=1;m<=3;m++)for(int k=1;k<=3;k++){int eps=s==0?0:(s==1?1:-1),er=(s*tm)%3,delta=er==0?0:(er==1?1:-1);bool found=false;for(auto a:comps(m)){for(auto d:comps(k)){for(int b=0;b<3;b++)for(int c=0;c<3;c++){V B{},C{},h{};B[b]=eps;C[c]=eps;h[(b+c)%3]=er==2?2:delta;auto v=add(add(a,B),add(C,d)),e=add(add(conv(a,B),h),conv(C,d));if(bal(v)&&bal(e))found=true;}}}if(found)ok++;else cout<<"missing s="<<s<<" m="<<m<<" k="<<k<<'\n';}cout<<"count="<<ok<<"/27\n";}}

