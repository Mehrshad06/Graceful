// Reuses the read-only reference solver; see SOURCES_fa.md.
#include "matching_reference.hpp"
int main(int argc,char**argv){try{
 if(argc!=4)throw runtime_error("Usage: matching.exe m n k; exact search, n<=24, m,k<=10000");
 int m=stoi(argv[1]),n=stoi(argv[2]),k=stoi(argv[3]);
 if(m<1||k<1||n<1||n>24||m>10000||k>10000)throw runtime_error("supported bounds: 1<=n<=24, 1<=m,k<=10000; large n may take time");
 auto core=buildCore(n);Witness w;bool yes=solveAla(m,n,k,core,&w);
 cout<<(yes?"YES":"NO")<<" m="<<m<<" n="<<n<<" k="<<k<<" t=1 edge=abs(u-v)\n";
 if(yes){auto L=buildLabeling(w);if(!verifyLabeling(m,n,k,L))throw runtime_error("verification failed");int id=0;for(auto*z:{&L.A,&L.B,&L.C,&L.D}){cout<<"ABCD"[id++]<<":";for(int c:*z)cout<<c;cout<<'\n';}array<long long,3>v{},e{};for(auto*z:{&L.A,&L.B,&L.C,&L.D})for(int c:*z)v[c]++;for(int a:L.A)for(int b:L.B)e[abs(a-b)]++;for(int i=0;i<n;i++)e[abs(L.B[i]-L.C[i])]++;for(int c:L.C)for(int d:L.D)e[abs(c-d)]++;cout<<"V:";for(auto x:v)cout<<' '<<x;cout<<"\nE:";for(auto x:e)cout<<' '<<x;cout<<"\nVERIFIED\n";}
 return 0;}catch(exception&e){cerr<<e.what()<<'\n';return 2;}}
