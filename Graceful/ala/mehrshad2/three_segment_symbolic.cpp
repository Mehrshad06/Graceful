// Symbolic interval-order synthesis. Linear identities are checked exactly.
// Restricted template only; rank-deficient systems are deliberately skipped.
#include <algorithm>
#include <array>
#include <cstdlib>
#include <iostream>
#include <numeric>
#include <set>
#include <vector>
using namespace std;
using F=array<int,4>; // cut1,cut2,n,constant
F add(F a,F b,int scale=1){for(int i=0;i<4;i++)a[i]+=scale*b[i];return a;}
F mul(F a,int s){for(int&i:a)i*=s;return a;}
int eval(F a,int c1,int c2,int n){return a[0]*c1+a[1]*c2+a[2]*n+a[3];}
int main(){
 vector<int> order(9);iota(order.begin(),order.end(),0);
 array<F,9> len={F{2,0,0,0},F{-2,2,0,0},F{0,-2,2,-2},F{1,0,0,0},F{-1,1,0,0},F{0,-1,1,-1},F{0,0,0,1},F{0,0,0,1},F{0,0,0,1}};
 array<F,3> aa={F{0,0,0,1},F{1,0,0,1},F{0,1,0,1}},bb={F{1,0,0,0},F{0,1,0,0},F{0,0,1,-1}};
 set<vector<int>> seen;long long candidates=0,skipped=0;int emitted=0;
 cout<<"[";
 do{
  if(find(order.begin(),order.end(),7)>find(order.begin(),order.end(),6))continue;
  array<F,9> st;F pos={0,0,0,1};for(int t:order){st[t]=pos;pos=add(pos,len[t]);}
  for(int mask=0;mask<8;mask++)for(int eps:{-1,1}){
   candidates++;F d=add(st[6],st[8],eps);
   array<F,4> eq;eq[0]=add(add(st[6],st[7],-1),F{0,0,-1,1});
   for(int t=0;t<3;t++){
    F rhs;
    if(mask&(1<<t))rhs=add(add(st[t],bb[t]),st[t+3],-1); // C>d
    else rhs=add(add(add(st[t],mul(bb[t],2)),aa[t],-1),st[t+3]);
    eq[t+1]=add(d,rhs,-1);
   }
   int p=-1,q=-1,det=0;
   for(int i=0;i<4&&!det;i++)for(int j=i+1;j<4&&!det;j++){
    int dd=eq[i][0]*eq[j][1]-eq[i][1]*eq[j][0];if(dd){p=i;q=j;det=dd;}
   }
   if(!det){skipped++;continue;}
   F x=eq[p],y=eq[q];
   int an=-x[2]*y[1]+x[1]*y[2],ac=-x[3]*y[1]+x[1]*y[3];
   int bn=-x[0]*y[2]+x[2]*y[0],bc=-x[0]*y[3]+x[3]*y[0];
   bool identity=true;for(F e:eq)if(e[0]*an+e[1]*bn+e[2]*det||e[0]*ac+e[1]*bc+e[3]*det)identity=false;
   if(!identity)continue;
   if(det<0){det=-det;an=-an;ac=-ac;bn=-bn;bc=-bc;}
   int g=gcd(gcd(gcd(gcd(det,an),ac),bn),bc);det/=g;an/=g;ac/=g;bn/=g;bc/=g;
   vector<int> valid;
   for(int n=3;n<=100;n++){
    if((an*n+ac)%det||(bn*n+bc)%det)continue;
    int a=(an*n+ac)/det,b=(bn*n+bc)/det;if(a<1||b<=a||b>=n-1)continue;
    int dv=eval(d,a,b,n),c0=eval(st[6],a,b,n);if(dv<n||dv>=4*n||c0<n||c0>=4*n)continue;
    vector<int> C={c0};bool good=true;
    for(int t=0;t<3;t++){
     int l=eval(aa[t],a,b,n),r=eval(bb[t],a,b,n),z=eval(st[t],a,b,n)+2*r;
     for(int j=l;j<=r;j++){int c=z-j;if(c<n||c>=4*n||c==dv||(bool)(c>dv)!=(bool)(mask&(1<<t)))good=false;C.push_back(c);}
    }
    set<int> verts(C.begin(),C.end());if(verts.size()!=C.size())good=false;
    vector<int> dif;for(int j=0;j<n;j++){dif.push_back(abs(C[j]-j));dif.push_back(abs(C[j]-(j+n-1)%n));dif.push_back(abs(C[j]-dv));}
    sort(dif.begin(),dif.end());for(int i=0;i<3*n;i++)if(dif[i]!=i+1)good=false;
    if(good)valid.push_back(n);
   }
   if(valid.size()<5)continue;
   vector<int> key={an,ac,bn,bc,det,mask,eps};key.insert(key.end(),order.begin(),order.end());if(!seen.insert(key).second)continue;
   cout<<(emitted++?",\n":"\n")<<"{\"cut1\":["<<an<<","<<ac<<","<<det<<"],\"cut2\":["<<bn<<","<<bc<<","<<det<<"],\"mask\":"<<mask<<",\"eps\":"<<eps<<",\"order\":[";
   for(int i=0;i<9;i++)cout<<(i?",":"")<<order[i];cout<<"],\"valid_n_through_100\":[";
   for(int i=0;i<(int)valid.size();i++)cout<<(i?",":"")<<valid[i];cout<<"]}";
  }
 }while(next_permutation(order.begin(),order.end()));
 cout<<"\n]\n";cerr<<"systems "<<candidates<<" rank_deficient_skipped "<<skipped<<" families "<<emitted<<"\n";
}
