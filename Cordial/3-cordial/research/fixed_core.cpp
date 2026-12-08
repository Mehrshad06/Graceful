// Reuses the exact profile algorithm of the read-only reference; see SOURCES_fa.md.
#include "core_reference.hpp"
int main(int argc,char**argv){try{
 if(argc!=4)throw runtime_error("Usage: fixed_core.exe graph.txt m k; graph format: n t followed by n binary rows");
 int m=stoi(argv[2]),k=stoi(argv[3]);if(m<1||k<1||m>10000||k>10000)throw runtime_error("m,k must be in 1..10000");
 ifstream in(argv[1]);gc::Graph G;if(!(in>>G.n>>G.t)||G.n<1||G.n>8||G.t<1||G.t>G.n)throw runtime_error("supported: 1<=n<=8, 1<=t<=n");
 G.rows.assign(G.n,0);vector<int>cd(G.n);for(int i=0;i<G.n;i++){string r;if(!(in>>r)||r.size()!=size_t(G.n))throw runtime_error("invalid row length");for(int j=0;j<G.n;j++){if(r[j]!='0'&&r[j]!='1')throw runtime_error("binary rows required");if(r[j]=='1'){G.rows[i]|=1u<<j;cd[j]++;}}if(__builtin_popcount(G.rows[i])!=G.t)throw runtime_error("row degree mismatch");}for(int d:cd)if(d!=G.t)throw runtime_error("column degree mismatch");string extra;if(in>>extra)throw runtime_error("unexpected trailing data");
 auto P=gc::computeProfile(G);gc::Witness w;bool yes=gc::solveG(m,k,P,&w);cout<<(yes?"YES":"NO")<<" m="<<m<<" n="<<G.n<<" k="<<k<<" t="<<G.t<<" edge=abs(u-v) profiles="<<P.el.size()<<'\n';
 if(yes){gc::Labeling L;if(!gc::buildLabeling(G,w,L))throw runtime_error("reconstruction failed");array<long long,3>v,e;if(!gc::verifyLabeling(G,m,k,L,&v,&e))throw runtime_error("verification failed");int i=0;for(auto*z:{&L.A,&L.B,&L.C,&L.D}){cout<<"ABCD"[i++]<<":";for(int c:*z)cout<<c;cout<<'\n';}cout<<"V:";for(auto a:v)cout<<' '<<a;cout<<"\nE:";for(auto a:e)cout<<' '<<a;cout<<"\nVERIFIED\n";}
 return 0;}catch(exception&e){cerr<<e.what()<<'\n';return 2;}}
