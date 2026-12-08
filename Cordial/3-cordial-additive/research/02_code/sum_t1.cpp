// Additive Z3 labeling ONLY. See PROOF_t1_fa.md for the all-parameter proof.
#include <algorithm>
#include <array>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>
using namespace std;
using I=long long; using V=array<I,3>; using P=array<I,9>;
struct Model{V a{},d{},b{},c{},v{},e{}; P p{};};
bool bal(V x){return *max_element(x.begin(),x.end())-*min_element(x.begin(),x.end())<=1;}
V conv(V x,V y){V z{};for(int i=0;i<3;i++)for(int j=0;j<3;j++)z[(i+j)%3]+=x[i]*y[j];return z;}
void evaluate(Model& x){x.b={};x.c={};V h{};for(int i=0;i<3;i++)for(int j=0;j<3;j++){I z=x.p[3*i+j];x.b[i]+=z;x.c[j]+=z;h[(i+j)%3]+=z;}V u=conv(x.a,x.b),w=conv(x.c,x.d);for(int i=0;i<3;i++){x.v[i]=x.a[i]+x.b[i]+x.c[i]+x.d[i];x.e[i]=u[i]+w[i]+h[i];}}
vector<V> small(int r){vector<V> z;for(int a=0;a<=1;a++)for(int b=0;b<=1;b++)for(int c=0;c<=1;c++)if(a+b+c==r)z.push_back({a,b,c});return z;}
vector<P> patches(int r){vector<P> out;P p{};auto rec=[&](auto&& self,int i,int left)->void{if(i==8){p[i]=left;out.push_back(p);return;}for(int j=0;j<=left;j++){p[i]=j;self(self,i+1,left-j);}};rec(rec,0,r);return out;}
array<Model,27> makeTable(){array<Model,27> table{};for(int a=0;a<3;a++)for(int n=0;n<3;n++)for(int d=0;d<3;d++){bool found=false;for(auto p:patches(n)){for(auto aa:small(a)){for(auto dd:small(d)){Model z;z.a=aa;z.d=dd;z.p=p;evaluate(z);if(bal(z.v)&&bal(z.e)){table[9*a+3*n+d]=z;found=true;break;}}if(found)break;}if(found)break;}if(!found)throw runtime_error("missing residue certificate");}return table;}
Model build(I m,I n,I k){static auto table=makeTable();Model z=table[9*(m%3)+3*(n%3)+k%3];for(int i=0;i<3;i++){z.a[i]+=m/3;z.d[i]+=k/3;z.p[3*i+i]+=n/3;}evaluate(z);if(!bal(z.v)||!bal(z.e))throw runtime_error("construction failed");return z;}
void pv(V v){cout<<v[0]<<','<<v[1]<<','<<v[2];}
// Independent explicit vertex/edge walk; no convolution or count formulas.
bool direct(const Model& z){vector<int>a,b,c,d;for(int i=0;i<3;i++){a.insert(a.end(),z.a[i],i);d.insert(d.end(),z.d[i],i);for(int j=0;j<3;j++)for(I q=0;q<z.p[3*i+j];q++){b.push_back(i);c.push_back(j);}}V vv{},ee{};for(auto *p:{&a,&b,&c,&d})for(int x:*p)vv[x]++;for(int x:a)for(int y:b)ee[(x+y)%3]++;for(size_t i=0;i<b.size();i++)ee[(b[i]+c[i])%3]++;for(int x:c)for(int y:d)ee[(x+y)%3]++;return vv==z.v&&ee==z.e&&bal(vv)&&bal(ee);}
int positive(const char* p,int hi){size_t end=0;long long x=stoll(p,&end);if(p[end]||x<1||x>hi)throw runtime_error("parameter outside supported range");return (int)x;}
int main(int argc,char**argv){try{string mode=argc>1?argv[1]:"";if(mode=="--table"&&argc==2){auto t=makeTable();cout<<"|r_m|r_n|r_k|a|d|P (rows)|V residual|E residual|\n|---|---|---|---|---|---|---|---|\n";for(int a=0;a<3;a++)for(int n=0;n<3;n++)for(int d=0;d<3;d++){auto z=t[9*a+3*n+d];cout<<'|'<<a<<'|'<<n<<'|'<<d<<'|';pv(z.a);cout<<'|';pv(z.d);cout<<'|';for(int i=0;i<9;i++)cout<<z.p[i]<<(i==8?'|':(i%3==2?';':','));pv(z.v);cout<<'|';pv(z.e);cout<<"|\n";}return 0;}
if(mode=="--test"&&(argc==3||argc==4)){int hi=positive(argv[2],500),dh=argc==4?positive(argv[3],100):min(hi,15);I count=0,walk=0;for(int m=1;m<=hi;m++)for(int n=1;n<=hi;n++)for(int k=1;k<=hi;k++){auto z=build(m,n,k);count++;if(m<=dh&&n<=dh&&k<=dh){if(!direct(z))throw runtime_error("direct mismatch");walk++;}}cout<<"rule=SUM_MOD_3 t=1 count_checks="<<count<<" independent_edge_walks="<<walk<<" all_passed\n";return 0;}
if((mode=="--counts"||mode=="--show")&&argc==5){int m=positive(argv[2],100000000),n=positive(argv[3],100000000),k=positive(argv[4],100000000);auto z=build(m,n,k);cout<<"rule=SUM_MOD_3 t=1 m="<<m<<" n="<<n<<" k="<<k<<"\nA=";pv(z.a);cout<<" D=";pv(z.d);cout<<"\nP=";for(int i=0;i<9;i++)cout<<z.p[i]<<(i==8?'\n':(i%3==2?';':','));cout<<"V=";pv(z.v);cout<<" E=";pv(z.e);cout<<"\nYES (constructive theorem)\n";if(mode=="--show"){if(m+2LL*n+k>100000)throw runtime_error("use --counts for more than 100000 vertices");for(int part=0;part<4;part++){cout<<"ABCD"[part]<<":";if(part==0||part==3){V v=part==0?z.a:z.d;for(int i=0;i<3;i++)for(I j=0;j<v[i];j++)cout<<i;}else for(int i=0;i<3;i++)for(int j=0;j<3;j++)for(I q=0;q<z.p[3*i+j];q++)cout<<(part==1?i:j);cout<<'\n';}if(1LL*n*(m+k+1)<=10000000){if(!direct(z))throw runtime_error("direct mismatch");cout<<"independent edge walk: PASS\n";}else cout<<"direct walk omitted (more than 10000000 edges); count certificate checked\n";}return 0;}
cerr<<"sum_t1 --table | --test hi [direct_hi] | --counts m n k | --show m n k\n";return 2;}catch(const exception&e){cerr<<e.what()<<'\n';return 2;}}
