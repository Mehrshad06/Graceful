// For given n: for each m, list NO k's (m<=k<=MK), excluding parity family, compressed:
// sporadic values, then "k≡r(3) for all k>=K" tail if present.
#include <bits/stdc++.h>
using namespace std;
bool parityFam(int m,int n,int k){ if(m%2||k%2||n%2==0)return false;
  if(n%6==3) return (m+k)%6==0; if(n%6==5) return (m+k)%6==2; return false;}
int main(int argc,char**argv){
  int N0=atoi(argv[1]),MK=atoi(argv[2]); map<int,set<int>> no; string line;
  while(getline(cin,line)){int m,n,k; if(sscanf(line.c_str(),"NO m=%d n=%d k=%d",&m,&n,&k)!=3||n!=N0)continue;
    if(!parityFam(m,n,k))no[m].insert(k);}
  for(auto&[m,S]:no){
    // find tail: largest K such that for all k in [K,MK] with k≡t mod 3 -> NO, and other residues YES
    int best=-1,bt=-1;
    for(int t=0;t<3;t++){int K=MK+1; for(int k=MK;k>=m;k--){ if(k%3!=t)continue; if(S.count(k))K=k; else break;}
      if(K<=MK-30 && (best<0||K<best)){best=K;bt=t;}}
    printf("m=%3d:",m); for(int k:S){ if(best>=0&&k>=best&&k%3==bt)continue; printf(" %d",k);} 
    if(best>=0)printf("  | tail: all k>=%d, k≡%d (mod 3)",best,bt); printf("\n");
  }
}
