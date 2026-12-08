// General form of the row tails (Theorem 23):  for s=(m+k) mod 3, pi=(n-m-1) mod 2,
//   K1-set(s) = { [n(2n-1+ev) - ee]/3 : allowed (ev,ee) for N≡s+2n, E≡n(s+1) (mod 3) }
//   J(K,pi)   = min{ K/q : 1<=q<=n, q|K, K/q ≡ pi (mod 2) }   (0 if K=0 -> q=0 allowed)
//   T(s,pi)   = min_{K in K1-set(s)} J(K,pi) - n + 1      (INF if all J infinite)
// Claim: row m (m>=n) has a NOT-3-cordial tail in the class (s,pi)  <=>  m < T(s,pi).
// Checks the claim against the exact tail criterion (Theorem 21) for m in [n, MM], and prints thresholds.
#include "solver.h"
#include <thread>
#include <atomic>
const long long INF=(long long)4e18;
static vector<pair<long long,long long>> eps(long long r){ // residue of T mod 3 -> allowed eps = 3*x1 - T for balanced middle comps
    if(r==0) return {{0,0}}; if(r==1) return {{-1,0},{2,0}}; return {{-2,0},{1,0}}; }
static long long J(long long K,int n,int pi){ if(K==0) return 0; long long best=INF; for(int q=1;q<=n;q++) if(K%q==0){ long long j=K/q; if(((j-pi)%2+2)%2==0) best=min(best,j);} return best; }
static bool tailExact(int m,int n,long long k){   // Theorem 21 (copied from tailform.cpp)
    long long N=m+2LL*n+k, E=(long long)n*(m+k+1);
    for(auto [v1,dl]:balancedTargets(N)) for(auto [e1,De]:balancedTargets(E)){ long long K1=(long long)n*v1-e1;
        for(int q=0;q<=n;q++){ if(q==0){ if(K1!=0) continue; } else if(K1%q) continue;
            for(int p=0;p<=m;p++){ if((long long)q*(2*p+n-m-1)!=K1) continue; int L=n-q;
                for(int b=-(n-q);b<=n-q;b+=2) for(int c=-n;c<=n;c+=2) for(int g=c-q;g<=c+q;g+=2){ if(abs(g)>L) continue; int lo=abs(b+g)-L, hi=L-abs(b-g);
                    for(int X=lo;X<=hi;X+=4){ long long rhs=De-X-(long long)p*q+(long long)c*(b+c-dl);
                        if(b!=c){ if(rhs%(b-c)) continue; long long a=rhs/(b-c); if(llabs(a)<=m-p&&((a-(m-p))%2==0)) return true; } else if(rhs==0) return true; } } } } }
    return false; }
int main(int argc,char**argv){ int n1=atoi(argv[1]),n2=atoi(argv[2]); const char* html=argc>3?argv[3]:nullptr; FILE* f=html?fopen(html,"w"):nullptr;
  if(f) fprintf(f,"<table class=\"t\"><tr><th>n</th><th dir=ltr>T(0,0)</th><th dir=ltr>T(0,1)</th><th dir=ltr>T(1,0)</th><th dir=ltr>T(1,1)</th><th dir=ltr>T(2,0)</th><th dir=ltr>T(2,1)</th><th>بررسی (m از n تا …)</th></tr>\n");
  for(int n=n1;n<=n2;n++){ long long T[3][2];
    for(int s=0;s<3;s++){ long long rN=((s+2*n)%3+3)%3, rE=((long long)n*(s+1))%3;
      vector<long long> Ks; for(auto [ev,_]:eps(rN)) for(auto [ee,__]:eps(rE)){ long long num=(long long)n*(2*n-1+ev)-ee; if(num%3) continue; Ks.push_back(num/3); }
      for(int pi=0;pi<2;pi++){ long long mn=INF; for(long long K:Ks) mn=min(mn,J(K,n,pi)); T[s][pi]= mn>=INF?INF: mn-n+1; } }
    // verify against exact tails for m in [n, MM]
    int MM=(2*n*n+n+2)/3+2*n+10; atomic<long long> mism(0),tested(0); atomic<int> nx(n); vector<thread> th;
    for(int w=0;w<28;w++) th.emplace_back([&]{ for(;;){ int m=nx++; if(m>MM) break; for(int t=0;t<3;t++){ long long k=6000000+t; int s=(int)((m+k)%3), pi=((n-m-1)%2+2)%2;
        bool predNO = m < T[s][pi]; bool exNO=!tailExact(m,n,k); tested++; if(predNO!=exNO){ mism++; } } } });
    for(auto&x:th)x.join();
    auto S=[&](long long v){ return v>=INF?string("∞"):to_string(v); };
    printf("n=%2d  T(s,pi): ",n); for(int s=0;s<3;s++) for(int pi=0;pi<2;pi++) printf("%s ",S(T[s][pi]).c_str()); printf("  | checked m in [%d,%d]: %lld cases, mismatches %lld\n",n,MM,(long long)tested,(long long)mism); fflush(stdout);
    if(f){ fprintf(f,"<tr><td>%d</td>",n); for(int s=0;s<3;s++) for(int pi=0;pi<2;pi++) fprintf(f,"<td>%s</td>",S(T[s][pi]).c_str()); fprintf(f,"<td dir=ltr>[%d, %d]: %s</td></tr>\n",n,MM,mism?"MISMATCH":"✓"); }
  }
  if(f){ fprintf(f,"</table>\n"); fclose(f); } }
