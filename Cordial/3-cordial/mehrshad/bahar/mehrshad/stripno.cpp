// Strip-NO prover.  Proves that NO (m,n,k) in
//     STRIP = { m ≡ M0 (mod 6), k ≡ K0 (mod 6), m >= mlo, k >= 2m + c }
// is 3-equitable.  For every tuple (q,r,mu,b,c,X) of the core and every balanced target pattern
// compatible with the residue class, the equations of the Reduction Theorem are LINEAR in the
// real variables (m,k,p,a).  We (1) evaluate the exact parity condition of the cut equation on the
// class (constant on the class), and (2) show by exact Fourier-Motzkin elimination (rational
// arithmetic) that the linear relaxation has no real solution inside the strip.
// If a tuple survives, it is printed (then the claim is not proved by this method).
#include "solver.h"
typedef __int128 I;
static I gcdI(I a,I b){ if(a<0)a=-a; if(b<0)b=-b; while(b){I t=a%b;a=b;b=t;} return a; }
struct Row { I c[5]; };          // c0 + c1*m + c2*k + c3*p + c4*a  >= 0
static void norm(Row& r){ I g=0; for(int i=0;i<5;i++) g=gcdI(g,r.c[i]); if(g>1) for(int i=0;i<5;i++) r.c[i]/=g; }
// Fourier-Motzkin: returns true if feasible over the reals.
static bool feasible(vector<Row> rows){
    for(int v=4; v>=1; v--){
        vector<Row> pos,neg,zero;
        for(auto&r:rows){ if(r.c[v]>0) pos.push_back(r); else if(r.c[v]<0) neg.push_back(r); else zero.push_back(r); }
        vector<Row> nr=zero;
        for(auto&P:pos)for(auto&N:neg){ Row R; I a=P.c[v], b=-N.c[v]; for(int i=0;i<5;i++) R.c[i]=P.c[i]*b+N.c[i]*a; R.c[v]=0; norm(R);
            bool triv=true; for(int i=1;i<5;i++) if(R.c[i]) triv=false;
            if(triv){ if(R.c[0]<0) return false; continue; } nr.push_back(R); }
        // dedupe
        sort(nr.begin(),nr.end(),[](const Row&x,const Row&y){ for(int i=0;i<5;i++) if(x.c[i]!=y.c[i]) return x.c[i]<y.c[i]; return false; });
        nr.erase(unique(nr.begin(),nr.end(),[](const Row&x,const Row&y){ for(int i=0;i<5;i++) if(x.c[i]!=y.c[i]) return false; return true; }),nr.end());
        rows=nr;
        if(rows.size()>20000){ fprintf(stderr,"FM blowup\n"); return true; }
    }
    for(auto&r:rows) if(r.c[0]<0) return false;
    return true;
}
// affine form in (1,m,k,p,a) with common denominator 6
struct Aff { I c[5]; };
static Aff A(I c0,I cm,I ck,I cp,I ca){ return Aff{{c0,cm,ck,cp,ca}}; }
static Aff operator+(Aff x,Aff y){ for(int i=0;i<5;i++) x.c[i]+=y.c[i]; return x; }
static Aff operator-(Aff x,Aff y){ for(int i=0;i<5;i++) x.c[i]-=y.c[i]; return x; }
static Aff operator*(I s,Aff x){ for(int i=0;i<5;i++) x.c[i]*=s; return x; }
static Row ge(Aff x){ Row r; for(int i=0;i<5;i++) r.c[i]=x.c[i]; norm(r); return r; }   // x >= 0

int main(int argc,char**argv){
    int n=atoi(argv[1]), M0=atoi(argv[2]), K0=atoi(argv[3]), mlo=atoi(argv[4]), cc=atoi(argv[5]);
    auto core=buildCore(n);
    // representative point of the class (for targets / parity)
    int mr=M0; while(mr<1) mr+=6; int kr=K0; while(kr<2*mr+cc||kr<1) kr+=6;
    long long N=mr+2LL*n+kr, E=(long long)n*(mr+kr+1);
    auto VT=balancedTargets(N), ET=balancedTargets(E);
    long long survivors=0, tested=0;
    for(const auto& ce:core){ int q=ce.q,r=ce.r,mu=ce.mu,b=ce.b,c=ce.c;
     for(auto [v1r,dl]:VT) for(auto [e1r,De]:ET){
        // exact integer offsets:  v1 = (m+k+2n+ev)/3 ,  e1 = (n(m+k+1)+ee)/3
        long long ev=3LL*v1r-N, ee=3LL*e1r-E;
        // parity of cut-equation numerator on the class (constant on the class)
        long long W0=v1r-q-r; long long num0=(long long)n*W0+(long long)(mr+1)*q+(long long)(kr+1)*r-2LL*mu-e1r;
        if(num0&1) continue;
        for(int X:ce.Xs){ tested++;
            // everything times 6
            Aff one=A(6,0,0,0,0), m6=A(0,6,0,0,0), k6=A(0,0,6,0,0), p6=A(0,0,0,6,0), a6=A(0,0,0,0,6);
            Aff v1=A(2*(2*n+ev),2,2,0,0);                     // 6*v1
            Aff W=v1-(I)(q+r)*one;                             // 6*W
            Aff e1=A(2*(n+ee),2*n,2*n,0,0);                    // 6*e1
            // cut equation: n(p+s)+(m+1)q+(k+1)r-2(pq+rs+mu) = e1,  s = W-p
            Aff s=W-p6;
            Aff lhs=(I)n*(p6+s)+(I)q*(m6+one)+(I)r*(k6+one)-(I)2*((I)q*p6+(I)r*s+(I)mu*one);
            Aff eq1=lhs-e1;
            // Delta equation: ab+cd+X+pq+rs+mu = De, d = sigma - a, sigma = dl-b-c
            int sg=dl-b-c;
            // ab + c(sg-a) = a(b-c) + c*sg
            Aff eq2=(I)(b-c)*a6+(I)(c*sg)*one+(I)X*one+(I)q*p6+(I)r*s+(I)mu*one-(I)De*one;
            vector<Row> rows;
            rows.push_back(ge(eq1)); rows.push_back(ge((I)-1*eq1));
            rows.push_back(ge(eq2)); rows.push_back(ge((I)-1*eq2));
            rows.push_back(ge(p6)); rows.push_back(ge(m6-p6));               // 0<=p<=m
            rows.push_back(ge(s)); rows.push_back(ge(k6-s));                  // 0<=s<=k
            rows.push_back(ge(m6-p6-a6)); rows.push_back(ge(m6-p6+a6));       // |a|<=m-p
            Aff d=(I)sg*one-a6; Aff ks=k6-s;
            rows.push_back(ge(ks-d)); rows.push_back(ge(ks+d));               // |d|<=k-s
            rows.push_back(ge(m6-(I)mlo*one));                                // m>=mlo
            rows.push_back(ge(k6-(I)2*m6-(I)cc*one));                         // k>=2m+c
            if(feasible(rows)){ survivors++; if(survivors<=20)
                printf("  survivor: q=%d r=%d mu=%d b=%d c=%d X=%d  v1-target(ev=%lld,dl=%d) e1-target(ee=%lld,De=%d)\n",q,r,mu,b,c,X,ev,dl,ee,De); }
        }
     }
    }
    printf("n=%d class m≡%d k≡%d (mod 6), m>=%d, k>=2m+%d : tuples tested=%lld, surviving=%lld  => %s\n",
        n,M0,K0,mlo,cc,tested,survivors,survivors?"NOT PROVED":"PROVED: every such (m,k) is NOT 3-equitable");
}
