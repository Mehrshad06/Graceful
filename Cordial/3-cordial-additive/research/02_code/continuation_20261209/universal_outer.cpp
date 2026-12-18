// New analytic sufficient family for EVERY regular bipartite core.
// Labels B=0, C=1; outer label counts solve both balancing equations explicitly.
#include <algorithm>
#include <array>
#include <fstream>
#include <iostream>
#include <numeric>
#include <random>
#include <stdexcept>
#include <string>
#include <vector>
using namespace std;using V=array<long long,3>;
int mod3(long long x){return (x%3+3)%3;}
struct Labels{string A,B,C,D;V v{},e{};};
string layer(V c){string s;for(int i=0;i<3;i++){if(c[i]<0)throw runtime_error("negative count");s.append(c[i],char('0'+i));}return s;}
Labels construct(int n,int t,int m,int k){
 if(n<1||t<1||t>n||m<max(t,n-t)||k<max(t,n-t)||(m+k+t)%3)throw runtime_error("outside sufficient theorem hypotheses");
 int N=m+2*n+k;V v{N/3,N/3,N/3};int rem=N%3;
 if(!rem){if(mod3(m-t))throw runtime_error("equal vertex counts require m=t mod 3");}
 else if(rem==1)v[mod3(m-t+2)]++;
 else{v[0]++;v[1]++;v[2]++;v[mod3(t-m+2)]--;}
 V a{m+t-n+v[0]-v[2],m-t+v[1]-v[0],m+n+v[2]-v[1]};
 V d{k-t+v[0]-v[1],k+t-n+v[1]-v[2],k+n+v[2]-v[0]};
 for(int i=0;i<3;i++){if(a[i]%3||d[i]%3||a[i]<0||d[i]<0)throw runtime_error("theorem arithmetic failed");a[i]/=3;d[i]/=3;}
 return {layer(a),string(n,'0'),string(n,'1'),layer(d),v,{1LL*n*(m+k+t)/3,1LL*n*(m+k+t)/3,1LL*n*(m+k+t)/3}};
}
bool direct(const vector<string>&M,Labels z){V v{},e{};for(auto s:{z.A,z.B,z.C,z.D})for(char c:s)v[c-'0']++;
 for(char a:z.A)for(char b:z.B)e[(a+b-2*'0')%3]++;
 for(int i=0;i<int(M.size());i++)for(int j=0;j<int(M.size());j++)if(M[i][j]=='1')e[(z.B[i]+z.C[j]-2*'0')%3]++;
 for(char c:z.C)for(char d:z.D)e[(c+d-2*'0')%3]++;
 return v==z.v&&e==z.e&&*max_element(v.begin(),v.end())-*min_element(v.begin(),v.end())<=1&&e[0]==e[1]&&e[1]==e[2];
}
vector<string>graph(int n,int t,mt19937_64&rng){vector<string>M(n,string(n,'0'));vector<int>p(n);iota(p.begin(),p.end(),0);shuffle(p.begin(),p.end(),rng);for(int i=0;i<n;i++)for(int a=0;a<t;a++)M[i][p[(i+a)%n]]='1';for(int z=0;z<10*n*t;z++){int a=rng()%n,b=rng()%n,c=rng()%n,d=rng()%n;if(a!=b&&c!=d&&M[a][c]=='1'&&M[b][d]=='1'&&M[a][d]=='0'&&M[b][c]=='0'){M[a][c]=M[b][d]='0';M[a][d]=M[b][c]='1';}}return M;}
int main(int argc,char**argv){try{
 if(argc==3&&string(argv[1])=="--test"){int hi=stoi(argv[2]);mt19937_64 rng(20261209);long long checked=0;
  for(int n=1;n<=hi;n++)for(int t=1;t<=n;t++){auto M=graph(n,t,rng);int threshold=max(t,n-t);for(int m=threshold;m<=threshold+8;m++)for(int k=threshold;k<=threshold+8;k++)if((m+k+t)%3==0&&((m+k+2*n)%3!=0||mod3(m-t)==0)){auto z=construct(n,t,m,k);if(!direct(M,z))throw runtime_error("direct validation failed");checked++;}}
  cout<<"PASS universal outer theorem direct_graph_walks="<<checked<<" n_max="<<hi<<" seed=20261209\n";return 0;
 }
 if(argc==6&&string(argv[1])=="--show"){int n=stoi(argv[2]),t=stoi(argv[3]),m=stoi(argv[4]),k=stoi(argv[5]);auto z=construct(n,t,m,k);cout<<"VALID_FOR_EVERY_CORE n="<<n<<" t="<<t<<" m="<<m<<" k="<<k<<"\nA="<<z.A<<"\nB="<<z.B<<"\nC="<<z.C<<"\nD="<<z.D<<"\nV="<<z.v[0]<<','<<z.v[1]<<','<<z.v[2]<<" E="<<z.e[0]<<','<<z.e[1]<<','<<z.e[2]<<'\n';return 0;}
 throw runtime_error("universal_outer --test nmax | --show n t m k");
}catch(exception&e){cerr<<e.what()<<'\n';return 2;}}
