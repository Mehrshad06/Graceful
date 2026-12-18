#include <algorithm>
#include <array>
#include <cstdint>
#include <iostream>
#include <numeric>
#include <utility>
#include <vector>
using namespace std;
int main(){
 uint64_t checked=0,certified=0;
 for(int n=4;n<=6;n++){
  vector<pair<int,int>> pairs;
  for(int j=1;j<n;j++)for(int i=0;i<j;i++)pairs.emplace_back(i,j);
  vector<vector<int>> assignments;
  vector<int> labels;
  for(int c=0;c<3;c++)for(int j=0;j<(n+2-c)/3;j++)labels.push_back(c);
  do{assignments.push_back(labels);}while(next_permutation(labels.begin(),labels.end()));
  for(unsigned bits=0;bits<(1u<<pairs.size());bits++){
   vector<pair<int,int>> edges;vector<int> degree(n);
   for(int k=0;k<int(pairs.size());k++)if(bits>>k&1){
    auto [u,v]=pairs[k];edges.push_back({u,v});degree[u]++;degree[v]++;
   }
   int64_t m=edges.size(),adjacent=0;
   for(int d:degree)adjacent+=d*(d-1)/2;
   int64_t disjoint=m*(m-1)/2-adjacent;
   int64_t denominator=int64_t(n)*(n-1)*(n-2)*(n-3);
   int64_t adjacentNumerator=(n%3==0?-n:1-n)*int64_t(n-2)*(n-3);
   int64_t disjointNumerator=n%3==0?2LL*n*(n-3):(n%3==1?2LL*(n-1)*(n-4):2LL*(n-2)*(n-3));
   int64_t numerator=m*denominator+2*adjacent*adjacentNumerator+2*disjoint*disjointNumerator;
   int64_t totalNorm=0;bool hasWitness=false;
   for(auto& f:assignments){
    array<int,3> e{};for(auto [u,v]:edges)e[(f[u]+f[v])%3]++;
    int norm=e[0]*e[0]+e[1]*e[1]+e[2]*e[2]-e[0]*e[1]-e[1]*e[2]-e[2]*e[0];
    totalNorm+=norm;
    if(*max_element(e.begin(),e.end())-*min_element(e.begin(),e.end())<=1)hasWitness=true;
   }
   if(totalNorm*denominator!=numerator*int64_t(assignments.size()))return 2;
   if(numerator<(m%3==0?3:4)*denominator){if(!hasWitness)return 3;certified++;}
   checked++;
  }
 }
 cout<<"Exact moment identity verified on "<<checked<<" labeled graphs; inequality certified "<<certified<<"."<<endl;
}
