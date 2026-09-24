// Exact explicit description of the middle zone for a fixed n ≡ 3,5 (mod 6).
// Zone class: m even, k odd, N≡E≡0 (mod 3); lines k-2m >= CLO (CLO = lowest zone line).
// For a core tuple T=(q,r,mu,b,c,X) (r odd, q!=r, b!=c) Theorem 1 gives, with v1=N/3, K1=n(2n-1)/3:
//   S = [K1 + q(m+1-n) + r(k+1-n)]/2                      (= pq+rs+mu, from R3+R4)
//   p = [3K1 + 3q(m+1-n) + r(k-2m-7n+3) + 6r(q+r) - 6mu] / (6(q-r))
//   a = [c(b+c) - X - S]/(b-c),   s = N/3 - p - q - r,   d = -a-b-c
//   T works at (m,k)  <=>  S,p,a integers, a≡m-p, d≡k-s (mod 2), 0<=p<=m, 0<=s<=k, |a|<=m-p, |d|<=k-s.
// Steps: (1) active tuples = feasible (real LP) for arbitrarily large m;  (2) m0 = 1 + max m over which a
// non-active tuple is feasible;  (3) verify: for m0<=m<=MV, zone points, "some active tuple works" == solver.
// Output: table (HTML) of active tuples up to the symmetry (b,c,X)->(-b,-c,X) [0<->2 swap].
#include "solver.h"
#include <thread>
#include <atomic>
typedef __int128 I;
static I gcdI(I a,I b){ if(a<0)a=-a; if(b<0)b=-b; while(b){I t=a%b;a=b;b=t;} return a; }
struct Row { I c[5]; };
static void norm(Row& r){ I g=0; for(int i=0;i<5;i++) g=gcdI(g,r.c[i]); if(g>1) for(int i=0;i<5;i++) r.c[i]/=g; }
static bool feasible(vector<Row> rows){
    for(int v=4; v>=1; v--){ vector<Row> pos,neg,nr;
        for(auto&r:rows){ if(r.c[v]>0) pos.push_back(r); else if(r.c[v]<0) neg.push_back(r); else nr.push_back(r); }
        for(auto&P:pos)for(auto&N:neg){ Row R; I a=P.c[v], b=-N.c[v]; for(int i=0;i<5;i++) R.c[i]=P.c[i]*b+N.c[i]*a; R.c[v]=0; norm(R);
            bool triv=true; for(int i=1;i<5;i++) if(R.c[i]) triv=false; if(triv){ if(R.c[0]<0) return false; continue; } nr.push_back(R); }
        sort(nr.begin(),nr.end(),[](const Row&x,const Row&y){ for(int i=0;i<5;i++) if(x.c[i]!=y.c[i]) return x.c[i]<y.c[i]; return false; });
        nr.erase(unique(nr.begin(),nr.end(),[](const Row&x,const Row&y){ for(int i=0;i<5;i++) if(x.c[i]!=y.c[i]) return false; return true; }),nr.end());
        rows=nr; }
    for(auto&r:rows) if(r.c[0]<0) return false; return true; }
struct Aff { I c[5]; };
static Aff A(I c0,I cm,I ck,I cp,I ca){ return Aff{{c0,cm,ck,cp,ca}}; }
static Aff operator+(Aff x,Aff y){ for(int i=0;i<5;i++) x.c[i]+=y.c[i]; return x; }
static Aff operator-(Aff x,Aff y){ for(int i=0;i<5;i++) x.c[i]-=y.c[i]; return x; }
static Aff operator*(I s,Aff x){ for(int i=0;i<5;i++) x.c[i]*=s; return x; }
static Row ge(Aff x){ Row r; for(int i=0;i<5;i++) r.c[i]=x.c[i]; norm(r); return r; }
int n; long long K1x3;
struct T { int q,r,mu,b,c,X; };
static vector<Row> rowsFor(const T& t,long long mlo,long long clo,long long mhi){
    int q=t.q,r=t.r,mu=t.mu,b=t.b,c=t.c,X=t.X;
    Aff one=A(6,0,0,0,0), m6=A(0,6,0,0,0), k6=A(0,0,6,0,0), p6=A(0,0,0,6,0), a6=A(0,0,0,0,6);
    Aff v1=A(4*n,2,2,0,0), s=v1-(I)(q+r)*one-p6;
    Aff eq1=(I)2*((I)q*p6+(I)r*s+(I)mu*one) - (A(2*K1x3,0,0,0,0)+(I)q*(m6+(I)(1-n)*one)+(I)r*(k6+(I)(1-n)*one));
    Aff eq2=(I)(b-c)*a6+(I)(-c*(b+c))*one+(I)X*one+(I)q*p6+(I)r*s+(I)mu*one;
    vector<Row> rows{ge(eq1),ge((I)-1*eq1),ge(eq2),ge((I)-1*eq2),ge(p6),ge(m6-p6),ge(s),ge(k6-s),ge(m6-p6-a6),ge(m6-p6+a6)};
    Aff d=(I)(-b-c)*one-a6, ks=k6-s; rows.push_back(ge(ks-d)); rows.push_back(ge(ks+d));
    rows.push_back(ge(m6-(I)mlo*one)); rows.push_back(ge(k6-(I)2*m6-(I)clo*one));
    if(mhi>0) rows.push_back(ge((I)mhi*one-m6));
    return rows; }
// exact test of tuple t at integer point (m,k)
static bool works(const T& t,long long m,long long k){
    long long q=t.q,r=t.r,mu=t.mu,b=t.b,c=t.c,X=t.X; long long N=m+2LL*n+k; if(N%3) return false; long long v1=N/3, K1=K1x3/3;
    long long S2=K1+q*(m+1-n)+r*(k+1-n); if(S2&1) return false; long long S=S2/2;
    long long pn=3*K1+3*q*(m+1-n)+r*(k-2*m-7*n+3)+6*r*(q+r)-6*mu, pd=6*(q-r); if(pd==0||pn%pd) return false; long long p=pn/pd;
    long long an=c*(b+c)-X-S, ad=b-c; if(ad==0||an%ad) return false; long long a=an/ad;
    long long s=v1-p-q-r, d=-a-b-c;
    if(p<0||p>m||s<0||s>k) return false; if(llabs(a)>m-p||((a-(m-p))&1)) return false; if(llabs(d)>k-s||((d-(k-s))&1)) return false;
    // also the pq+rs+mu must equal S (consistency) -- automatically true by construction
    return true; }
int main(int argc,char**argv){
    n=atoi(argv[1]); long long CLO=atoll(argv[2]); long long MV=argc>3?atoll(argv[3]):400; const char* html=argc>4?argv[4]:nullptr;
    K1x3=(long long)n*(2*n-1);
    auto core=buildCore(n); vector<T> all; for(auto&ce:core){ if(ce.r%2==0) continue; for(int X:ce.Xs) all.push_back({ce.q,ce.r,ce.mu,ce.b,ce.c,X}); }
    vector<T> act; long long m0=1;
    for(auto&t:all){
        if(feasible(rowsFor(t,1000000000LL,CLO,0))){ act.push_back(t); continue; }
        if(!feasible(rowsFor(t,1,CLO,0))) continue;
        // bounded: binary search max m
        long long lo=1,hi=1000000000LL; while(lo<hi){ long long mid=(lo+hi+1)/2; if(feasible(rowsFor(t,mid,CLO,0))) lo=mid; else hi=mid-1; }
        m0=max(m0,lo+1); }
    // q==r or b==c tuples among active must not exist (formulas assume them)
    int bad=0; for(auto&t:act) if(t.q==t.r||t.b==t.c) bad++;
    printf("n=%d CLO=%lld: active tuples=%zu (degenerate=%d), m0=%lld\n",n,CLO,act.size(),bad,m0); fflush(stdout);
    { char fn[80]; snprintf(fn,80,"results/zone_tuples_n%d.txt",n); FILE* g=fopen(fn,"w");
      fprintf(g,"Active tuples for the middle zone, n=%d (zone class: m even, k odd, N=E=0 mod 3; k-2m>=%lld). Valid for m>=m0=%lld.\n",n,CLO,m0);
      fprintf(g,"A zone point (m,k) with m>=m0 is 3-cordial iff at least one tuple below works (Theorem 19 formulas).\nq r mu b c X\n");
      for(auto&t:act) fprintf(g,"%d %d %d %d %d %d\n",t.q,t.r,t.mu,t.b,t.c,t.X); fclose(g); }
    // verification against the exact solver on the zone for m0<=m<=MV (m even, k odd, N≡E≡0), k-2m>=CLO, k<=3.5m+200
    atomic<long long> tested(0),mism(0),yes(0); atomic<long long> nx(m0); vector<thread> th;
    auto core2=core;
    for(int w=0;w<28;w++) th.emplace_back([&]{ for(;;){ long long m=nx++; if(m>MV) break; if(m%2) continue;
        for(long long k=2*m+CLO;k<=(long long)(0.6*n*m)+400;k++){ if(k%2==0) continue; long long N=m+2LL*n+k,E=(long long)n*(m+k+1); if(N%3||E%3) continue;
            bool f=false; for(auto&t:act) if(works(t,m,k)){f=true;break;}
            bool ex=solveAla((int)m,n,(int)k,core2,nullptr); tested++; if(ex) yes++; if(f!=ex){ mism++; if(mism<5) printf("MISMATCH m=%lld k=%lld formula=%d exact=%d\n",m,k,f,ex);} } } });
    for(auto&x:th)x.join();
    printf("verification m in [%lld,%lld]: tested=%lld yes=%lld mismatches=%lld\n",m0,MV,(long long)tested,(long long)yes,(long long)mism);
    if(html){ FILE* f=fopen(html,"w");
        fprintf(f,"<table class=\"t\"><tr><th>#</th><th>q</th><th>r</th><th>μ</th><th>b</th><th>c</th><th>X</th></tr>\n"); int i=0;
        for(auto&t:act){ if(t.b<0||(t.b==0&&t.c<0)) continue; // representative of the pair (b,c)~(-b,-c)
            fprintf(f,"<tr><td>%d</td><td>%d</td><td>%d</td><td>%d</td><td>%d</td><td>%d</td><td>%d</td></tr>\n",++i,t.q,t.r,t.mu,t.b,t.c,t.X); }
        fprintf(f,"</table>\n"); fclose(f); }
}
