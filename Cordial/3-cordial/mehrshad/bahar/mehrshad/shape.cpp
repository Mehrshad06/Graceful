// Reads NO lines (m<=k), removes the parity family, reports geometry per n.
#include <bits/stdc++.h>
using namespace std;
bool parityFam(int m,int n,int k){ if(m%2||k%2||n%2==0)return false;
  if(n%6==3) return (m+k)%6==0; if(n%6==5) return (m+k)%6==2; return false;}
int main(int argc,char**argv){
  map<int,vector<array<int,2>>> rest; map<int,int> par; string line;
  int MK=atoi(argv[1]);
  while(getline(cin,line)){int m,n,k; if(sscanf(line.c_str(),"NO m=%d n=%d k=%d",&m,&n,&k)!=3)continue;
    if(parityFam(m,n,k))par[n]++; else rest[n].push_back({m,k});}
  for(int n=1;n<=40;n++){ if(!rest.count(n)&&!par.count(n))continue;
    // check parity family completeness: every parity-family member in range should be NO
    int expect=0; for(int m=1;m<=MK;m++)for(int k=m;k<=MK;k++)if(parityFam(m,n,k))expect++;
    auto&v=rest[n]; double minr=1e9; int minkm=1e9, maxm=0; array<int,2> arg{0,0};
    for(auto&x:v){ if(x[1]-2*x[0]<minkm){minkm=x[1]-2*x[0];arg=x;} maxm=max(maxm,x[0]);}
    printf("n=%2d parityNO=%4d (expected %4d)  other=%4d  min(k-2m)=%4d at (m=%d,k=%d)  max m=%d\n",
      n,par[n],expect,(int)v.size(),v.empty()?0:minkm,arg[0],arg[1],maxm);
  }
}
