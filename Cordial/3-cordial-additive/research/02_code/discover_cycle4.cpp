#include <iostream>
#include <array>
using namespace std;int main(){for(int a=0;a<81;a++)for(int d=0;d<81;d++){int x=a,y=d;array<int,4>b{},c{};array<int,3>bc{},cc{},e{};for(int i=0;i<4;i++){b[i]=x%3;x/=3;c[i]=y%3;y/=3;bc[b[i]]++;cc[c[i]]++;}if(bc!=array<int,3>{2,1,1}||cc!=bc)continue;for(int i=0;i<4;i++){e[(b[i]+c[i])%3]++;e[(b[i]+c[(i+1)%4])%3]++;}if(e==array<int,3>{4,2,2}){for(int v:b)cout<<v;cout<<' ';for(int v:c)cout<<v;cout<<'\n';return 0;}}}
