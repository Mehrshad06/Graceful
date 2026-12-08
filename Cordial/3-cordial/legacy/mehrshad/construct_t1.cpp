// Explicit CONSTRUCTION of a 3-equitable labeling for Ala(m, matching-core, k)
// [t=1], edge rule |f(u)-f(v)|. For every "YES" (m,n,k) it builds a concrete
// labeling and VERIFIES it directly on the full edge set; for "NO" it prints
// NOT 3-CORDIAL. Output format matches ala_3_equitable_with_labelings.txt.
//
// IDEA (why it works): under |i-j| a uniform 3-coloring makes edge labels come
// out 3:4:2 (too many 1's, too few 2's), and vertex-balance forces ~N/3 color-1
// vertices which pump even more label-1 edges. So we do NOT balance each part;
// instead we SEARCH the colour-count vectors alpha(A),beta(B),gamma(C),delta(D)
// and the matched-pair table P (which fixes the core edge colours) -- for t=1
// the whole labeling is determined by these counts, so this search is exact and
// finds a labeling exactly when one exists. We then realize it concretely.
//
// Usage:
//   construct_t1 NMAX MK        -> writes construct_t1_labelings.txt for
//                                   2<=n<=NMAX, 1<=m<=k<=MK
//   construct_t1 --one m n k    -> prints one case to stdout
#include <algorithm>
#include <array>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
using namespace std;
using A3=array<int,3>;

static bool bal(const A3&c){int mx=max({c[0],c[1],c[2]}),mn=min({c[0],c[1],c[2]});return mx-mn<=1;}
static vector<A3> comps(int n){vector<A3> v;for(int a=0;a<=n;a++)for(int b=0;b<=n-a;b++)v.push_back({a,b,n-a-b});return v;}
static A3 conv(const A3&L,const A3&R){A3 e{0,0,0};for(int i=0;i<3;i++)for(int j=0;j<3;j++)e[abs(i-j)]+=L[i]*R[j];return e;}

// A found labeling: color-count vectors + the 3x3 matched-pair table P.
struct Wit{bool ok=false; A3 al,be,ga,de; int P[3][3];};

static Wit findWitness(int m,int n,int k){
    Wit w;
    auto CN=comps(n); auto CM=comps(m); auto CK=comps(k);
    for(const A3&be:CN)for(const A3&ga:CN){
        // enumerate matched-pair tables P with row margins be, col margins ga
        for(int p00=0;p00<=min(be[0],ga[0]);p00++)
        for(int p01=0;p01<=min(be[0]-p00,ga[1]);p01++){
            int p02=be[0]-p00-p01; if(p02<0||p02>ga[2])continue;
            for(int p10=0;p10<=min(be[1],ga[0]-p00);p10++)
            for(int p11=0;p11<=min(be[1]-p10,ga[1]-p01);p11++){
                int p12=be[1]-p10-p11; if(p12<0||p12>ga[2]-p02)continue;
                int p20=ga[0]-p00-p10; if(p20<0||p20>be[2])continue;
                int p21=ga[1]-p01-p11; if(p21<0)continue;
                int p22=be[2]-p20-p21; if(p22<0)continue;
                A3 ecore{p00+p11+p22,p01+p10+p12+p21,p02+p20};
                for(const A3&al:CM)for(const A3&de:CK){
                    A3 vc{al[0]+be[0]+ga[0]+de[0],al[1]+be[1]+ga[1]+de[1],al[2]+be[2]+ga[2]+de[2]};
                    if(!bal(vc))continue;
                    A3 ab=conv(al,be),cd=conv(ga,de);
                    A3 ec{ab[0]+cd[0]+ecore[0],ab[1]+cd[1]+ecore[1],ab[2]+cd[2]+ecore[2]};
                    if(bal(ec)){
                        w.ok=true; w.al=al; w.be=be; w.ga=ga; w.de=de;
                        w.P[0][0]=p00;w.P[0][1]=p01;w.P[0][2]=p02;
                        w.P[1][0]=p10;w.P[1][1]=p11;w.P[1][2]=p12;
                        w.P[2][0]=p20;w.P[2][1]=p21;w.P[2][2]=p22;
                        return w;
                    }
                }
            }
        }
    }
    return w;
}

// Realize concrete labels from the witness and VERIFY on the full edge set.
struct Lab{vector<int> a,b,c,d; A3 vc,ec;};
static bool realize(int m,int n,int k,const Wit&w,Lab&L,string&why){
    L.a.clear();L.b.clear();L.c.clear();L.d.clear();
    for(int col=0;col<3;col++)for(int z=0;z<w.al[col];z++)L.a.push_back(col);
    for(int col=0;col<3;col++)for(int z=0;z<w.de[col];z++)L.d.push_back(col);
    // matched pairs in table order: b_i paired with c_i (identity matching)
    for(int i=0;i<3;i++)for(int j=0;j<3;j++)for(int z=0;z<w.P[i][j];z++){L.b.push_back(i);L.c.push_back(j);}
    if((int)L.a.size()!=m||(int)L.b.size()!=n||(int)L.c.size()!=n||(int)L.d.size()!=k){why="size";return false;}
    // vertex counts
    A3 vc{0,0,0};
    for(int x:L.a)vc[x]++; for(int x:L.b)vc[x]++; for(int x:L.c)vc[x]++; for(int x:L.d)vc[x]++;
    // edges: A-B complete, B-C matching (b_i-c_i), C-D complete
    A3 ec{0,0,0};
    for(int x:L.a)for(int y:L.b)ec[abs(x-y)]++;
    for(int i=0;i<n;i++)ec[abs(L.b[i]-L.c[i])]++;
    for(int x:L.c)for(int y:L.d)ec[abs(x-y)]++;
    if(!bal(vc)){why="vertex not balanced";return false;}
    if(!bal(ec)){why="edge not balanced";return false;}
    L.vc=vc;L.ec=ec;return true;
}

static void printCase(ostream&out,int m,int n,int k){
    out<<"m="<<m<<", n="<<n<<", k="<<k<<", t=1, G_class=1: ";
    Wit w=findWitness(m,n,k);
    if(!w.ok){out<<"NOT 3-CORDIAL\n\n";return;}
    Lab L; string why;
    if(!realize(m,n,k,w,L,why)){out<<"ERROR("<<why<<")\n\n";return;}
    out<<"3-CORDIAL\n";
    out<<"  G adjacency matrix (rows B, columns C):\n";
    for(int r=0;r<n;r++){for(int c=0;c<n;c++){out<<(r==c?'1':'0');if(c+1<n)out<<' ';}if(r+1<n)out<<'\n';}
    out<<'\n';
    out<<"  Vertex class counts: ["<<L.vc[0]<<", "<<L.vc[1]<<", "<<L.vc[2]<<"]\n";
    out<<"  Edge class counts: ["<<L.ec[0]<<", "<<L.ec[1]<<", "<<L.ec[2]<<"]\n";
    out<<"  Vertex labels:\n    ";
    bool first=true;
    auto emit=[&](const string&nm,int val){ if(!first)out<<", "; out<<nm<<'='<<val; first=false; };
    for(int i=0;i<m;i++)emit("a"+to_string(i+1),L.a[i]);
    for(int i=0;i<n;i++)emit("b"+to_string(i+1),L.b[i]);
    for(int i=0;i<n;i++)emit("c"+to_string(i+1),L.c[i]);
    for(int i=0;i<k;i++)emit("d"+to_string(i+1),L.d[i]);
    out<<"\n\n";
}

int main(int argc,char**argv){
    if(argc>=5&&string(argv[1])=="--one"){
        int m=atoi(argv[2]),n=atoi(argv[3]),k=atoi(argv[4]);
        printCase(cout,m,n,k); return 0;
    }
    int NMAX=argc>1?atoi(argv[1]):12, MK=argc>2?atoi(argv[2]):12;
    ofstream out("construct_t1_labelings.txt");
    out<<"Ala(m, matching, k) [t=1] 3-EQUITABLE explicit constructions\n";
    out<<"Edge rule: |f(u)-f(v)|.  2<=n<="<<NMAX<<", 1<=m<=k<="<<MK<<"\n\n";
    long long yes=0,no=0;
    for(int n=2;n<=NMAX;n++)for(int m=1;m<=MK;m++)for(int k=m;k<=MK;k++){
        Wit w=findWitness(m,n,k);
        if(w.ok)yes++;else no++;
        printCase(out,m,n,k);
    }
    out<<"TOTAL: "<<(yes+no)<<"  3-CORDIAL: "<<yes<<"  NOT: "<<no<<"\n";
    cerr<<"done. YES="<<yes<<" NO="<<no<<" -> construct_t1_labelings.txt\n";
    return 0;
}
