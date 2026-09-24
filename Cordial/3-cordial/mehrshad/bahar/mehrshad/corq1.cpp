#define FAMILY_LIB
#include "family3.cpp"
// Corollary check: if m>=2n^2+3, 2k>=m+2n^2-6n+15, 2k>=m-6n^2+20n+1 and some balanced target has
// K1 ≡ m+1-n (mod 2), then F_1 applies.  Also verify the stated closed form of the parity condition:
//   no such target  <=>  E≡0 (mod 3) and [ (N≡0 (mod 3) and (nN-E)/3 ≢ m+1-n)  or (N≢0, n even, E/3 ≢ m+1 (mod 2)) ]
static bool parityOK(int m,int n,int k){ long long N=m+2LL*n+k,E=(long long)n*(m+k+1);
  for(auto [v1,dl]:balancedTargets(N))for(auto [e1,De]:balancedTargets(E)){ long long K1=(long long)n*v1-e1; if(((K1-(m+1-n))%2+2)%2==0) return true;} return false; }
static bool closedForm(int m,int n,int k){ long long N=m+2LL*n+k,E=(long long)n*(m+k+1);
  bool bad = (E%3==0) && ( (N%3==0 && ((((n*N-E)/3)-(m+1-n))%2+2)%2!=0) || (N%3!=0 && n%2==0 && (((E/3)-(m+1))%2+2)%2!=0) );
  return !bad; }
int main(){ long long tested=0,fail=0,cfbad=0;
  for(int n=2;n<=24;n++){ int M0=2*n*n+3;
    for(int m=M0;m<=M0+40;m++) for(int k=1;k<=3*m+50;k++){
      if(parityOK(m,n,k)!=closedForm(m,n,k)) cfbad++;
      if(2*k<m+2*n*n-6*n+15 || 2*k<m-6*n*n+20*n+1) continue; if(!parityOK(m,n,k)) continue;
      tested++; if(!famF(1,m,n,k,nullptr)){ fail++; if(fail<5) printf("fail n=%d m=%d k=%d\n",n,m,k);} } }
  printf("tested=%lld  F1-failures=%lld  closed-form-parity mismatches=%lld\n",tested,fail,cfbad); }
