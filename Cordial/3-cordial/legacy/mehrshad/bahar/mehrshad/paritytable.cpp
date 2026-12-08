// Verify: "every balanced target has e1 !≡ v1 (mod 2)"  <=>  N≡E≡0 (mod 3) and N !≡ E (mod 2),
// and the explicit congruences for the global-parity and far-parity families.
#include "solver.h"
static bool blocked(long long N,long long E){ for(auto [v1,dl]:balancedTargets(N))for(auto [e1,De]:balancedTargets(E)) if(((e1-v1)%2+2)%2==0) return false; return true; }
int main(){ long long bad=0,cnt=0;
  for(int n=1;n<=60;n++)for(int m=1;m<=60;m++)for(int k=1;k<=60;k++){ long long N=m+2*n+k,E=(long long)n*(m+k+1);
    bool b=blocked(N,E), f=(N%3==0&&E%3==0&&(N-E)%2!=0); if(b!=f)bad++; cnt++;
    if(n%2==1&&m%2==0){ // global (k even) and far (k odd) families
      bool formula = (n%6==3 && (m+k)%3==0) || (n%6==5 && (m+k)%3==2);
      if(b!=formula) bad++; } }
  printf("checked %lld triples, disagreements: %lld\n",cnt,bad); }
