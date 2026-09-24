#define FAMILY_LIB
#include "family3.cpp"
// Theorem 15/16 check with the exact region bounds and only q in {1, 2^{v2(n)}}:
//  R_F : m>=2n^2+3, 2k>=m+2n^2+11n+9   -> F_q (q in {1,2^a}) applies unless  n odd, m even, N≡E≡0 (mod 3)
//  mirror symmetric.
static bool famQ12(int m,int n,int k){ int a=0; while(((n>>a)&1)==0) a++; int q2=1<<a;
  return famF(1,m,n,k,nullptr) || famF(q2,m,n,k,nullptr); }
static bool excl(long long m,long long n,long long k){ long long N=m+2*n+k,E=n*(m+k+1); return n%2==1 && m%2==0 && N%3==0 && E%3==0; }
int main(){ long long tot=0,bad=0;
  for(int n=2;n<=60;n++){ long long A=2LL*n*n+3, C=2LL*n*n+11*n+9;
    for(long long m=A;m<=A+40;m++) for(long long k=(m+C+1)/2; k<=(m+C+1)/2+80; k++){ tot++;
      bool f=famQ12(m,n,k); bool ex=excl(m,n,k); if(f==ex){ bad++; if(bad<5) printf("n=%d m=%lld k=%lld f=%d excl=%d\n",n,m,k,f,ex);} }
    // also far k
    for(long long m=A;m<=A+12;m++) for(long long k=50*m;k<=50*m+12;k++){ tot++; bool f=famQ12(m,n,k); bool ex=excl(m,n,k); if(f==ex){bad++; if(bad<5)printf("far n=%d m=%lld k=%lld\n",n,m,k);} } }
  printf("tested %lld  mismatches %lld\n",tot,bad); }
