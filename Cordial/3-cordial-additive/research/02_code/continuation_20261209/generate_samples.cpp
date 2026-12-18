#include <algorithm>
#include <fstream>
#include <iostream>
#include <numeric>
#include <random>
#include <set>
#include <string>
#include <vector>
using namespace std;
int main(int argc,char**argv){if(argc!=2)return 2;ofstream out(argv[1]);if(!out)return 2;mt19937_64 rng(20261209);int count=0;
 auto add=[&](int n,int t){vector<string>M(n,string(n,'0'));vector<int>p(n);iota(p.begin(),p.end(),0);shuffle(p.begin(),p.end(),rng);for(int i=0;i<n;i++)for(int j=0;j<t;j++)M[i][p[(i+j)%n]]='1';for(int z=0;z<20*n*t;z++){int a=rng()%n,b=rng()%n,c=rng()%n,d=rng()%n;if(a!=b&&c!=d&&M[a][c]=='1'&&M[b][d]=='1'&&M[a][d]=='0'&&M[b][c]=='0'){M[a][c]=M[b][d]='0';M[a][d]=M[b][c]='1';}}for(int i=0;i<n;i++)out<<M[i]<<(i+1==n?'\n':' ');count++;};
 for(int n=11;n<=40;n++)for(int t=3;t<=n-3;t++)for(int sample=0;sample<2;sample++)add(n,t);
 for(int n:{51,60,75,90,120}){set<int>degrees{3,4,5,6,n/2,n-6,n-5,n-4,n-3};for(int t:degrees)for(int sample=0;sample<2;sample++)add(n,t);}
 cout<<"samples="<<count<<" seed=20261209 nonuniform_degree_preserving_switch_samples\n";return 0;
}
