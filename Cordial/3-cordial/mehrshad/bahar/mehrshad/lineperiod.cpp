// For n and a zone line k = 2m + c (m even, zone class), using the active tuples (valid for m >= m0),
// compute the exact eventual period P of the YES/NO pattern in m, and the NO residues.
// works() = Theorem 19 test for one tuple.
#include <bits/stdc++.h>
using namespace std;
int n; long long K1;
struct T{ long long q,r,mu,b,c,X; };
static bool works(const T& t,long long m,long long k){
    long long q=t.q,r=t.r,mu=t.mu,b=t.b,c=t.c,X=t.X; long long N=m+2LL*n+k; if(N%3) return false; long long v1=N/3;
    long long S2=K1+q*(m+1-n)+r*(k+1-n); if(S2&1) return false; long long S=S2/2;
    long long pn=3*K1+3*q*(m+1-n)+r*(k-2*m-7*n+3)+6*r*(q+r)-6*mu, pd=6*(q-r); if(pn%pd) return false; long long p=pn/pd;
    long long an=c*(b+c)-X-S, ad=b-c; if(an%ad) return false; long long a=an/ad;
    long long s=v1-p-q-r, d=-a-b-c;
    if(p<0||p>m||s<0||s>k) return false; if(llabs(a)>m-p||((a-(m-p))&1)) return false; if(llabs(d)>k-s||((d-(k-s))&1)) return false;
    return true; }
int main(int argc,char**argv){
    n=atoi(argv[1]); long long c0=atoll(argv[2]); K1=(long long)n*(2*n-1)/3;
    char fn[80]; snprintf(fn,80,"results/zone_tuples_n%d.txt",n); ifstream in(fn); string line; long long m0=0;
    getline(in,line); { size_t p=line.find("m0="); m0=atoll(line.c_str()+p+3); } getline(in,line); getline(in,line);
    vector<T> ts; T t; while(in>>t.q>>t.r>>t.mu>>t.b>>t.c>>t.X) ts.push_back(t);
    // zone points on this line: m even, k=2m+c0 odd (c0 odd), N=3m+2n+c0 ≡ 0 mod 3 and E≡0 handled by class
    auto status=[&](long long m){ long long k=2*m+c0; for(auto&x:ts) if(works(x,m,k)) return 1; return 0; };
    // candidate period: lcm of 6(q-r) and 2|b-c| over tuples, times 6
    long long L=6; for(auto&x:ts){ L=lcm(L,6*(x.q-x.r)); L=lcm(L,2*llabs(x.b-x.c)); if(L>100000000LL){ printf("L too big\n"); return 0; } }
    long long start=m0+(12-m0%12)%12; // align
    // the valid m on the line: m even and 3m+2n+c0 ≡ 0 mod 3  -> 2n+c0 ≡ 0 mod 3 required
    if(((2LL*n+c0)%3+3)%3!=0){ printf("line not in zone class\n"); return 0; }
    // find minimal period dividing L (over even m) by checking 2 full periods
    vector<int> st; for(long long m=start;m<start+2*L;m+=2) st.push_back(status(m));
    long long P=L; for(long long d=2; d<=L; d+=2) if(L%d==0){ bool ok=true; long long sh=d/2; for(size_t i=0;i+sh<st.size();i++) if(st[i]!=st[i+sh]){ok=false;break;} if(ok){P=d;break;} }
    long long noc=0; vector<long long> res; for(long long m=start;m<start+P;m+=2) if(!status(m)){ noc++; if(res.size()<40) res.push_back(m%P); }
    printf("n=%d line k=2m%+lld: valid for m>=m0=%lld; candidate L=%lld; exact period P=%lld; NO residues (m even, mod P): %lld of %lld",n,c0,m0,L,P,noc,P/2);
    sort(res.begin(),res.end()); printf("  e.g.:"); for(auto r:res) printf(" %lld",r); printf("\n");
}
