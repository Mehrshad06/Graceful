// Fast check: for t=1, are there NON-3-equitable cases at n>=7 that the parity
// theorem does NOT explain (e.g. large-k asymmetry)? Scans given n,m ranges and
// k up to KMAX. Prints any NO case not covered by the parity obstruction.
#include <algorithm>
#include <array>
#include <cstdlib>
#include <iostream>
#include <vector>
using namespace std;
using A3=array<int,3>;
static bool bal(const A3&c){return *max_element(c.begin(),c.end())-*min_element(c.begin(),c.end())<=1;}
static vector<A3> comps(int n){vector<A3> v;for(int a=0;a<=n;a++)for(int b=0;b<=n-a;b++)v.push_back({a,b,n-a-b});return v;}
static A3 conv(const A3&L,const A3&R){A3 e{0,0,0};for(int i=0;i<3;i++)for(int j=0;j<3;j++)e[abs(i-j)]+=L[i]*R[j];return e;}
static bool is_yes(int m,int n,int k){
    auto CN=comps(n),CM=comps(m),CK=comps(k);
    for(const A3&be:CN)for(const A3&ga:CN){
        // core edge-vectors reachable with margins be,ga
        // enumerate 4 free cells
        for(int p00=0;p00<=min(be[0],ga[0]);p00++)
        for(int p01=0;p01<=min(be[0]-p00,ga[1]);p01++){int p02=be[0]-p00-p01;if(p02<0||p02>ga[2])continue;
        for(int p10=0;p10<=min(be[1],ga[0]-p00);p10++)
        for(int p11=0;p11<=min(be[1]-p10,ga[1]-p01);p11++){int p12=be[1]-p10-p11;if(p12<0||p12>ga[2]-p02)continue;
            int p20=ga[0]-p00-p10;if(p20<0||p20>be[2])continue;
            int p21=ga[1]-p01-p11;if(p21<0)continue;
            int p22=be[2]-p20-p21;if(p22<0)continue;
            A3 ec0{p00+p11+p22,p01+p10+p12+p21,p02+p20};
            for(const A3&al:CM)for(const A3&de:CK){
                A3 vc{al[0]+be[0]+ga[0]+de[0],al[1]+be[1]+ga[1]+de[1],al[2]+be[2]+ga[2]+de[2]};
                if(!bal(vc))continue;
                A3 ab=conv(al,be),cd=conv(ga,de);
                A3 e{ab[0]+cd[0]+ec0[0],ab[1]+cd[1]+ec0[1],ab[2]+cd[2]+ec0[2]};
                if(bal(e))return true;
            }
        }}
    }
    return false;
}
static bool parity_NO(int m,int n,int k){
    int da=n,db=m+1,dc=k+1,dd=n;
    if(!((da%2==db%2)&&(db%2==dc%2)&&(dc%2==dd%2)))return false;
    long long N=m+2*n+k,E=(long long)n*(m+k+1);
    if(N%3||E%3)return false;
    int allodd=da%2;
    long long V1=N/3,eps=E/3;
    long long forced=allodd?(V1%2):0;
    return (eps%2)!=forced;
}
int main(int argc,char**argv){
    int nlo=argc>1?atoi(argv[1]):7, nhi=argc>2?atoi(argv[2]):12;
    int mhi=argc>3?atoi(argv[3]):6, KMAX=argc>4?atoi(argv[4]):60;
    long long unexpl=0;
    for(int n=nlo;n<=nhi;n++)for(int m=1;m<=mhi;m++)for(int k=m;k<=KMAX;k++){
        bool no=!is_yes(m,n,k);
        if(no&&!parity_NO(m,n,k)){++unexpl;cout<<"UNEXPLAINED NO: m="<<m<<" n="<<n<<" k="<<k<<" (m+k mod6="<<(m+k)%6<<")\n";}
    }
    cout<<"done. unexplained-by-parity NO cases (n="<<nlo<<".."<<nhi<<", m<="<<mhi<<", k<="<<KMAX<<"): "<<unexpl<<"\n";
    return 0;
}
