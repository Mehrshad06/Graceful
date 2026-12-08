// Exact rational relaxation proof; GMP integers prevent overflow.
#include "arithmetic.hpp"
#include "exact_integer.hpp"

int n=3;vector<CoreEntry>core;static I gcdI(I a,I b){ if(a<0)a=-a; if(b<0)b=-b; while(b){I t=a%b;a=b;b=t;} return a; }
struct Row { I c[5]; };
static void norm(Row& r){ I g=0; for(int i=0;i<5;i++) g=gcdI(g,r.c[i]); if(g>1) for(int i=0;i<5;i++) r.c[i]/=g; }
static bool feasible(vector<Row> rows){
    for(int v=4; v>=1; v--){ vector<Row> pos,neg,nr;
        for(auto&r:rows){ if(r.c[v]>0) pos.push_back(r); else if(r.c[v]<0) neg.push_back(r); else nr.push_back(r); }
        for(auto&P:pos)for(auto&N:neg){ Row R; I a=P.c[v], b=-N.c[v]; for(int i=0;i<5;i++) R.c[i]=P.c[i]*b+N.c[i]*a; R.c[v]=0; norm(R);
            bool triv=true; for(int i=1;i<5;i++) if(R.c[i]) triv=false; if(triv){ if(R.c[0]<0) return false; continue; } nr.push_back(R); }
        sort(nr.begin(),nr.end(),[](const Row&x,const Row&y){ for(int i=0;i<5;i++) if(x.c[i]!=y.c[i]) return x.c[i]<y.c[i]; return false; });
        nr.erase(unique(nr.begin(),nr.end(),[](const Row&x,const Row&y){ for(int i=0;i<5;i++) if(x.c[i]!=y.c[i]) return false; return true; }),nr.end());
        rows=nr; if(rows.size()>20000) return true; }
    for(auto&r:rows) if(r.c[0]<0) return false; return true; }
struct Aff { I c[5]; };
static Aff A(I c0,I cm,I ck,I cp,I ca){ return Aff{{c0,cm,ck,cp,ca}}; }
static Aff operator+(Aff x,Aff y){ for(int i=0;i<5;i++) x.c[i]+=y.c[i]; return x; }
static Aff operator-(Aff x,Aff y){ for(int i=0;i<5;i++) x.c[i]-=y.c[i]; return x; }
static Aff operator*(I s,Aff x){ for(int i=0;i<5;i++) x.c[i]*=s; return x; }
static Row ge(Aff x){ Row r; for(int i=0;i<5;i++) r.c[i]=x.c[i]; norm(r); return r; }
// NO-proof for { m≡M0, k≡K0 (mod 6), m>=mlo, k>=2m+cc }  (cc very negative = whole class)
static bool stripNO(int M0,int K0,int mlo,long long cc,int slope=2){
    int mr=M0; while(mr<max(1,mlo)) mr+=6; long long kr=K0; while(kr<(long long)slope*mr+cc||kr<1) kr+=6;
    long long N=mr+2LL*n+kr, E=(long long)n*(mr+kr+1);
    auto VT=balancedTargets(N), ET=balancedTargets(E);
    for(const auto& ce:core){ int q=ce.q,r=ce.r,mu=ce.mu,b=ce.b,c=ce.c;
     for(auto [v1r,dl]:VT) for(auto [e1r,De]:ET){ long long ev=3LL*v1r-N, ee=3LL*e1r-E;
        long long W0=v1r-q-r; long long num0=(long long)n*W0+(long long)(mr+1)*q+(long long)(kr+1)*r-2LL*mu-e1r; if(num0&1) continue;
        for(int X:ce.Xs){
            Aff one=A(6,0,0,0,0), m6=A(0,6,0,0,0), k6=A(0,0,6,0,0), p6=A(0,0,0,6,0), a6=A(0,0,0,0,6);
            Aff v1=A(2*(2*n+ev),2,2,0,0), W=v1-(I)(q+r)*one, e1=A(2*(n+ee),2*n,2*n,0,0), s=W-p6;
            Aff eq1=(I)n*(p6+s)+(I)q*(m6+one)+(I)r*(k6+one)-(I)2*((I)q*p6+(I)r*s+(I)mu*one)-e1;
            int sg=dl-b-c; Aff eq2=(I)(b-c)*a6+(I)(c*sg)*one+(I)X*one+(I)q*p6+(I)r*s+(I)mu*one-(I)De*one;
            vector<Row> rows{ge(eq1),ge((I)-1*eq1),ge(eq2),ge((I)-1*eq2),ge(p6),ge(m6-p6),ge(s),ge(k6-s),ge(m6-p6-a6),ge(m6-p6+a6)};
            Aff d=(I)sg*one-a6, ks=k6-s; rows.push_back(ge(ks-d)); rows.push_back(ge(ks+d));
            rows.push_back(ge(m6-(I)mlo*one)); rows.push_back(ge(k6-(I)slope*m6-(I)cc*one));
            if(feasible(rows)) return false; } } }
    return true;
}



