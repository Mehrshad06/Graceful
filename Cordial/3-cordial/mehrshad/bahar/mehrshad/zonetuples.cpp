// Zone analysis for a fixed odd n (n ≡ 3,5 mod 6): far-parity class (m even, k odd, N≡E≡0 mod 3).
// Unique target: v_i=N/3, e_i=E/3, delta=Delta=0, K1=n(2n-1)/3.  Parity forces r odd.
// For every core tuple (q,r,mu,b,c,X) with r odd, the conditions of Theorem 1 are LINEAR in
// (m,k,p,a) (s = N/3-p-q-r, d = -a-b-c).  We collect the tuples that are feasible for some point of the
// zone with m >= MLO (real LP via Fourier-Motzkin), and print them.
#include "solver.h"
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
int main(int argc,char**argv){
    int n=atoi(argv[1]); long long MLO=argc>2?atoll(argv[2]):1000000; long long CLO=argc>3?atoll(argv[3]):-1000000; long long CHI=argc>4?atoll(argv[4]):1000000000;
    // zone region (as reals): k >= 2m + CLO,  k <= 2m + CHI*... we use k - 2m in [CLO, CHI] and m >= MLO
    auto core=buildCore(n); long long K1x3=(long long)n*(2*n-1);   // 3*K1
    int cnt=0; map<pair<int,int>,int> qr;
    for(const auto& ce:core){ int q=ce.q,r=ce.r,mu=ce.mu,b=ce.b,c=ce.c; if(r%2==0) continue;
        for(int X:ce.Xs){
            // all *6: v1 = (m+2n+k)/3 -> 6v1 = 2m+2k+4n ; e1 = E/3 ; K1 = n(2n-1)/3
            Aff one=A(6,0,0,0,0), m6=A(0,6,0,0,0), k6=A(0,0,6,0,0), p6=A(0,0,0,6,0), a6=A(0,0,0,0,6);
            Aff v1=A(4*n,2,2,0,0);
            Aff s=v1-(I)(q+r)*one-p6;
            // (R4) equivalent: 2(pq+rs+mu) = K1 + q(m+1-n) + r(k+1-n)
            Aff lhs=(I)2*((I)q*p6+(I)r*s+(I)mu*one);
            Aff rhs=A(2*K1x3,0,0,0,0)+(I)q*(m6+(I)(1-n)*one)+(I)r*(k6+(I)(1-n)*one);
            Aff eq1=lhs-rhs;
            // (R5): a(b-c) - c(b+c) + X + pq + rs + mu = 0   (d = -a-b-c)
            Aff eq2=(I)(b-c)*a6+(I)(-c*(b+c))*one+(I)X*one+(I)q*p6+(I)r*s+(I)mu*one;
            vector<Row> rows{ge(eq1),ge((I)-1*eq1),ge(eq2),ge((I)-1*eq2),ge(p6),ge(m6-p6),ge(s),ge(k6-s),ge(m6-p6-a6),ge(m6-p6+a6)};
            Aff d=(I)(-b-c)*one-a6, ks=k6-s; rows.push_back(ge(ks-d)); rows.push_back(ge(ks+d));
            rows.push_back(ge(m6-(I)MLO*one)); rows.push_back(ge(k6-(I)2*m6-(I)CLO*one)); rows.push_back(ge((I)CHI*one+(I)2*m6-k6));
            if(feasible(rows)){ cnt++; qr[{q,r}]++; if(cnt<=400) printf("q=%d r=%d mu=%d b=%d c=%d X=%d\n",q,r,mu,b,c,X); }
        } }
    printf("n=%d: active tuples (m>=%lld, %lld<=k-2m<=%lld): %d ; by (q,r):",n,MLO,CLO,CHI,cnt); for(auto&[k,v]:qr) printf(" (%d,%d):%d",k.first,k.second,v); printf("\n");
}
