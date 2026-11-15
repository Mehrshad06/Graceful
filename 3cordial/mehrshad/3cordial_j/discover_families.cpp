#include <array>
#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;using V=array<long long,3>;using P=array<int,9>;
V add(V a,V b){for(int i=0;i<3;i++)a[i]+=b[i];return a;}V neg(V a){for(auto&x:a)x=-x;return a;}V conv(V a,V b){V c{};for(int i=0;i<3;i++)for(int j=0;j<3;j++)c[(i+j)%3]+=a[i]*b[j];return c;}bool bal(V a){return *max_element(a.begin(),a.end())-*min_element(a.begin(),a.end())<=1;}vector<V> small(int r){vector<V>v;for(int i=0;i<8;i++){V a{(i&1)!=0,(i&2)!=0,(i&4)!=0};if(a[0]+a[1]+a[2]==r)v.push_back(a);}return v;}
vector<V> comps(int n){vector<V> out;for(int a=0;a<=n;a++)for(int b=0;b<=n-a;b++)out.push_back({a,b,n-a-b});return out;}
void pv(V a){cout<<a[0]<<','<<a[1]<<','<<a[2];}
int main(){for(int family=0;family<4;family++){cout<<"FAMILY "<<family<<" (0=full,1=complement_matching,2=degree_two)\n";int good=0;for(int r=0;r<3;r++)for(int s=0;s<3;s++)for(int l=0;l<3;l++){bool ok=false;for(auto a:(family>=2?comps(r==0?3:r):small(r))){for(auto d:(family>=2?comps(l==0?3:l):small(l))){int lim=family>=2?18:81;for(int z=0;z<lim;z++){V b{},c{},h{};P Q{};int bi=(z%9)/3,ci=z%3;if(family>=2){if(s){int eps=s==1?1:-1;b[bi]=eps;c[ci]=eps;if(family==2)h[(bi+ci)%3]=(s==1&&z>=9)?2:-eps;else h[(bi+ci)%3]=s==1?(z>=9?-1:2):0;}}else{int i=z/9,j=z%9;if(s>0)Q[i]++;if(s>1)Q[j]++;for(int u=0;u<3;u++)for(int v=0;v<3;v++){b[u]+=Q[3*u+v];c[v]+=Q[3*u+v];h[(u+v)%3]+=Q[3*u+v];}h=family==0?conv(b,c):add(conv(b,c),neg(h));}V v=add(add(a,b),add(c,d)),e=add(add(conv(a,b),h),conv(c,d));if(!bal(v)||!bal(e))continue;cout<<r<<' '<<s<<' '<<l<<" | ";pv(a);cout<<" | ";pv(d);cout<<" | ";if(family>=2)cout<<bi<<','<<ci<<','<<(s==1&&z>=9?1:0);else for(int i=0;i<9;i++)cout<<Q[i]<<(i==8?' ':(i%3==2?';':','));cout<<" | ";pv(v);cout<<" | ";pv(e);cout<<'\n';ok=true;break;}if(ok)break;}if(ok)break;}if(ok)good++;else cout<<"MISSING "<<r<<' '<<s<<' '<<l<<'\n';}cout<<"found="<<good<<"/27\n";}}



