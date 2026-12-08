// Explore a possible stronger lemma. Every profile multiset here is realizable
// by a t-regular simple bipartite graph with q vertices of each B color.
#include <algorithm>
#include <array>
#include <iostream>
#include <vector>
using namespace std;using V=array<int,3>;
int main(int argc,char**argv){int n=argc>1?stoi(argv[1]):9;if(n%3||n<3||n>12)return 2;int q=n/3;vector<int>c;for(int i=0;i<3;i++)for(int j=0;j<q;j++)c.push_back(i);vector<vector<int>>colors;do{colors.push_back(c);}while(next_permutation(c.begin(),c.end()));for(int t=1;t<=n;t++){vector<V>types;for(int a=0;a<=q;a++)for(int b=0;b<=q;b++){int d=t-a-b;if(0<=d&&d<=q)types.push_back({a,b,d});}vector<V>chosen;long long cases=0,fail=0;auto rec=[&](auto&&self,int used,int first,V sums)->void{if(used==n){if(sums!=V{q*t,q*t,q*t})return;cases++;bool ok=false;for(auto&col:colors){V e{};for(int j=0;j<n;j++)for(int i=0;i<3;i++)e[(i+col[j])%3]+=chosen[j][i];if(e==V{q*t,q*t,q*t}){ok=true;break;}}if(!ok){fail++;if(fail==1){cout<<"COUNTERPROFILE n="<<n<<" t="<<t<<":";for(auto p:chosen)cout<<" ("<<p[0]<<','<<p[1]<<','<<p[2]<<')';cout<<'\n';}}return;}for(int i=first;i<(int)types.size();i++){auto p=types[i];V ns{sums[0]+p[0],sums[1]+p[1],sums[2]+p[2]};bool ok=true;for(int j=0;j<3;j++)if(ns[j]>q*t||ns[j]+(n-used-1)*q<q*t)ok=false;if(!ok)continue;chosen.push_back(p);self(self,used+1,i,ns);chosen.pop_back();}};rec(rec,0,0,{0,0,0});cout<<"n="<<n<<" t="<<t<<" feasible_multisets="<<cases<<" fixed_B_failures="<<fail<<endl;}}
