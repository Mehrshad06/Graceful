// gthm10 n1 n2 samples : check the large-graph theorem (G10) against the exact solver, for a
// circulant core of every degree t.  min(m,k) >= M(n) = 2n^2+11n+9.
#include "gcore.h"
using namespace gc;
int main(int argc,char**argv){ int n1=atoi(argv[1]),n2=atoi(argv[2]),S=atoi(argv[3]); mt19937 rng(12345);
 for(int n=max(3,n1);n<=n2;n++) for(int t=1;t<=n;t++){
   vector<int> Sx; for(int i=0;i<t;i++) Sx.push_back(i); Graph G=circulant(n,Sx); auto P=computeProfile(G);
   long long M=2LL*n*n+11*n+9; int pb=badParity(n,t);
   int cnt[6]={0}; int bad=0, fbad=0;
   for(int it=0;it<S;it++){
     long long m=M+rng()%(3*M), k=M+rng()%(3*M); if(it%4==0) k=2*m-(rng()%60); if(it%4==1) k=m+(long long)(rng()%40)-20; if(k<M) k=M;
     bool y=solveG(m,k,P);
     char pred='Y';
     if(classZ(m,k,n,t)&&pb>=0){ int tA=(m+t-n)&1, tD=(k+t-n)&1; bool Ab=(tA==pb), Db=(tD==pb);
        long long Kr_m=6*m*n+2*m+6LL*n*n+7*n+3LL*n*t+6, Kr_k=6*k*n+2*k+6LL*n*n+7*n+3LL*n*t+6;
        if(Ab&&Db) pred=(pb==0)?'P':'2';
        else if(Ab){ if(2*m>=k+M) pred='Y'; else if(k>=Kr_m) pred='N'; else pred='1'; }
        else if(Db){ if(2*k>=m+M) pred='Y'; else if(m>=Kr_k) pred='N'; else pred='1'; }
     }
     if(pred=='Y'){ cnt[0]++; if(!y) {bad++; printf("  MISMATCH predicted YES but NO: n=%d t=%d m=%lld k=%lld\n",n,t,m,k);} 
        FSol f=tryF(m,k,n,t,false); if(!f.ok) f=tryF(m,k,n,t,true); if(!f.ok){fbad++;} else { Labeling L=labelF(f,n); if(!verifyLabeling(G,m,k,L)) {fbad++; printf("  F-VERIFY FAIL n=%d t=%d m=%lld k=%lld\n",n,t,m,k);} } }
     else if(pred=='P'||pred=='N'){ cnt[1]++; if(y){bad++; printf("  MISMATCH predicted NO but YES: n=%d t=%d m=%lld k=%lld\n",n,t,m,k);} }
     else if(pred=='1'){ cnt[2]++; cnt[4]+=y; } else { cnt[3]++; cnt[5]+=y; }
   }
   printf("n=%2d t=%2d pi*=%2d : predYES=%d predNO=%d zone1=%d(yes %d) zone2=%d(yes %d)  mismatches=%d Ffail=%d\n",n,t,pb,cnt[0],cnt[1],cnt[2],cnt[4],cnt[3],cnt[5],bad,fbad); fflush(stdout);
 } }
