#include <algorithm>
#include <array>
#include <cstdlib>
#include <iostream>
#include <map>
#include <set>
#include <vector>
using namespace std;
using A3=array<int,3>;
static bool bal(const A3&c){return *max_element(c.begin(),c.end())-*min_element(c.begin(),c.end())<=1;}
static vector<A3> comps(int n){vector<A3> v;for(int a=0;a<=n;a++)for(int b=0;b<=n-a;b++)v.push_back({a,b,n-a-b});return v;}
static A3 conv(const A3&L,const A3&R){A3 e{0,0,0};for(int i=0;i<3;i++)for(int j=0;j<3;j++)e[abs(i-j)]+=L[i]*R[j];return e;}
static bool is_yes(int m,int n,int k){
    auto CN=comps(n),CM=comps(m),CK=comps(k);
    for(const A3&be:CN)for(const A3&ga:CN)
     for(int p00=0;p00<=min(be[0],ga[0]);p00++)
     for(int p01=0;p01<=min(be[0]-p00,ga[1]);p01++){int p02=be[0]-p00-p01;if(p02<0||p02>ga[2])continue;
     for(int p10=0;p10<=min(be[1],ga[0]-p00);p10++)
     for(int p11=0;p11<=min(be[1]-p10,ga[1]-p01);p11++){int p12=be[1]-p10-p11;if(p12<0||p12>ga[2]-p02)continue;
       int p20=ga[0]-p00-p10;if(p20<0||p20>be[2])continue;int p21=ga[1]-p01-p11;if(p21<0)continue;int p22=be[2]-p20-p21;if(p22<0)continue;
       A3 ec0{p00+p11+p22,p01+p10+p12+p21,p02+p20};
       for(const A3&al:CM)for(const A3&de:CK){
         A3 vc{al[0]+be[0]+ga[0]+de[0],al[1]+be[1]+ga[1]+de[1],al[2]+be[2]+ga[2]+de[2]};
         if(!bal(vc))continue; A3 ab=conv(al,be),cd=conv(ga,de);
         A3 e{ab[0]+cd[0]+ec0[0],ab[1]+cd[1]+ec0[1],ab[2]+cd[2]+ec0[2]};
         if(bal(e))return true;
       }}}
    return false;
}
int main(int argc,char**argv){
    int LO=argc>1?atoi(argv[1]):7, HI=argc>2?atoi(argv[2]):24;
    // key: (m%6,n%6,k%6) -> set of statuses seen (for m,n,k in [LO,HI], m<=k)
    map<array<int,3>,set<int>> g;
    for(int n=LO;n<=HI;n++)for(int m=LO;m<=HI;m++)for(int k=m;k<=HI;k++){
        array<int,3> r{m%6,n%6,k%6}; g[r].insert(is_yes(m,n,k)?1:0);
    }
    int mixed=0; for(auto&kv:g) if(kv.second.size()>1) mixed++;
    cout<<"regime m,n,k in ["<<LO<<","<<HI<<"], m<=k: residue classes="<<g.size()<<", MIXED="<<mixed<<"\n";
    cout<<"=> residue-determined (periodic mod6): "<<(mixed==0?"YES":"NO")<<"\n";
    return 0;
}
