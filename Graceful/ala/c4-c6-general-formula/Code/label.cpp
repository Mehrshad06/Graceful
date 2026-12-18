#include <iostream>
#include <vector>
#include <algorithm>
#include <stdexcept>
#include <string>
using namespace std;
using V=vector<int>;
struct Graph{ V a,b,c,d; };
Graph build(int r,int m,int k){
 if(r<1||m<1||k<1||r>1000000||m>1000000||k>1000000||(2LL*r+3)*(m+k+2)>50000000)throw invalid_argument("positive inputs <= 1e6, q <= 5e7 required");
 if(k%2||k<4||m<k-1){
  if(m%2||m<4||k<m-1)throw invalid_argument("outside theorem");
  auto g=build(r,k,m);
  return {g.d,g.c,g.b,g.a}; // C6 is K3,3 minus the diagonal
 }
 int u=r/2,e=r%2,n=2*r+3,s=k/4,L=4*n*s,x=(n+3)/2,y=x-1;
 Graph g;auto &[a,b,c,d]=g;
 auto block=[&](V p,V z){b.insert(b.end(),p.begin(),p.end());c.insert(c.end(),z.begin(),z.end());};
 for(int i=0;i<u;i++){
  int j=e+2*i,h=2*u+2+2*e+2*i,v=4*e+4*i,w=v+4*u+4;
  block({j,j+1},{v,w});block({h,h+1},{v+1,w+1});
 }
 if(e){
  block({2*u+1,4*u+4},{4*u+4,8*u+8});
  block({0,2*u+2,2*u+3},{0,4*u+5,1});
 }else block({2*u,4*u+2,2*u+1},{4*u,4*u+1,8*u+4});
 for(int i=0;i<m;i++)a.push_back(n*(k+3+i));
 if(k%4){
  for(int &v:c)v+=L+x;
  for(int j=1;j<=s;j++)for(int z:{-3,-1})d.push_back(4*n*j+x+z);
  for(int j=1;j<=s+1;j++)for(int z:{-2,0})d.push_back(L+4*n*j+x+z);
 }else{
  for(int &v:b)v=n-1-v;
  for(int &v:c)v=L+y+2*n-2-v;
  for(int j=0;j<=2*s-2;j++){d.push_back(4*n+y-1+2*n*j);d.push_back(L+y+2*n+2*n*j);}
  d.push_back(2*L+y-1);d.push_back(2*L+y+1);
 }
 return g;
}
void check(const Graph&g,int r,int m,int k){
 auto &[a,b,c,d]=g;int n=2*r+3,q=n*(m+k+2);
 if(int(a.size())!=m||int(b.size())!=n||int(c.size())!=n||int(d.size())!=k)throw logic_error("sizes");
 vector<bool> seen(q+1);
 auto mark=[&](int v){if(v<0||v>q||seen[v])throw logic_error("collision or range");seen[v]=true;};
 for(auto p:{&a,&b,&c,&d})for(int v:*p)mark(v);
 fill(seen.begin(),seen.end(),false);mark(0);
 for(int v:a)for(int w:b)mark(abs(v-w));
 for(int v:c)for(int w:d)mark(abs(v-w));
 for(int i=0;i<2*r;i++){mark(abs(b[i]-c[i]));mark(abs(b[i]-c[i^1]));}
 for(int i=n-3;i<n;i++)for(int j=n-3;j<n;j++)if(i!=j)mark(abs(b[i]-c[j]));
 if(find(seen.begin(),seen.end(),false)!=seen.end())throw logic_error("gap");
}
int main(int argc,char**argv)try{
 if(argc==2&&string(argv[1])=="--test"){
  int count=0;
  for(int r=1;r<=500;r++)for(int k=4;k<=40;k+=2)for(int m:{k-1,k+1,k+6})for(int rev:{0,1}){
   int a=rev?k:m,d=rev?m:k;check(build(r,a,d),r,a,d);count++;
  }
  for(int r:{9999,10000})for(int m:{3,4,5,6}){check(build(r,m,m+1),r,m,m+1);count++;}
  cout<<"PASS "<<count<<" graphs\n";return 0;
 }
 if(argc!=4)throw invalid_argument("usage: label r m k | --test");
 int r=stoi(argv[1]),m=stoi(argv[2]),k=stoi(argv[3]);auto g=build(r,m,k);check(g,r,m,k);
 for(auto p:{&g.a,&g.b,&g.c,&g.d}){for(int v:*p)cout<<v<<" ";cout<<"\n";}
 return 0;
}catch(const exception&e){cerr<<e.what()<<"\n";return 1;}
