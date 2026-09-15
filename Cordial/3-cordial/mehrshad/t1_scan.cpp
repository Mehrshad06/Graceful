// Exact classification of Ala(m, matching-core, k) [t=1] for 3-EQUITABLE
// labeling (edge = |f(u)-f(v)|). Count-based exhaustive search: for t=1 the
// whole problem depends only on the colour-count vectors, so this is exact.
//
//   A(m) complete to B(n); B-C a perfect matching (n pairs); C(n) complete to D(k).
//   P = 3x3 table of matched-pair colour types (row = B colour, col = C colour),
//       sum(P) = n, rowSums = beta (B counts), colSums = gamma (C counts).
//   core edge counts: e0=P00+P11+P22, e1=P01+P10+P12+P21, e2=P02+P20.
//   AB edges depend on (alpha,beta); CD edges on (gamma,delta), rule |i-j|.
//
// Prints, for each (m,n,k) with m<=k, whether it is 3-equitable (YES/NO).
#include <algorithm>
#include <array>
#include <cstdlib>
#include <iostream>
#include <vector>
using namespace std;
using A3=array<int,3>;

static bool bal(const A3&c){int mx=max({c[0],c[1],c[2]}),mn=min({c[0],c[1],c[2]});return mx-mn<=1;}
static vector<A3> comps(int n){vector<A3> v;for(int a=0;a<=n;a++)for(int b=0;b<=n-a;b++)v.push_back({a,b,n-a-b});return v;}
static A3 conv(const A3&L,const A3&R){A3 e{0,0,0};for(int i=0;i<3;i++)for(int j=0;j<3;j++)e[abs(i-j)]+=L[i]*R[j];return e;}

int main(int argc,char**argv){
    int NMAX=14,MK=14;
    if(argc>1)NMAX=atoi(argv[1]);
    if(argc>2)MK=atoi(argv[2]);
    cout<<"Ala(m,matching,k) t=1 3-equitable exact classification\n";
    cout<<"n in 1.."<<NMAX<<", 1<=m<=k<="<<MK<<"\n\n";
    for(int n=1;n<=NMAX;n++){
        auto CN=comps(n);
        for(int m=1;m<=MK;m++){
            auto CM=comps(m);
            for(int k=m;k<=MK;k++){
                auto CK=comps(k);
                bool ok=false;
                // enumerate P via margins beta,gamma then 4 free cells
                for(size_t bi=0;bi<CN.size()&&!ok;bi++)for(size_t gi=0;gi<CN.size()&&!ok;gi++){
                    A3 be=CN[bi],ga=CN[gi];
                    for(int p00=0;p00<=min(be[0],ga[0])&&!ok;p00++)
                    for(int p01=0;p01<=min(be[0]-p00,ga[1])&&!ok;p01++){
                        int p02=be[0]-p00-p01; if(p02<0||p02>ga[2])continue;
                        for(int p10=0;p10<=min(be[1],ga[0]-p00)&&!ok;p10++)
                        for(int p11=0;p11<=min(be[1]-p10,ga[1]-p01)&&!ok;p11++){
                            int p12=be[1]-p10-p11; if(p12<0||p12>ga[2]-p02)continue;
                            int p20=ga[0]-p00-p10; if(p20<0||p20>be[2])continue;
                            int p21=ga[1]-p01-p11; if(p21<0)continue;
                            int p22=be[2]-p20-p21; if(p22<0)continue;
                            if(p02+p12+p22!=ga[2])continue;
                            A3 ecore{p00+p11+p22,p01+p10+p12+p21,p02+p20};
                            for(size_t ai=0;ai<CM.size()&&!ok;ai++)for(size_t di=0;di<CK.size()&&!ok;di++){
                                A3 al=CM[ai],de=CK[di];
                                A3 vc{al[0]+be[0]+ga[0]+de[0],al[1]+be[1]+ga[1]+de[1],al[2]+be[2]+ga[2]+de[2]};
                                if(!bal(vc))continue;
                                A3 ab=conv(al,be),cd=conv(ga,de);
                                A3 ec{ab[0]+cd[0]+ecore[0],ab[1]+cd[1]+ecore[1],ab[2]+cd[2]+ecore[2]};
                                if(bal(ec))ok=true;
                            }
                        }
                    }
                }
                if(!ok) cout<<"NO  m="<<m<<" n="<<n<<" k="<<k<<"   (N="<<m+2*n+k<<", E="<<n*(m+k+1)<<")\n";
            }
        }
    }
    cout<<"\n(only NO cases listed above)\n";
    return 0;
}
