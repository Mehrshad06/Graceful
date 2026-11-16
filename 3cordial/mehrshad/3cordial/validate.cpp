#include "matching_reference.hpp"
#include "core_reference.hpp"
#include "diagonal.hpp"
#include "universal.hpp"
#include "image_lift.hpp"
#include <regex>
static bool brute(const gc::Graph&G,int m,int k){
 int n=G.n,N=m+2*n+k;vector<pair<int,int>>edges;for(int a=0;a<m;a++)for(int b=0;b<n;b++)edges.push_back({a,m+b});for(int b=0;b<n;b++)for(int c=0;c<n;c++)if(G.rows[b]>>c&1)edges.push_back({m+b,m+n+c});for(int c=0;c<n;c++)for(int d=0;d<k;d++)edges.push_back({m+n+c,m+2*n+d});vector<int>L(N);array<int,3>V{};int hi=(N+2)/3,lo=N/3;
 auto dfs=[&](auto&&self,int pos)->bool{if(pos==N){if(*min_element(V.begin(),V.end())<lo)return false;array<int,3>E{};for(auto[u,v]:edges)E[abs(L[u]-L[v])]++;return *max_element(E.begin(),E.end())-*min_element(E.begin(),E.end())<=1;}for(int c=0;c<3;c++)if(V[c]<hi){L[pos]=c;V[c]++;if(self(self,pos+1))return true;V[c]--;}return false;};return dfs(dfs,0);
}
int main(int argc,char**argv){try{
 for(int n=1;n<=300;n++){auto a=diagonal::make(n);if(diagonal::counts(a)!=diagonal::direct(diagonal::expand(a)))throw runtime_error("diagonal direct mismatch");}
 cout<<"diagonal direct graph verification n=1..300: PASS\n";
 for(int n=1;n<=100000;n++)diagonal::counts(diagonal::make(n));for(int n:{99999998,99999999,100000000})diagonal::counts(diagonal::make(n));
 cout<<"diagonal compressed checks n=1..100000 and 3 large cases: PASS\n";
 int cases=0,ys=0,ns=0;for(int n=1;n<=3;n++)for(unsigned mask=0;mask<(1u<<(n*n));mask++){
 gc::Graph G;G.n=n;G.rows.resize(n);vector<int>cd(n);for(int i=0;i<n;i++){G.rows[i]=(mask>>(i*n))&((1u<<n)-1);for(int j=0;j<n;j++)cd[j]+=(G.rows[i]>>j)&1;}
 G.t=__builtin_popcount(G.rows[0]);if(G.t<1)continue;bool regular=true;for(int i=0;i<n;i++)regular&=__builtin_popcount(G.rows[i])==G.t&&cd[i]==G.t;if(!regular)continue;
 auto P=gc::computeProfile(G);auto M=buildCore(n);for(int m=1;m<=2;m++)for(int k=1;k<=2;k++){bool b=brute(G,m,k);gc::Witness w;bool y=gc::solveG(m,k,P,&w);if(y!=b)throw runtime_error("fixed core vs brute mismatch");if(y){gc::Labeling L;if(!gc::buildLabeling(G,w,L)||!gc::verifyLabeling(G,m,k,L))throw runtime_error("core witness failed");ys++;}else ns++;if(G.t==1){Witness mw;bool my=solveAla(m,n,k,M,&mw);if(my!=b||(my&&!verifyLabeling(m,n,k,buildLabeling(mw))))throw runtime_error("matching vs brute mismatch");}cases++;}}
 cout<<"all labelled regular cores n<=3, m,k<=2: "<<cases<<" cases; YES="<<ys<<" NO="<<ns<<"; independent exhaustive labels: PASS\n";
 if(argc==2){ifstream in(argv[1]);if(!in)throw runtime_error("cannot open root results");string s;regex head("M=([0-9]+) N=([0-9]+) K=([0-9]+) T=([0-9]+)");smatch match;map<int,vector<CoreEntry>>cache;int count=0,no=0;while(getline(in,s))if(regex_search(s,match,head)){int m=stoi(match[1]),n=stoi(match[2]),k=stoi(match[3]);if(stoi(match[4])!=1)throw runtime_error("unexpected t");getline(in,s);bool expected=s.find("not found")==string::npos;if(!cache.count(n))cache[n]=buildCore(n);Witness w;bool y=solveAla(m,n,k,cache[n],&w);if(y!=expected)throw runtime_error("root result mismatch");if(y&&!verifyLabeling(m,n,k,buildLabeling(w)))throw runtime_error("root witness failed");count++;no+=!y;}if(count!=512)throw runtime_error("root record count");cout<<"root 3cordial.txt: "<<count<<"/512 agree; NO="<<no<<"; all YES rebuilt and checked: PASS\n";}
 for(auto a:vector<array<int,3>>{{2,3,4},{4,7,31}}){auto c=buildCore(a[1]);if(solveAla(a[0],a[1],a[2],c,nullptr))throw runtime_error("known NO regression");}cout<<"known parity and asymmetric NO cases: PASS\n";
 // Third supplied image: check its literal counts, not the replacement construction.
 for(long long q=0;q<=3;q++){diagonal::Certificate a{3*q+2,{0,0,3*q+2},{2*q+1,1,q},{2*q,q+2,0},{1,3*q,1},{q,q+1,0,0,1,0,q,0,0}};auto z=diagonal::direct(diagonal::expand(a));cout<<"third image q="<<q<<" n="<<a.n<<" V=";for(auto v:z.first)cout<<v<<',';cout<<" E=";for(auto e:z.second)cout<<e<<',';cout<<" balanced="<<(*max_element(z.second.begin(),z.second.end())-*min_element(z.second.begin(),z.second.end())<=1)<<'\n';}
 int universalCases=0;
 for(int n=1;n<=24;n++)for(int t=1;t<=n;t++){
  gc::Graph G;G.n=n;G.t=t;G.rows.assign(n,0);for(int i=0;i<n;i++)for(int s=0;s<t;s++)G.rows[i]|=1u<<((i+s)%n);
  for(int m=1;m<=40;m++)for(int k=1;k<=40;k++){universal::Certificate a;if(!universal::make(m,n,k,t,a))continue;
   gc::Labeling L;for(int i=0;i<3;i++){L.A.insert(L.A.end(),a.x[i],i);L.D.insert(L.D.end(),a.w[i],i);}L.B.assign(n,1);L.C.assign(n,2);
   array<long long,3>v,e;if(!gc::verifyLabeling(G,m,k,L,&v,&e)||make_pair(v,e)!=universal::counts(a))throw runtime_error("universal actual graph check");universalCases++;
  }
 }
 cout<<"universal construction on explicit regular cores, n<=24, m,k<=40: "<<universalCases<<" certificates, direct verification PASS\n"; int liftCases=0;for(int n=1;n<=24;n++)if(n%3!=2)for(int a=0;a<=4;a++)for(int b=0;b<=4;b++){
 if(n%3==1 && a!=0)continue; auto z=image_lift::make(n,a,b);auto got=diagonal::direct(image_lift::expand(z));if(got!=image_lift::counts(z))throw runtime_error("image lift counts");for(auto s:{got.first,got.second})if(*max_element(s.begin(),s.end())-*min_element(s.begin(),s.end())>1)throw runtime_error("image lift balance");liftCases++;
 }cout<<"unequal image lifts: "<<liftCases<<" explicit witnesses, direct verification PASS\n"; cout<<"ALL CHECKS PASSED\n";return 0;}catch(exception&e){cerr<<"FAIL: "<<e.what()<<'\n';return 1;}}



