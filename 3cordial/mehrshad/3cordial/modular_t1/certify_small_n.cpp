#include "strip_certificate.hpp"
using namespace modt1;
#include "small_formulas.hpp"
void put(ostream&o,const Answer&a,const vector<CoreEntry>&C,string role){auto z=certificate(a,C);o<<role<<'\t'<<a.m<<'\t'<<a.n<<'\t'<<a.k;for(auto v:{z.A,z.B,z.C,z.D})for(auto x:v)o<<'\t'<<x;for(auto x:z.P)o<<'\t'<<x;o<<'\n';}
void checkCover(int nn,ostream&out,ostream&cert){
 auto C=buildCore(nn);map<pair<int,int>,vector<CoreEntry>>unused; (void)unused;
 vector<CoreEntry>restricted;for(auto&e:C)if(e.q==0&&e.r>=1&&(abs(e.b-e.c)==e.r||abs(e.b-e.c)==3*e.r))restricted.push_back(e);
 struct Base{bool ok=false;ll m=0,k=0,c=0;Answer ans;};Base bases[3][6];
 for(int m=1;m<=64;m++)for(int k=1;k<=64;k++){auto a=solve(m,nn,k,restricted);if(!a.yes)continue;auto&b=bases[m%3][k%6];if(!b.ok||k-2*m>b.c||(k-2*m==b.c&&k<b.k))b={true,m,k,k-2*m,a};}
 ll H=1,B=1;int nbase=0;for(int i=0;i<3;i++)for(int j=0;j<6;j++){auto b=bases[i][j];if(b.ok){H=max({H,b.m+1,b.k+1});nbase++;put(cert,b.ans,restricted,"cone");out<<"base n="<<nn<<" m%3="<<i<<" k%6="<<j<<" m0="<<b.m<<" k0="<<b.k<<" c="<<b.c<<'\n';}}
 if(nn==5)H=max(H,16LL); B=H;for(int al=0;al<6;al++)for(int ka=0;ka<6;ka++){auto q=bases[al%3][ka],r=bases[ka%3][al];if(q.ok&&r.ok){B=max({B,2*llabs(q.c)+llabs(r.c)+3,llabs(q.c)+2*llabs(r.c)+3});continue;}
  if(nn!=3&&nn!=5)throw runtime_error("uncovered class outside n3,n5");
  if(!q.ok&&!r.ok){if(!(al%2==0&&ka%2==0&&(al+ka)%6==(nn==3?0:2)))throw runtime_error("uncovered class not parity");}
  else {int aa=q.ok?al:ka,kk=q.ok?ka:al;ll c=q.ok?q.c:r.c,first=c+1;while((first-(kk-2*aa))%6)first++;if(!(aa%2==0&&kk%2==1&&(aa+kk)%6==(nn==3?3:5)&&first>=(nn==3?3:5)))throw runtime_error("uncovered cone not in NO strip");}
 }
 auto check=[&](ll m,ll k){auto a=solve(m,nn,k,C);bool predictedNo=smallrule::no(nn,m,k);if(a.yes==predictedNo)throw runtime_error("finite classifier mismatch");if(a.yes)certificate(a,C);};
 ll finite=0;for(ll m=1;m<=B;m++)for(ll k=1;k<=B;k++){check(m,k);finite++;}
 ll rows=0;for(ll m=1;m<H;m++){ll K=rowThreshold(m,nn);for(ll k=1;k<K+3;k++){check(m,k);finite++;}for(int r=0;r<3;r++){ll k=K+(r-K%3+3)%3;auto a=solve(m,nn,k,C);bool noTail=smallrule::no(nn,m,k);if(noTail!=smallrule::no(nn,m,k+3))throw runtime_error("rule tail not period3");if(a.yes==noTail)throw runtime_error("row tail mismatch");if(a.yes){if(C[a.coreIndex].r!=0)throw runtime_error("large row witness has r>0");put(cert,a,C,"row_tail");}rows++;}}
 out<<"n="<<nn<<" bases="<<nbase<<" H="<<H<<" B="<<B<<" finite_checks="<<finite<<" certified_tail_classes="<<rows<<"; all complement regions certified by cone inequalities and exact row theorem\n";
}
int main(int argc,char**argv){try{string path=argc==2?argv[1]:"n3_basis.tsv";ofstream cert(path);if(!cert)throw runtime_error("certificate output");cert<<"role\tm\tn\tk\tA0\tA1\tA2\tB0\tB1\tB2\tC0\tC1\tC2\tD0\tD1\tD2\tP00\tP01\tP02\tP10\tP11\tP12\tP20\tP21\tP22\n";
 core=buildCore(3);for(auto c:vector<pair<int,int>>{{0,3},{2,1},{4,5}}){bool proven=stripNO(c.first,c.second,4,3);cout<<"n3 real-relaxation NO strip m%6="<<c.first<<" k%6="<<c.second<<" m>=4 k>=2m+3: "<<(proven?"PROVED":"FAILED")<<'\n';if(!proven)throw runtime_error("strip proof failed");}
 n=5;core=buildCore(5);for(auto c:vector<pair<int,int>>{{0,5},{2,3},{4,1}}){bool proven=stripNO(c.first,c.second,16,5);cout<<"n5 real-relaxation NO strip m%6="<<c.first<<" k%6="<<c.second<<" m>=16 k>=2m+5: "<<(proven?"PROVED":"FAILED")<<'\n';if(!proven)throw runtime_error("n5 strip proof");} for(int nn=2;nn<=6;nn++)checkCover(nn,cout,cert);
 auto C=buildCore(1);vector<CoreEntry>empty;for(auto&e:C)if(e.q==0&&e.r==0)empty.push_back(e);for(int m=1;m<=3;m++)for(int k=1;k<=3;k++){auto a=solve(m,1,k,empty);if(!a.yes)throw runtime_error("n1 base");put(cert,a,empty,"n1_base");}
 cout<<"n1 nine residue bases with q=r=0: VERIFIED\nGLOBAL CLASSIFICATIONS n=1..6 CERTIFIED\n";return 0;}catch(exception&e){cerr<<"FAIL "<<e.what()<<'\n';return 1;}}

