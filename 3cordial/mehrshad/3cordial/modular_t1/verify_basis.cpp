#include <array>
#include <algorithm>
#include <fstream>
#include <sstream>
#include <iostream>
#include <string>
#include <stdexcept>
using namespace std;using ll=long long;using V=array<ll,3>;
int main(int argc,char**argv){try{if(argc!=2)throw runtime_error("Usage: verify_basis.exe basis.tsv");ifstream in(argv[1]);if(!in)throw runtime_error("input");string line;getline(in,line);int ct=0;while(getline(in,line)){if(line.empty())continue;istringstream s(line);string role;ll m,n,k;array<V,4>L{};array<ll,9>P{};if(!(s>>role>>m>>n>>k))throw runtime_error("header");for(auto&v:L)for(ll&x:v)if(!(s>>x)||x<0)throw runtime_error("counts");for(ll&x:P)if(!(s>>x)||x<0)throw runtime_error("P");V Vc{},Ec{},row{},col{};ll sizes[]={m,n,n,k};for(int j=0;j<4;j++){ll sum=0;for(int i=0;i<3;i++){sum+=L[j][i];Vc[i]+=L[j][i];}if(sum!=sizes[j])throw runtime_error("size");}for(int i=0;i<3;i++)for(int j=0;j<3;j++){row[i]+=P[3*i+j];col[j]+=P[3*i+j];Ec[abs(i-j)]+=L[0][i]*L[1][j]+L[2][i]*L[3][j]+P[3*i+j];}if(row!=L[1]||col!=L[2])throw runtime_error("margins");for(auto v:{Vc,Ec})if(*max_element(v.begin(),v.end())-*min_element(v.begin(),v.end())>1)throw runtime_error("balance");if(role=="cone"){ll r=L[2][1],D=L[1][0]-L[1][2]-L[2][0]+L[2][2];if(L[1][1]!=0||r<1||(llabs(D)!=r&&llabs(D)!=3*r))throw runtime_error("cone hypothesis");}else if(role=="row_tail"){if(L[2][1]!=0)throw runtime_error("row lift hypothesis");}else if(role=="n1_base"){if(n!=1||L[1][1]||L[2][1])throw runtime_error("n1 lift");}else throw runtime_error("unknown role");ct++;}cout<<ct<<" compressed basis certificates independently VERIFIED\n";return 0;}catch(exception&e){cerr<<"FAIL "<<e.what()<<'\n';return 1;}}
