#include <iostream>
#include <algorithm>
#include <vector>
#include <string>
#include <stdexcept>
using namespace std;
using V=vector<int>;
struct Seed{int r,s,type,U;V b,z;};
struct Pattern{int h,q;V b,z;};
#include "constants.hpp"
struct Core {
 V b,z;
 void add(int x,int y){b.push_back(x);z.push_back(y);}
};
const Seed& getseed(int r,int s,int type){
 for(auto &a:seeds)if(a.r==r&&a.s==s&&a.type==type)return a;
 throw logic_error("missing seed");
}
// Apply t copies of the same eight-cycle insertion, then optionally a terminal block.
Core grow(const Seed& f,int t,int squares,bool terminal){
 int c=f.b.size(),u=f.U,a=f.type;
 if(a==0)return {f.b,f.z};
 auto& block=patterns[a-1];
 int q=block.q,extra=terminal?18:2*squares;
 Core out;
 int n=c+24*t,U=u+q*t;
 for(int i=0;i<squares;i++){
  int v=U+4*i;
  out.add(2*i,v);out.add(2*i+1,v+4*squares);
  out.add(n+2*squares+2*i,v+n);out.add(n+2*squares+2*i+1,v+n+4*squares);
 }
 // A pre-existing entry stays on the same side of the cut at every repeat.
 auto emit=[&](int x,int z,int k,int threshold){
  int H=threshold+(((z-threshold+8*(c+24*(k+1)))%(4*a)>=(a==1?1:4))?c+24*k:0);
  int shift=12*(t-k)+extra;
  out.add(x+shift,z+(z>=H?4*shift:0));
 };
 for(int i=0;i<c;i++)emit(f.b[i],f.z[i],0,u);
 for(int j=0;j<t;j++){
  int size=c+24*j,cut=u+q*j;
  for(int i=0;i<24;i++){
   int d=block.b[i]>=12;
   emit(block.b[i]+d*size,block.z[i]+cut+d*size,j+1,cut+q);
  }
 }
 if(terminal){
  auto &last=patterns[2];
  for(int i=0;i<36;i++){
   int d=last.b[i]>=18;
   out.add(last.b[i]+d*n,last.z[i]+U+d*n);
  }
 }
 return out;
}
Core makecore(int r,int s){
 int n=2*r+3*s;
 if(!s){
  Core p;for(int i=0;i<r;i++){p.add(i,2*i);p.add(i+r,2*i+2*r);}return p;
 }
 if(s==1){
  int u=r/2,e=r%2;Core p;
  for(int i=0;i<u;i++){
   int j=e+2*i,h=2*u+2+2*e+2*i,v=4*e+4*i,w=v+4*u+4;
   p.add(j,v);p.add(j+1,w);p.add(h,v+1);p.add(h+1,w+1);
  }
  if(e){
   p.add(2*u+1,4*u+4);p.add(4*u+4,8*u+8);
   p.add(0,0);p.add(2*u+2,4*u+5);p.add(2*u+3,1);
  }else{p.add(2*u,4*u);p.add(4*u+2,4*u+1);p.add(2*u+1,8*u+4);}
  return p;
 }
 if(s%2){
  int base=3+(s-3)%8;
  return grow(getseed(r%2,base,1),(s-base)/8,r/2,false);
 }
 if(s==2 && (r==1||r==3))return grow(getseed(r,s,0),0,0,false);
 if(s==4&&!r)return grow(getseed(0,4,0),0,0,false);
 if(n%4==2){
  int base=s==2?2:(s%4==0?4+(s-4)%8:6+(s-6)%8);
  int a=s==2?2:r%2;
  return grow(getseed(a,base,1),(s-base)/8,(r-a)/2,false);
 }
 if(r==1 && s%4==2){
  if(s==10)return grow(getseed(1,10,0),0,0,false);
  bool end=s%8==2;
  return grow(getseed(1,6,2),(s-6-(end?12:0))/8,0,end);
 }
 int h=n/2,l=2;
 if(s==2){
  h=n;while(h%4==0)h/=2;
  if(h==2)h=8;
  if(h==6)h=12;
  l=n/h;
 }
 Core p,tail;
 if(l<2)throw logic_error("invalid split");
 for(int j=0;j<l;j++){
  int g=s==2?(j?0:2):(j?2*(s/4):s-2*(s/4));
  int a=(h-3*g)/2;
  auto part=makecore(a,g);
  for(int i=0;i<h;i++)(i<2*a?p:tail).add(l*part.b[i]+j,l*part.z[i]+2*j);
 }
 p.b.insert(p.b.end(),tail.b.begin(),tail.b.end());p.z.insert(p.z.end(),tail.z.begin(),tail.z.end());
 return p;
}

struct Graph{V a,b,c,d;};
Graph build(int r,int g,int m,int k){
 if(r<0||g<0||(r==0&&g<=2)||m<1||k<1||max({r,g,m,k})>1000000||(2LL*r+3*g)*(m+k+2)>50000000)throw invalid_argument("bounds");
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
  for(int s=0;s<=200;s++)for(int r=0;r<=60;r++){
   if(!r&&s<=2)continue;
   for(int m=s%2?3:1;m<=8;m++)test(r,s,m,m+1);
   test(r,s,19,6);test(r,s,4,21);
  }
  for(int s:{9999,10000,10001,10002,10003,10004,10005,10006})for(int r:{0,1,2,3,501})test(r,s,5,6);
  cout<<"PASS "<<count<<" graphs\n";return 0;
 }
 if(argc!=5)throw invalid_argument("label r s m k");
 int r=stoi(argv[1]),s=stoi(argv[2]),m=stoi(argv[3]),k=stoi(argv[4]);
 auto t=build(r,s,m,k);verify(t,r,s,m,k);
 for(auto p:{&t.a,&t.b,&t.c,&t.d}){for(int x:*p)cout<<x<<" ";cout<<"\n";}
 return 0;
}catch(const exception& e){cerr<<e.what()<<"\n";return 1;}

