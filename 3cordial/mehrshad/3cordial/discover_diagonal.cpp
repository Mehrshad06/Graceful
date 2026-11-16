#include <array>
#include <vector>
#include <iostream>
#include <algorithm>
using namespace std; using V=array<long long,3>; using P=array<long long,9>;
struct State{V x,y,z,w,e,v; P p;};
vector<V> comps(int n){vector<V> a;for(int i=0;i<=n;i++)for(int j=0;j<=n-i;j++)a.push_back({i,j,n-i-j});return a;}
V add(V a,V b){for(int i=0;i<3;i++)a[i]+=b[i];return a;}
V form(V a,V b){V e{};for(int i=0;i<3;i++)for(int j=0;j<3;j++)e[abs(i-j)]+=a[i]*b[j];return e;}
vector<State> states(int n,bool base){vector<State> out;P p{};auto cs=comps(n);auto rec=[&](auto&&self,int at,int left)->void{if(at<8){for(int i=0;i<=left;i++){p[at]=i;self(self,at+1,left-i);}return;}p[8]=left;V y{},z{},ce{};for(int i=0;i<3;i++)for(int j=0;j<3;j++){y[i]+=p[3*i+j];z[j]+=p[3*i+j];ce[abs(i-j)]+=p[3*i+j];}for(auto x:cs)for(auto w:cs){V v=add(add(x,y),add(z,w));if(*max_element(v.begin(),v.end())-*min_element(v.begin(),v.end())>(base?1:0))continue;V e=add(form(x,y),form(z,w));if(base)e=add(e,ce);if(*max_element(e.begin(),e.end())-*min_element(e.begin(),e.end())>(base?1:0))continue;out.push_back({x,y,z,w,e,v,p});}};rec(rec,0,n);return out;}
void print(const State&s){for(auto v:{s.x,s.y,s.z,s.w}){for(auto a:v)cout<<a<<' ';cout<<"\n";}for(int i=0;i<9;i++)cout<<s.p[i]<<(i%3==2?'\n':' ');}
int main(){auto base=states(2,true),sl=states(3,false);cerr<<"base "<<base.size()<<" slopes "<<sl.size()<<"\n";for(auto&a:base)for(auto&b:sl){V e=add(add(form(a.x,b.y),form(b.x,a.y)),add(form(a.z,b.w),form(b.z,a.w)));for(int i=0;i<3;i++)for(int j=0;j<3;j++)e[abs(i-j)]+=b.p[3*i+j];if(e[0]==9&&e[1]==9&&e[2]==9){cout<<"BASE\n";print(a);cout<<"SLOPE\n";print(b);return 0;}}return 1;}
