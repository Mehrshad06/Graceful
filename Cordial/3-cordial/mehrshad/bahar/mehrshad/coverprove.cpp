// Cover prover: proves "every (m,k) with m,k>=1 is YES" for a fixed n (when true), using
//   L1 : witness with r=0          -> (m, k+3)
//   L1': witness with q=0          -> (m+3, k)
//   L3 : q=0, r>=1, (b-c) in {±r,±3r}  -> (m+3, k+6)   (property preserved; with L1' gives a cone)
//   L3': r=0, q>=1, (b-c) in {±q,±3q}  -> (m+6, k+3)   (with L1 gives a cone)
// Cones:  q0-cone from (m0,k0): {m≡m0 (3), k≡k0 (6), k>=k0, 2(m-m0) >= k-k0}
//         r0-cone from (m1,k1): {m≡m1 (6), k≡k1 (3), m>=m1, 2(k-k1) >= m-m1}
// Rows (m small): r=0 witness at (m,kr) covers k>=kr, k≡kr (3).  Columns symmetric.
// Everything outside the computed finite box is covered (see bound in the text);
// the finite box is then checked point-by-point with the exact solver (+ explicit verification).
#include "solver.h"
int n; vector<CoreEntry> core, cQ3, cR3, cQ0, cR0;
bool has(int m,int k,const vector<CoreEntry>& c){ Witness w; if(!solveAla(m,n,k,c,&w)) return false;
    if(!verifyLabeling(m,n,k,buildLabeling(w))){printf("BAD WITNESS\n");exit(1);} return true; }
int main(int argc,char**argv){
    n=atoi(argv[1]); int S=argc>2?atoi(argv[2]):60;
    core=buildCore(n);
    for(auto&e:core){ int t=e.b-e.c;
        if(e.q==0&&e.r>=1&&(abs(t)==e.r||abs(t)==3*e.r)) cQ3.push_back(e);
        if(e.r==0&&e.q>=1&&(abs(t)==e.q||abs(t)==3*e.q)) cR3.push_back(e);
        if(e.q==0) cQ0.push_back(e); if(e.r==0) cR0.push_back(e); }
    // cone bases (search in box S)
    map<pair<int,int>,pair<int,int>> qb, rb;   // class -> base
    for(int s=2;s<=2*S;s++)for(int m=1;m<s;m++){int k=s-m; if(m>S||k>S)continue;
        auto cq=make_pair(m%3,k%6); if(!qb.count(cq)&&has(m,k,cQ3)) qb[cq]={m,k};
        auto cr=make_pair(m%6,k%3); if(!rb.count(cr)&&has(m,k,cR3)) rb[cr]={m,k}; }
    printf("n=%d: q0-cone bases found %zu/18, r0-cone bases found %zu/18\n",n,qb.size(),rb.size());
    if(qb.size()<18||rb.size()<18){ printf("  (missing classes -> cover method incomplete)\n"); }
    for(auto&[c,b]:qb) printf("  q0L3 class(m%%3=%d,k%%6=%d): base (%d,%d)\n",c.first,c.second,b.first,b.second);
    for(auto&[c,b]:rb) printf("  r0L3' class(m%%6=%d,k%%3=%d): base (%d,%d)\n",c.first,c.second,b.first,b.second);
    if(qb.size()<18||rb.size()<18) return 0;
    // bounds
    int M1=0,K0=0,Mc=0,Kc=0;
    for(int a=0;a<6;a++)for(int b=0;b<6;b++){ auto q=qb[{a%3,b}]; auto r=rb[{a,b%3}];
        int m0=q.first,k0=q.second,m1=r.first,k1=r.second;
        M1=max(M1,m1); K0=max(K0,k0);
        Mc=max(Mc,(4*m0-2*k0+2*k1-m1)/3+1); Kc=max(Kc,(4*k1-2*m1+2*m0-k0)/3+1); }
    printf("cones cover every (m,k) with m>=%d, k>=%d except possibly m<%d or k<%d\n",M1,K0,max(Mc,M1),max(Kc,K0));
    // rows m<M1: need r=0 witness per k-residue
    int KR=0; for(int m=1;m<M1;m++)for(int t=0;t<3;t++){int kr=-1; for(int k=1;k<=3*S;k++) if(k%3==t&&has(m,k,cR0)){kr=k;break;}
        if(kr<0){printf("  row m=%d residue %d: no r=0 base!\n",m,t);return 0;} KR=max(KR,kr);}
    int MR=0; for(int k=1;k<K0;k++)for(int t=0;t<3;t++){int mr=-1; for(int m=1;m<=3*S;m++) if(m%3==t&&has(m,k,cQ0)){mr=m;break;}
        if(mr<0){printf("  col k=%d residue %d: no q=0 base!\n",k,t);return 0;} MR=max(MR,mr);}
    int BM=max({Mc,M1,MR})+3, BK=max({Kc,K0,KR})+3;
    printf("rows m<%d lift for k>=%d; columns k<%d lift for m>=%d\n",M1,KR,K0,MR);
    printf("=> every (m,k) outside the box [1,%d]x[1,%d] is covered. Checking the box exactly...\n",BM,BK);
    int no=0; for(int m=1;m<=BM;m++)for(int k=1;k<=BK;k++) if(!has(m,k,core)){no++; printf("  NO at (%d,%d)\n",m,k);}
    printf("box check: %d NO cases.  %s\n",no,no?"":"==> THEOREM: Ala(m,M_n,k) is 3-equitable for ALL m,k>=1.");
}
