#define FAMILY_LIB
#include "family3.cpp"
// Middle region test for all n<=NMAX: m,k large and comparable.  Compare
//   "F_q or mirror applies"  vs  "not in global parity family (Thm 3)".
static bool parityFam(long long m,long long n,long long k){ if(n%2==0||m%2||k%2) return false;
  if(n%6==3) return (m+k)%6==0; if(n%6==5) return (m+k)%6==2; return false; }
int main(int argc,char**argv){ int NMAX=atoi(argv[1]); long long bad=0,tot=0;
  for(int n=1;n<=NMAX;n++){ int base=4*n*n+60; int badn=0;
    for(int a=0;a<24;a++)for(int b=0;b<24;b++){ int m=base+a, k=base+b+ (a%3)*7; tot++;
      bool f=famAll(m,n,k,nullptr,nullptr,nullptr); bool pf=parityFam(m,n,k);
      if(f==pf){ bad++; badn++; if(badn<=3) printf("n=%d m=%d k=%d family=%d parityFam=%d\n",n,m,k,f,pf);} } }
  printf("tested %lld, mismatches %lld\n",tot,bad); }
