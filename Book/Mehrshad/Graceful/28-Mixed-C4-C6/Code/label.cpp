#include <iostream>
#include <algorithm>
#include <vector>
#include <string>
#include <stdexcept>
using namespace std;
using V=vector<int>;
struct Seed{int r,g;V key,b,z;};
#include "seeds.hpp"
struct Core{
 V b,z;
 void square(int x,int y,int v,int w){b.push_back(x);b.push_back(y);z.push_back(v);z.push_back(w);}
};
Core makecore(int r,int g){
 int n=2*r+3*g;
 Core p;
 if(!g){
  for(int i=0;i<r;i++)p.square(i,i+r,2*i,2*i+2*r);
  return p;
 }
 for(const auto& f:seeds){
  if(f.g!=g||f.r>r)continue;
  int t=r-f.r,c=f.b.size();
  if(f.key.empty()&&t)continue;
  if(f.key.size()==1){
   if(t%2)continue;
   int u=t/2,v=f.key[0];
   for(int i=0;i<u;i++){
    int j=v+4*i;
    p.square(2*i,2*i+1,j,j+4*u);
    p.square(2*u+c+2*i,2*u+c+2*i+1,j+c,j+c+4*u);
   }
   for(int x:f.b)p.b.push_back(x+2*u);
   for(int z:f.z)p.z.push_back(z+8*u*(z>=v+((z-v)%4!=0)*c));
  }else if(f.key.size()==4){
   int a=f.key[0],d=f.key[1],v=f.key[2],w=f.key[3];
   for(int i=0;i<t;i++)p.square(a+i,d+t+i,v+2*i,w+2*t+2*i);
   for(int x:f.b)p.b.push_back(x+t*((x>=a)+(x>=d)));
   for(int z:f.z)p.z.push_back(z+2*t*((z>=v)+(z>=w)));
  }else return {f.b,f.z};
  return p;
 }
 // Decompose into equal even orders with enough capacity for C6.
 int h=0;
 if(g==2){
  h=n;
  while(h%4==0)h/=2;
  if(h==2)h=8;
  if(h==6)h=12;
 }else if(g<=26&&g%2==0){
  h=n/2;
 }else if(g%2==0){
  for(int v=8;v<=78;v+=2)
   if(n%v==0&&g<=(n/v)*2*(v/6)){h=v;break;}
 }
 if(!h||h>=n||n%h)throw invalid_argument("outside theorem");
 int l=n/h,left=g,capacity=min(26,2*(h/6));
 if(g>2 && g<=26)capacity=2*((g+3)/4);
 Core tail;
 for(int j=0;j<l;j++){
  int s=min(left,capacity),a=(h-3*s)/2;
  left-=s;Core base=makecore(a,s);
  for(int i=0;i<h;i++){
   Core& part=i<2*a?p:tail;
   part.b.push_back(l*base.b[i]+j);
   part.z.push_back(l*base.z[i]+2*j);
  }
 }
 p.b.insert(p.b.end(),tail.b.begin(),tail.b.end());p.z.insert(p.z.end(),tail.z.begin(),tail.z.end());
 return p;
}
struct Graph{V a,b,c,d;};
Graph build(int r,int g,int m,int k){
 if(r<0||g<2||(r==0&&g==2)||m<1||k<1||max({r,g,m,k})>1000000||(2LL*r+3*g)*(m+k+2)>50000000)throw invalid_argument("bounds");
 int n=2*r+3*g;
 auto ok=[&](int a,int d){return d%2==0&&(n%2==0||(d>=4&&a>=d-1));};
 if(!ok(m,k)){
  if(!ok(k,m))throw invalid_argument("outside theorem");
  auto t=build(r,g,k,m);return {t.d,t.c,t.b,t.a};
 }
 auto p=makecore(r,g);Graph graph{{},move(p.b),move(p.z),{}};
 auto &[a,b,c,d]=graph;
 int s=k/4,L=4*n*s,x=(n+3)/2,y=x-1;
 for(int i=0;i<m;i++)a.push_back(n*(k+3+i));
 if(n%2==0){
  for(int &v:c)v+=k*n+n/2+1;
  for(int i=0;i<k;i++)d.push_back(k*n+n/2-i%2-2*n*(i/2));
 }else if(k%4){
  for(int &v:c)v+=L+x;
  for(int j=1;j<=s;j++)for(int z:{-3,-1})d.push_back(4*n*j+x+z);
  for(int j=1;j<=s+1;j++)for(int z:{-2,0})d.push_back(L+4*n*j+x+z);
 }else{
  for(int &v:b)v=n-1-v;
  for(int &v:c)v=L+y+2*n-2-v;
  for(int j=0;j<=2*s-2;j++){d.push_back(4*n+y-1+2*n*j);d.push_back(L+y+2*n+2*n*j);}
  d.push_back(2*L+y-1);d.push_back(2*L+y+1);
 }
 return graph;
}
void verify(const Graph& t,int r,int g,int m,int k){
 int n=2*r+3*g,q=n*(m+k+2);auto &[a,b,c,d]=t;
 if(int(a.size())!=m||int(b.size())!=n||int(c.size())!=n||int(d.size())!=k)throw logic_error("size");
 vector<bool> seen(q+1);
 auto mark=[&](int v){if(v<0||v>q||seen[v])throw logic_error("duplicate or bounds");seen[v]=true;};
 for(auto p:{&a,&b,&c,&d})for(int x:*p)mark(x);
 fill(seen.begin(),seen.end(),false);mark(0);
 for(int x:a)for(int y:b)mark(abs(x-y));
 for(int x:c)for(int y:d)mark(abs(x-y));
 for(int i=0;i<2*r;i++){mark(abs(b[i]-c[i]));mark(abs(b[i]-c[i^1]));}
 for(int h=2*r;h<n;h+=3)for(int i=h;i<h+3;i++)for(int j=h;j<h+3;j++)if(i!=j)mark(abs(b[i]-c[j]));
 if(find(seen.begin(),seen.end(),false)!=seen.end())throw logic_error("gap");
}
int main(int argc,char**argv)try{
 if(argc==2&&string(argv[1])=="--test"){
  int count=0;
  auto test=[&](int r,int s,int m,int k){verify(build(r,s,m,k),r,s,m,k);count++;};
  for(int s=2;s<=26;s++)for(int r=1;r<=300;r++){
   for(int m=3;m<=12;m++)test(r,s,m,m+1);
   if(s%2==0){test(r,s,1,2);test(r,s,2,3);}
   test(r,s,19,6);test(r,s,4,21);
  }
  for(int h=1;h<=50;h++)for(int s=2;s<=4*h;s+=2)test(6*h-3*s/2,s,2,3);
  for(int s=2;s<=26;s++)test(10001,s,5,6);
  for(int h=8;h<=78;h+=2)for(int l=2;l<=60;l++){
   int s=2*(h/6)*l;
   test((h*l-3*s)/2,s,1,2);
   test((h*l-3*s)/2+3,s-2,8,7);
  }
  for(int s=3;s<=26;s++)test(0,s,3,4);
  cout<<"PASS "<<count<<" graphs\n";return 0;
 }
 if(argc!=5)throw invalid_argument("label r s m k");
 int r=stoi(argv[1]),s=stoi(argv[2]),m=stoi(argv[3]),k=stoi(argv[4]);
 auto t=build(r,s,m,k);verify(t,r,s,m,k);
 for(auto p:{&t.a,&t.b,&t.c,&t.d}){for(int x:*p)cout<<x<<" ";cout<<"\n";}
 return 0;
}catch(const exception& e){cerr<<e.what()<<"\n";return 1;}

