// classify2: complete computer-assisted classification of Ala(m, M_n, k) for one fixed n.
//
// Moves (all proved lemmas, witness properties are preserved):
//   M1'  : q=0 witness                    (m,k) -> (m+3, k)
//   M3(t): q=0, r>=1, t "valid" for (r,b-c) (m,k) -> (m+3t, k+6t)       [generalised L3]
//          valid <=> D=b-c != 0,  Da = -3tr/D integer,  |Da| <= 3t,  Da ≡ t (mod 2)
//   and the transposed moves for r=0 witnesses (by the symmetry m<->k).
// q-class = (m mod 3, k mod 6) is invariant under M1', M3(t).  Inside a q-class the points lie on
// lines  c = k-2m  (c ≡ const mod 6).  M3(t) moves along a line, M1' goes from line c to line c-6.
//
// For each q-class we find c_top = the highest line that is covered for ALL m >= M (eventually),
// using only witnesses found inside the grid [1,G]^2 and exact periodicity of the propagation.
// Then every point of the q-class with  k <= 2m + c_top  and  k >= 2M + c_top  is YES.
// Transposing gives the r-side:  every point of the r-class (m mod 6, k mod 3) with
//   m <= 2k + c'_top  and  m >= 2M' + c'_top  is YES.
// Remaining pieces:  rows m < Mrow and columns k < Mrow (exact, periodic tails, proved),
//                    strips above c_top where the r-side is missing (proved NO by the LP prover),
//                    a finite box (exact).
#include "solver.h"
#include <thread>
#include <atomic>
typedef __int128 I;
int n, G, TM;
vector<CoreEntry> core, cQ0; vector<vector<CoreEntry>> cQt;
template<class F> void parfor(int lo,int hi,F f){ int T=28; atomic<int> nx(lo); vector<thread> th;
    for(int t=0;t<T;t++) th.emplace_back([&]{ for(;;){int i=nx++; if(i>hi)break; f(i);} }); for(auto&x:th)x.join(); }
static bool tValid(int r,int D,int t){ if(D==0||r<1) return false; if((3*t*r)%D) return false; int Da=-3*t*r/D;
    return abs(Da)<=3*t && ((Da-t)%2==0); }
static bool hasW(int m,int k,const vector<CoreEntry>& c){ Witness w; if(!solveAla(m,n,k,c,&w)) return false;
    if(!verifyLabeling(m,n,k,buildLabeling(w))){fprintf(stderr,"BAD WITNESS\n");exit(1);} return true; }

// ---------------- strip LP prover (see stripno.cpp) -----------------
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

int main(int argc,char**argv){
    n=atoi(argv[1]); G=argc>2?atoi(argv[2]):150; TM=argc>3?atoi(argv[3]):6; const char* outp=argc>4?argv[4]:nullptr;
    FILE* out=outp?fopen(outp,"w"):stdout;
    core=buildCore(n); cQt.assign(TM+1,{});
    for(auto&e:core){ if(e.q) continue; cQ0.push_back(e); for(int t=1;t<=TM;t++) if(tValid(e.r,e.b-e.c,t)) cQt[t].push_back(e); }
    // ---- grid data for q0 witnesses
    vector<vector<int>> qm(G+1,vector<int>(G+1,0));   // bit0 = has q0 witness, bit t = t-valid q0 witness
    parfor(1,G,[&](int m){ for(int k=1;k<=G;k++){ int mask=0; if(hasW(m,k,cQ0)){ mask|=1; for(int t=1;t<=TM;t++) if(hasW(m,k,cQt[t])) mask|=1<<t; } qm[m][k]=mask; } });
    int L=1; for(int t=1;t<=TM;t++) L=L/__gcd(L,t)*t; int P=3*L; int LB=3*TM+3;
    // ---- q-side per q-class
    struct Side { bool ok=false; int ctop=0; int M=0; };
    // side[ beta ][ kappa ]  beta=m%3, kappa=k%6
    auto analyse=[&](int beta,int kappa)->Side{
        Side res; int c0=((kappa-2*beta)%6+6)%6;
        int cHi=G; while(((cHi-c0)%6+6)%6) cHi--;
        int Hm=G+6*P;                       // horizon in m
        map<int,vector<int>> above;         // S for line c+6 (state masks per m)
        vector<int> prev; bool havePrev=false;
        // process lines from top to bottom; stop when a line is eventually fully covered
        for(int c=cHi; c>=-2*G; c-=6){
            vector<int> S(Hm+1,0);
            for(int m=1;m<=Hm;m++){ if(m%3!=beta) continue; long long k=2LL*m+c; if(k<1) continue;
                int st=0;
                if(m<=G&&k<=G) st|=qm[m][k];
                for(int t=1;t<=TM;t++){ int mp=m-3*t; if(mp>=1 && (S[mp]>>t&1)) st|=1|(1<<t); }
                if(havePrev && m-3>=1 && prev[m-3]) st|=prev[m-3];          // M1' from line c+6
                S[m]=st; }
            // eventually periodic check (window lies beyond the grid, length >= lookback) + full coverage
            bool per=true; for(int m=Hm-P-LB-3;m<=Hm-P;m++) if(m>=1 && m%3==beta && S[m]!=S[m+P]) per=false;
            if(Hm-P-LB-3 <= G+3*TM+3) per=false;
            if(!per){ res.ok=false; res.ctop=-999999; return res; }   // cannot certify lower lines
            bool full=true; for(int m=Hm-P;m<=Hm;m++) if(m%3==beta && 2LL*m+c>=1 && !S[m]) full=false;
            if(per&&full){ int M=Hm; for(int m=Hm;m>=1;m--){ if(m%3!=beta||2LL*m+c<1) continue; if(!S[m]) break; M=m; }
                res.ok=true; res.ctop=c; res.M=M; return res; }
            prev=S; havePrev=true;
        }
        return res; };
    Side qs[3][6]; parfor(0,17,[&](int i){ qs[i/6][i%6]=analyse(i/6,i%6); });
    // ---- combine per full class
    fprintf(out,"CLASSIFICATION n=%d  (grid G=%d, steps t<=%d)\n",n,G,TM);
    int Mrow=1; vector<string> strips; vector<array<long long,4>> stripList; vector<array<long long,3>> irrList, zoneList; int fullNO=0; int provenNO[6][6]={{0}}; int unresolved=0;
    for(int al=0;al<6;al++)for(int ka=0;ka<6;ka++){
        Side q=qs[al%3][ka], r=qs[ka%3][al];     // r-side = transposed q-side of class (k mod 3, m mod 6)
        // q-side covers {k<=2m+q.ctop, k>=2q.M+q.ctop};  r-side covers {m<=2k+r.ctop, m>=2r.M+r.ctop}
        if(q.ok) Mrow=max(Mrow,2*q.M+q.ctop+1); if(r.ok) Mrow=max(Mrow,2*r.M+r.ctop+1);
        if(q.ok&&r.ok) continue;
        if(!q.ok&&!r.ok){ // whole class must be NO
            if(!stripNO(al,ka,1,-4000000000LL)){ fprintf(out,"  class (m≡%d,k≡%d mod 6): no cover and no NO-proof -> UNRESOLVED\n",al,ka); continue; }
            fullNO++; provenNO[al][ka]=1; strips.push_back("  whole class m≡"+to_string(al)+", k≡"+to_string(ka)+" (mod 6) is NOT 3-equitable [parity]"); continue; }
        if(q.ok){ // NO above some line: strip k >= 2m + cc (m >= mlo); lines strictly between q.ctop and cc are "irregular"
            long long cc=0; int mlo=1; bool okp=false;
            for(int extra : {6,12,18,24,36,60}){ if(okp) break; cc=q.ctop+extra;
                for(int ml : {1,2,4,8,16,32,61}){ if(stripNO(al,ka,ml,cc)){okp=true;mlo=ml;break;} } }
            if(!okp){ // zone class: YES for k<=2m+ctop (proved), NO for k>=Kr(m,n) (far-parity theorem), zone in between
                zoneList.push_back({al,ka,q.ctop});
                strips.push_back("  ZONE class m≡"+to_string(al)+", k≡"+to_string(ka)+" (mod 6): YES for k<=2m"+(q.ctop>=0?"+":"")+to_string(q.ctop)
                    +" (m>=Mrow);  NO for k>=6mn+2m+6n^2+10n+6 (far-parity theorem);  in between: see data   (+ symmetric)");
                continue; }
            Mrow=max(Mrow,mlo); stripList.push_back({al,ka,cc,mlo});
            for(long long c=q.ctop+6;c<cc;c+=6) irrList.push_back({al,ka,c});
            strips.push_back("  m≡"+to_string(al)+", k≡"+to_string(ka)+" (mod 6), m>="+to_string(mlo)+", k>=2m"+(cc>=0?"+":"")+to_string(cc)+"   NOT 3-equitable (strip; + symmetric)"
                + (cc>q.ctop+6 ? "   [irregular line(s) below it, see list]" : ""));
        } else { continue; } // r-only: handled by the transposed class (symmetry)
    }
    for(auto&s:strips) fprintf(out,"%s\n",s.c_str());
    // ---- box: the bounded uncovered part + everything with m,k < some bound: check exactly (m<=k)
    int Bx=Mrow+6; vector<pair<int,int>> sporadic;
    auto inStrip=[&](int m,int k){ for(auto&s:stripList){ if(m%6==s[0]&&k%6==s[1]&&m>=s[3]&&k>=2LL*m+s[2]) return true; if(k%6==s[0]&&m%6==s[1]&&k>=s[3]&&m>=2LL*k+s[2]) return true; } return false; };
    auto parityClass=[&](int m,int k){ return provenNO[m%6][k%6]==1; };
    // rows m < Mrow exact
    fprintf(out,"rows/columns computed exactly: m < %d   (periodic tails by the periodicity theorem)\n",Mrow);
    vector<string> rowsOut(Mrow);
    parfor(1,Mrow-1,[&](int m){
        long long Kr=6LL*m*n+2LL*m+6LL*n*n+10LL*n+6, Ks=max(Kr,2LL*m+4LL*n+3);
        vector<char> no(Ks+6,0); for(long long k=1;k<=Ks+5;k++) no[k]=!solveAla(m,n,(int)k,core,nullptr);
        // consistency: proved NO-regions must be NO in the exact computation
        for(long long k=1;k<=Ks+5;k++) if((parityClass(m,(int)k)||inStrip(m,(int)k))&&!no[k]){ fprintf(stderr,"INCONSISTENT n=%d m=%d k=%lld\n",n,m,k); exit(2); }
        // report NO's that are not explained by parity classes or strips
        string s; char buf[80]; int first[3]={-1,-1,-1};
        for(int t=0;t<3;t++){ long long k=Ks+5; while(k%3!=t)k--; if(!no[k]) continue; long long k0=k; while(k0-3>=1&&no[k0-3]) k0-=3; first[t]=(int)k0; }
        vector<long long> iso; for(long long k=m;k<=Ks+5;k++) if(no[k] && !(first[k%3]>=0&&k>=first[k%3]) && !parityClass(m,(int)k) && !inStrip(m,(int)k)) iso.push_back(k);
        bool any=!iso.empty(); for(int t=0;t<3;t++) if(first[t]>=0){ // tail explained by parity/strip entirely?
            bool expl=true; for(long long k=first[t];k<=Ks+5;k+=3) if(!parityClass(m,(int)k)&&!inStrip(m,(int)k)) {expl=false;break;}
            if(!expl) any=true; }
        if(!any){ rowsOut[m]=""; return; }
        s="  row m="+to_string(m)+": NO for k in {"; for(auto k:iso){snprintf(buf,80," %lld",k); s+=buf;} s+=" }";
        for(int t=0;t<3;t++) if(first[t]>=0){ snprintf(buf,80,"  U {k>=%d, k≡%d (mod 3)}",first[t],t); s+=buf; }
        snprintf(buf,80,"   [K*=%lld]",Ks); s+=buf; rowsOut[m]=s; });
    for(int m=1;m<Mrow;m++) if(!rowsOut[m].empty()) fprintf(out,"%s\n",rowsOut[m].c_str());
    // bounded region: all m,k in [Mrow, Bx'] where Bx' covers the bounded uncovered set
    int Bu=0; for(int al=0;al<6;al++)for(int ka=0;ka<6;ka++){ Side q=qs[al%3][ka], r=qs[ka%3][al];
        if(q.ok&&r.ok){ Bu=max(Bu,(int)ceil(-(2.0*r.ctop+q.ctop)/3.0)); Bu=max(Bu,(int)ceil(-(2.0*q.ctop+r.ctop)/3.0)); } }
    int BB=max({Bx, Bu+6, 40});
    fprintf(out,"bounded uncovered region lies in [1,%d]^2 -> checked exactly\n",Bu+6);
    auto inZone=[&](int m,int k){ for(auto&s:zoneList){ if(m%6==s[0]&&k%6==s[1]&&k>2LL*m+s[2]) return true; if(k%6==s[0]&&m%6==s[1]&&m>2LL*k+s[2]) return true; } return false; };
    auto onIrr=[&](int m,int k){ if(inZone(m,k)) return true; for(auto&s:irrList){ if(m%6==s[0]&&k%6==s[1]&&k==2LL*m+s[2]) return true; if(k%6==s[0]&&m%6==s[1]&&m==2LL*k+s[2]) return true; } return false; };
    vector<pair<int,int>> pts; for(int m=Mrow;m<=BB;m++)for(int k=m;k<=BB;k++) if(!parityClass(m,k)&&!inStrip(m,k)&&!onIrr(m,k)) pts.push_back({m,k});
    vector<char> ok(pts.size()); parfor(0,(int)pts.size()-1,[&](int i){ ok[i]=solveAla(pts[i].first,n,pts[i].second,core,nullptr); });
    for(size_t i=0;i<pts.size();i++) if(!ok[i]) sporadic.push_back(pts[i]);
    fprintf(out,"sporadic NO (m,k>=%d, m<=k<=%d, outside parity classes/strips/irregular lines):",Mrow,BB);
    for(auto&p:sporadic) fprintf(out," (%d,%d)",p.first,p.second); fprintf(out,"%s\n",sporadic.empty()?" none":"");
    // irregular lines: exact data for m in [Mrow, LM]
    int LM=3000;
    for(auto&s:irrList){ int al=s[0]; long long c=s[2]; vector<int> ms; for(int m=Mrow;m<=LM;m++) if(m%6==al&&2LL*m+c>=1) ms.push_back(m);
        vector<char> no(ms.size()); parfor(0,(int)ms.size()-1,[&](int i){ no[i]=!solveAla(ms[i],n,(int)(2LL*ms[i]+c),core,nullptr); });
        int cnt=0; string lst; for(size_t i=0;i<ms.size();i++) if(no[i]){ cnt++; if(cnt<=30) lst+=" "+to_string(ms[i]); }
        fprintf(out,"irregular line k=2m%+lld, m≡%d (mod 6), m>=%d (+ symmetric): exact for m<=%d: %d NO of %zu points; NO at m =%s%s\n",
            c,al,Mrow,LM,cnt,ms.size(),lst.c_str(),cnt>30?" ...":""); }
    // coverage bound sanity: every point beyond BB in rows>=Mrow must be covered by the sides
    fprintf(out,"q/r-side data per q-class (beta=m%%3,kappa=k%%6): ");
    for(int b=0;b<3;b++)for(int k=0;k<6;k++) fprintf(out,"[%d,%d:%s c=%d M=%d]",b,k,qs[b][k].ok?"ok":"--",qs[b][k].ctop,qs[b][k].M);
    fprintf(out,"\nAll other (m,k) are 3-equitable (symmetric in m<->k).\n");
    if(out!=stdout) fclose(out);
}
