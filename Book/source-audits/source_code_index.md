# Source inventory and automatic first-line index

This is an index, not a claim that every old proof or source line has been validated.

## C:\0Me\IUST\Graceful\Cordial\2-cordial\legacy\ala_cordial_search.cpp

Lines: 693; SHA256: d96953e43b0e9f801c5ddadd8bffd48ced2b6e1376614cc4b3a30b10c63e8538

Automatic rule markers: contains absolute-difference logic or text

```text
#include <algorithm>
#include <array>
#include <cstdint>
#include <cstdlib>
#include <fstream>
#include <functional>
#include <iostream>
#include <numeric>
#include <sstream>
#include <string>
#include <unordered_set>
#include <vector>
using namespace std;
// ============================================================
// Ala(m,G,k) cordial-labeling search
//
```

## C:\0Me\IUST\Graceful\Cordial\2-cordial\legacy\analyze_ala_cordiality.py

Lines: 550; SHA256: 1a0da78657e836e0f002e2ad00368831795b91327dff23d06f9e8c3182b209eb

Automatic rule markers: 

```text
#!/usr/bin/env python3
"""
Analyze Ala(m,G,k) cordiality results.
Input:
ala_cordial_results(1).txt
The file contains lines such as:
m=1, n=2, k=1, t=1, G_class=1/1: NOT CORDIAL
m=1, n=2, k=2, t=1, G_class=1/1: CORDIAL
The script:
1. Parses every result line.
2. Checks the reported totals against the data.
3. Produces multiple charts showing possible relations between
m, n, k, t and cordiality.
Plots created:
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial\legacy\ala_3_cordial_search_cap7.cpp

Lines: 1199; SHA256: ebe1b7089a50755529d790f6d88e3291beb8d6973681565f04d302faabee1ece

Automatic rule markers: contains absolute-difference logic or text

```text
#include <algorithm>
#include <array>
#include <atomic>
#include <cstdint>
#include <fstream>
#include <functional>
#include <iostream>
#include <mutex>
#include <numeric>
#include <sstream>
#include <stdexcept>
#include <string>
#include <thread>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial\legacy\mehrshad\ala_3_equitable_search.cpp

Lines: 914; SHA256: 4cfa913654671f82f2407b0a63f21b17250a2cf4a8c5161774a95daf981ce346

Automatic rule markers: contains absolute-difference logic or text

```text
#include <algorithm>
#include <array>
#include <atomic>
#include <cstdint>
#include <cstdlib>
#include <fstream>
#include <functional>
#include <iostream>
#include <mutex>
#include <numeric>
#include <sstream>
#include <stdexcept>
#include <string>
#include <thread>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial\legacy\mehrshad\asym_check.cpp

Lines: 58; SHA256: 2ccfd2e0a0d427c00aec66bcb07b540c76a20677b4e0bfee5984b5680f6ca577

Automatic rule markers: contains absolute-difference logic or text

```text
// Fast check: for t=1, are there NON-3-equitable cases at n>=7 that the parity
// theorem does NOT explain (e.g. large-k asymmetry)? Scans given n,m ranges and
// k up to KMAX. Prints any NO case not covered by the parity obstruction.
#include <algorithm>
#include <array>
#include <cstdlib>
#include <iostream>
#include <vector>
using namespace std;
using A3=array<int,3>;
static bool bal(const A3&c){return *max_element(c.begin(),c.end())-*min_element(c.begin(),c.end())<=1;}
static vector<A3> comps(int n){vector<A3> v;for(int a=0;a<=n;a++)for(int b=0;b<=n-a;b++)v.push_back({a,b,n-a-b});return v;}
static A3 conv(const A3&L,const A3&R){A3 e{0,0,0};for(int i=0;i<3;i++)for(int j=0;j<3;j++)e[abs(i-j)]+=L[i]*R[j];return e;}
static bool is_yes(int m,int n,int k){
auto CN=comps(n),CM=comps(m),CK=comps(k);
for(const A3&be:CN)for(const A3&ga:CN){
// core edge-vectors reachable with margins be,ga
// enumerate 4 free cells
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial\legacy\mehrshad\bahar\a.cpp

Lines: 185; SHA256: c3dfe851da2d4c9eff5a1c4b2f9183457e1b2765a78ee80c5e2abc7e605a661b

Automatic rule markers: contains absolute-difference logic or text

```text
#include <bits/stdc++.h>
using namespace std;
const int cor = 3;
int x[4], y[4], z[4], t[4];//   x[0]x  x[1]y  x[2]z   x[3]t
int M, N, K, T;
int a[4], b[4], c[4];
int A, B, C, D, E, F;
void abc()
{
A = x[0]*y[0] + x[1]*y[1] + x[2]*y[2] + a[0] + b[1] + c[2] + z[0]*t[0] + z[1]*t[1] + z[2]*t[2];
B = x[1]*y[0] + x[1]*y[2] + x[0]*y[1] + x[2]*y[1] + a[1] + b[0] + b[2] + c[1] + z[1]*t[0] + z[1]*t[2] + z[0]*t[1] + z[2]*t[1];
C = x[0]*y[2] + x[2]*y[0] + z[0]*t[2] + z[2]*t[0] + a[2] + c[0];
}
void def()
{
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial\legacy\mehrshad\bahar\mehrshad\assemble.cpp

Lines: 25; SHA256: fb246207d278a7f78b7038debac88982e00ace74a3a346a3cf577b0683ed81e8

Automatic rule markers: 

```text
// Assembles report/ala_t1_fa.src.html -> report/ala_t1_fa.html
//  * <!--INC:path-->  is replaced by the content of report/<path>
//  * <!--INC:frag/cls_all.html-->  = concatenation of report/frag/cls_n1..cls_nNMAX.html
//  * the @font-face url(...) of XB Yas is replaced by an embedded base64 data URI
#include <bits/stdc++.h>
using namespace std;
static string readAll(const string& p){ ifstream f(p,ios::binary); if(!f) return ""; stringstream s; s<<f.rdbuf(); return s.str(); }
static string b64(const string& in){ static const char* T="ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
string o; int val=0,bits=-6; for(unsigned char c:in){ val=(val<<8)+c; bits+=8; while(bits>=0){ o.push_back(T[(val>>bits)&63]); bits-=6; } }
if(bits>-6) o.push_back(T[((val<<8)>>(bits+8))&63]); while(o.size()%4) o.push_back('='); return o; }
int main(int argc,char**argv){
int NMAX=argc>1?atoi(argv[1]):24; string fontPath=argc>2?argv[2]:"";
string src=readAll("report/ala_t1_fa.src.html"); if(src.empty()){ fprintf(stderr,"no source\n"); return 1; }
string out; size_t pos=0;
while(true){ size_t a=src.find("<!--INC:",pos); if(a==string::npos){ out+=src.substr(pos); break; }
out+=src.substr(pos,a-pos); size_t b=src.find("-->",a); string path=src.substr(a+8,b-(a+8));
if(path=="frag/cls_all.html"){ for(int n=1;n<=NMAX;n++) out+=readAll("report/frag/cls_n"+to_string(n)+".html"); }
else { string c=readAll("report/"+path); if(c.empty()) fprintf(stderr,"missing include %s\n",path.c_str()); out+=c; }
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial\legacy\mehrshad\bahar\mehrshad\asym.cpp

Lines: 19; SHA256: 243feab20e3ba1999caedcda87c2cb196d077830d99be9b9f254e078b456225f

Automatic rule markers: 

```text
// Asymptotic status: for k = K + t (K huge, multiple of 6) report which residues t mod 6 fail.
// Also classify: "FP" = explained by far-parity (m even, n odd, and the failing k are exactly
// those with every balanced target having e1 !≡ v1 (mod 2)).
#include "solver.h"
static bool farParityBlocked(int m,int n,long long k){
if(m%2||n%2==0) return false;
long long N=m+2LL*n+k,E=(long long)n*(m+k+1);
for(auto [v1,dl]:balancedTargets(N))for(auto [e1,De]:balancedTargets(E)) if(((e1-v1)%2+2)%2==0) return false;
return true;
}
int main(int argc,char**argv){
int n1=atoi(argv[1]),n2=atoi(argv[2]),MM=atoi(argv[3]); long long K=6000000;
for(int n=n1;n<=n2;n++){auto core=buildCore(n); printf("n=%d:",n); int cnt=0;
for(int m=1;m<=MM;m++){ string bad,why; for(int t=0;t<6;t++){ long long k=K+t;
bool y=solveAla(m,n,(int)k,core,nullptr); bool fp=farParityBlocked(m,n,k);
if(!y){ bad+=char('0'+t); if(!fp) why+=char('0'+t);} else if(fp) printf(" [CONTRA m=%d t=%d]",m,t);}
if(!why.empty()){printf(" m=%d{%s}",m,why.c_str());cnt++;}
} printf("   (#m with non-far-parity asymptotic NO: %d)\n",cnt); fflush(stdout);}
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial\legacy\mehrshad\bahar\mehrshad\cert.cpp

Lines: 33; SHA256: b1cf85e3f51c02f150e52dee627816c0abda4f81dca4ee531e24309acc69c2e7

Automatic rule markers: contains absolute-difference logic or text

```text
// Hand-checkable certificate for "Ala(m,n,k) is 3-cordial for all m,k" (used for n=2 and n=10).
// Mirrors coverprove.cpp: (1) 18 cone bases (q=0, b-c in {±r,±3r}) found in the same order,
// (2) row bases (r=0) for m < L, each residue of k mod 3, (3) the full box [1,B]^2 (m<=k).
// Usage: cert n  -> report/frag/cert_n<n>.html
#include "solver.h"
static string lab(const vector<int>& v){ string s; for(int x:v) s+=char('0'+x); return s.empty()?"—":s; }
static string pairs(const Labeling& L){ string s; for(size_t i=0;i<L.B.size();i++){ if(i) s+=" "; s+=char('0'+L.B[i]); s+=char('0'+L.C[i]); } return s; }
static void row(FILE* f,int m,int n,int k,const Witness& w,int& bad,const char* extra=""){ auto L=buildLabeling(w); array<int,3> vc,ec; bool ok=verifyLabeling(m,n,k,L,&vc,&ec); if(!ok) bad++;
fprintf(f,"<tr><td dir=ltr>(%d,%d)</td><td dir=ltr class=mono>%s</td><td dir=ltr class=mono>%s</td><td dir=ltr class=mono>%s</td><td dir=ltr>(%d,%d,%d)</td><td dir=ltr>(%d,%d,%d)%s</td>%s</tr>\n",
m,k,lab(L.A).c_str(),pairs(L).c_str(),lab(L.D).c_str(),vc[0],vc[1],vc[2],ec[0],ec[1],ec[2],ok?"":" !!",extra); }
int main(int argc,char**argv){ int n=atoi(argv[1]); auto core=buildCore(n);
vector<CoreEntry> cQ3,cR0; for(auto&e:core){ int t=e.b-e.c; if(e.q==0&&e.r>=1&&(abs(t)==e.r||abs(t)==3*e.r)) cQ3.push_back(e); if(e.r==0) cR0.push_back(e); }
char fn[64]; snprintf(fn,64,"report/frag/cert_n%d.html",n); FILE* f=fopen(fn,"w"); int bad=0;
const char* hdr="<tr><th dir=ltr>(m,k)</th><th>A</th><th>زوج‌های b<sub>i</sub>c<sub>i</sub></th><th>D</th><th>رأس‌ها</th><th>یال‌ها</th>";
// (1) cone bases
map<pair<int,int>,pair<int,int>> qb;
for(int s=2;s<=120&&qb.size()<18;s++)for(int m=1;m<s;m++){int k=s-m; auto key=make_pair(m%3,k%6); if(qb.count(key))continue; Witness w; if(solveAla(m,n,k,cQ3,&w)) qb[key]={m,k};}
int M1=0,K0=0,Mc=0,Kc=0;
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial\legacy\mehrshad\bahar\mehrshad\classhtml.cpp

Lines: 49; SHA256: d1b73bacba9cb371599a3df47b954035155d3a389b78bc7c93302c5ad54cc8f1

Automatic rule markers: contains absolute-difference logic or text

```text
// Converts results/cls_n<N>.txt (output of classify2) into Persian HTML fragments
// report/frag/cls_n<N>.html and a summary table report/frag/cls_summary.html
#include <bits/stdc++.h>
using namespace std;
static string esc(const string& s){ string o; for(char c:s){ if(c=='<') o+="&lt;"; else if(c=='>') o+="&gt;"; else if(c=='&') o+="&amp;"; else o+=c; } return o; }
static string rep(string s,const string& a,const string& b){ size_t p=0; while((p=s.find(a,p))!=string::npos){ s.replace(p,a.size(),b); p+=b.size(); } return s; }
static string mathify(string s){ s=esc(s); s=rep(s,"&gt;=","≥"); s=rep(s,"&lt;=","≤"); s=rep(s," U "," ∪ "); return s; }
int main(int argc,char**argv){
int N1=atoi(argv[1]),N2=atoi(argv[2]);
FILE* fs=fopen("report/frag/cls_summary.html","w");
fprintf(fs,"<table class=\"t\"><tr><th>n</th><th>کلاس‌های کامل NO (زوجیت)</th><th>نوارهای دوردست</th><th>ناحیه‌ی میانی (zone)</th><th>تعداد سطرهای استثنایی</th><th>بزرگ‌ترین سطر استثنایی</th><th>نقاط پراکنده</th><th>وضعیت</th></tr>\n");
for(int n=N1;n<=N2;n++){
char fn[64]; snprintf(fn,64,"%s/cls_n%d.txt",argc>3?argv[3]:"results",n); ifstream in(fn); if(!in){ fprintf(fs,"<tr><td>%d</td><td colspan=7>—</td></tr>\n",n); continue; }
vector<string> L; string line; while(getline(in,line)) L.push_back(line);
int whole=0,strip=0,zone=0,rows=0,maxrow=0; string spor="—"; bool unres=false;
snprintf(fn,64,"report/frag/cls_n%d.html",n); FILE* f=fopen(fn,"w");
fprintf(f,"<div class=\"cls\"><h4>n = %d</h4><ul>\n",n);
for(auto& s:L){
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial\legacy\mehrshad\bahar\mehrshad\classify.cpp

Lines: 79; SHA256: af35b6e00b1373db8ff185065aa99b4a29373551aae6b68a087df265e1430bc2

Automatic rule markers: contains absolute-difference logic or text

```text
// Complete, computer-assisted classification of Ala(m, M_n, k) for one fixed n.
//
// Output theorem:  (m,n,k) is NOT 3-equitable  <=>  m in R and k in NO(m),  or  k in R and m in NO(k),
// where R is a finite set of "exceptional rows" and each NO(m) = finite set  ∪  {k >= K*(m): k mod 3 in T(m)}.
//
// Proof ingredients (all proved in the text):
//   * lifting lemmas L1, L1', L3, L3'  -> every (m,k) outside the finite box and outside rows/cols R is YES;
//   * the finite box is checked exactly;
//   * for a row m in R, r=0 is forced once k >= Kr(m) = 6mn+2m+6n^2+10n+6, and then the status is
//     3-periodic in k for k >= K*(m) = max(Kr, 2m+4n+3)   (periodicity theorem)  -> row computed exactly
//     for k < K*+3.
// Symmetry (m <-> k) is used for columns.
#include "solver.h"
#include <thread>
#include <mutex>
#include <atomic>
int n; vector<CoreEntry> core, cQ3, cR3, cQ0, cR0;
static bool has(int m,int k,const vector<CoreEntry>& c){ Witness w; if(!solveAla(m,n,k,c,&w)) return false;
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial\legacy\mehrshad\bahar\mehrshad\classify2.cpp

Lines: 184; SHA256: c95797bc4f55de71cb1a42afb830402bf79fe2a5705c19c7ccc67b912ad3c25f

Automatic rule markers: contains absolute-difference logic or text

```text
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
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial\legacy\mehrshad\bahar\mehrshad\compact.cpp

Lines: 19; SHA256: 0706853dcdf87a0f1e4923d183ca678169b0ba347b1b0f7f4378f12f764ad79d

Automatic rule markers: 

```text
// For given n: for each m, list NO k's (m<=k<=MK), excluding parity family, compressed:
// sporadic values, then "k≡r(3) for all k>=K" tail if present.
#include <bits/stdc++.h>
using namespace std;
bool parityFam(int m,int n,int k){ if(m%2||k%2||n%2==0)return false;
if(n%6==3) return (m+k)%6==0; if(n%6==5) return (m+k)%6==2; return false;}
int main(int argc,char**argv){
int N0=atoi(argv[1]),MK=atoi(argv[2]); map<int,set<int>> no; string line;
while(getline(cin,line)){int m,n,k; if(sscanf(line.c_str(),"NO m=%d n=%d k=%d",&m,&n,&k)!=3||n!=N0)continue;
if(!parityFam(m,n,k))no[m].insert(k);}
for(auto&[m,S]:no){
// find tail: largest K such that for all k in [K,MK] with k≡t mod 3 -> NO, and other residues YES
int best=-1,bt=-1;
for(int t=0;t<3;t++){int K=MK+1; for(int k=MK;k>=m;k--){ if(k%3!=t)continue; if(S.count(k))K=k; else break;}
if(K<=MK-30 && (best<0||K<best)){best=K;bt=t;}}
printf("m=%3d:",m); for(int k:S){ if(best>=0&&k>=best&&k%3==bt)continue; printf(" %d",k);}
if(best>=0)printf("  | tail: all k>=%d, k≡%d (mod 3)",best,bt); printf("\n");
}
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial\legacy\mehrshad\bahar\mehrshad\corq1.cpp

Lines: 17; SHA256: f198e757dcc4fb280d5b38e4ac5d59b429b472451c235945cb375684d0147f4e

Automatic rule markers: 

```text
#define FAMILY_LIB
#include "family3.cpp"
// Corollary check: if m>=2n^2+3, 2k>=m+2n^2-6n+15, 2k>=m-6n^2+20n+1 and some balanced target has
// K1 ≡ m+1-n (mod 2), then F_1 applies.  Also verify the stated closed form of the parity condition:
//   no such target  <=>  E≡0 (mod 3) and [ (N≡0 (mod 3) and (nN-E)/3 ≢ m+1-n)  or (N≢0, n even, E/3 ≢ m+1 (mod 2)) ]
static bool parityOK(int m,int n,int k){ long long N=m+2LL*n+k,E=(long long)n*(m+k+1);
for(auto [v1,dl]:balancedTargets(N))for(auto [e1,De]:balancedTargets(E)){ long long K1=(long long)n*v1-e1; if(((K1-(m+1-n))%2+2)%2==0) return true;} return false; }
static bool closedForm(int m,int n,int k){ long long N=m+2LL*n+k,E=(long long)n*(m+k+1);
bool bad = (E%3==0) && ( (N%3==0 && ((((n*N-E)/3)-(m+1-n))%2+2)%2!=0) || (N%3!=0 && n%2==0 && (((E/3)-(m+1))%2+2)%2!=0) );
return !bad; }
int main(){ long long tested=0,fail=0,cfbad=0;
for(int n=2;n<=24;n++){ int M0=2*n*n+3;
for(int m=M0;m<=M0+40;m++) for(int k=1;k<=3*m+50;k++){
if(parityOK(m,n,k)!=closedForm(m,n,k)) cfbad++;
if(2*k<m+2*n*n-6*n+15 || 2*k<m-6*n*n+20*n+1) continue; if(!parityOK(m,n,k)) continue;
tested++; if(!famF(1,m,n,k,nullptr)){ fail++; if(fail<5) printf("fail n=%d m=%d k=%d\n",n,m,k);} } }
printf("tested=%lld  F1-failures=%lld  closed-form-parity mismatches=%lld\n",tested,fail,cfbad); }
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial\legacy\mehrshad\bahar\mehrshad\coverprove.cpp

Lines: 49; SHA256: cccd8e65c63a0e546d573f25a1ef5a8db79d35d4fa967443f4390c3a9ec2ecd1

Automatic rule markers: contains absolute-difference logic or text

```text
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
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial\legacy\mehrshad\bahar\mehrshad\e1only.cpp

Lines: 24; SHA256: f426d0f8008554a2d2c64469190e34c62e25cd6bc2aee214736427fbe487a7b1

Automatic rule markers: 

```text
// Diagnostic: for every NO instance, is the "cut equation" alone (V1 + E1 with bounds) solvable?
// E1*: q(2p+n-m-1) + r(2s+n-k-1) + 2mu = n*v1 - e1, p+q+r+s=v1.
#include "solver.h"
static bool e1only(int m,int n,int k){
long long N=m+2LL*n+k,E=(long long)n*(m+k+1);
auto VT=balancedTargets(N),ET=balancedTargets(E);
for(auto [v1,dl]:VT)for(auto [e1,De]:ET)
for(int q=0;q<=n;q++)for(int r=0;r<=n;r++)for(int mu=max(0,q+r-n);mu<=min(q,r);mu++)
for(int p=0;p<=m;p++){int s=v1-p-q-r; if(s<0||s>k)continue;
long long lhs=(long long)q*(2*p+n-m-1)+(long long)r*(2*s+n-k-1)+2*mu;
if(lhs==(long long)n*v1-e1) return true;}
return false;
}
int main(int argc,char**argv){
int n1=atoi(argv[1]),n2=atoi(argv[2]),MK=atoi(argv[3]);
long long no=0,e1fail=0;
for(int n=n1;n<=n2;n++){auto core=buildCore(n);
for(int m=1;m<=MK;m++)for(int k=m;k<=MK;k++){
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial\legacy\mehrshad\bahar\mehrshad\famgap.cpp

Lines: 12; SHA256: 6bd7502e1df9cbd58682d866195a5e6e64133e62ee01f15bfa0d7a54946e5197

Automatic rule markers: contains absolute-difference logic or text

```text
#include "solver.h"
// same family as family.cpp (copied)
static bool familyQ1(int m,int n,int k){ long long N=m+2LL*n+k, E=(long long)n*(m+k+1);
for(auto [v1,dl]:balancedTargets(N)) for(auto [e1,De]:balancedTargets(E)){ long long K1=(long long)n*v1-e1;
long long tp=K1+m+1-n; if(tp<0||(tp&1)) continue; long long p=tp/2; if(p>m) continue;
long long R=2LL*n*n-2LL*n+1+De+(long long)n*dl; if(m<R||((m-R)&1)) continue; long long x0=m-p-(m-R)/2; if(x0<0) continue;
long long s=v1-p-1; if(s<0||s>k) continue; long long d=p+2LL*n-1+dl-R, rest=k-s; if(llabs(d)>rest||((rest-d)&1)) continue; return true;} return false; }
int main(int argc,char**argv){ int n=atoi(argv[1]); int B=atoi(argv[2]); auto core=buildCore(n);
// classes (m mod 6, k mod 6) at large m,k: which are YES but not covered (neither Q1 nor mirror)
for(int a=0;a<6;a++){ for(int b=0;b<6;b++){ int m=B+a, k=B+b+ (B/2); // generic middle point
bool f=familyQ1(m,n,k)||familyQ1(k,n,m); bool ex=solveAla(m,n,k,core,nullptr);
printf("%s", !ex?" NO ":(f?" F  ":" ?? ")); } printf("   <- m≡%d, k≡0..5\n",a); } }
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial\legacy\mehrshad\bahar\mehrshad\family.cpp

Lines: 55; SHA256: c4464c40405ed84e2a47cccb2f6494b1cc23c2401145e25f54b6ecd34adc9c42

Automatic rule markers: contains absolute-difference logic or text

```text
// Explicit labeling family "Q1" (and its mirror), constructed by closed formulas:
//   B: b_1 = 1, b_2..b_n = 2        C: all 2         (so q=1, r=0, core pairs (1,2),(2,2),...,(2,2))
//   targets: balanced (v0,v1,v2) of N, (e0,e1,e2) of E;  delta=v0-v2, Delta=e0-e2
//   K1 = n*v1 - e1,  p = (K1+m+1-n)/2,  R = 2n^2-2n+1+Delta+n*delta
//   A: p ones, (m-R)/2 twos, the rest zeros
//   D: s = v1-p-1 ones, d = p+2n-1+delta-R  (#0 - #2 in D)
// Mirror: apply the same to Ala(k,n,m) and swap A<->D, B<->C.
// This program checks, for every (m,n,k) in a range, whether the family applies, builds the labeling,
// verifies it on the graph, and compares with the exact answer.
#include "solver.h"
#include <thread>
#include <atomic>
// returns true and fills L if the Q1 family applies to Ala(m,n,k)
static bool familyQ1(int m,int n,int k,Labeling* out){
long long N=m+2LL*n+k, E=(long long)n*(m+k+1);
for(auto [v1,dl]:balancedTargets(N)) for(auto [e1,De]:balancedTargets(E)){
long long K1=(long long)n*v1-e1;
long long tp=K1+m+1-n; if(tp<0||(tp&1)) continue; long long p=tp/2; if(p>m) continue;
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial\legacy\mehrshad\bahar\mehrshad\family2.cpp

Lines: 44; SHA256: 3734280a6faf4f4c104ed831fcfee967f8bd2e67613417b14ea7f98d7433827f

Automatic rule markers: contains absolute-difference logic or text

```text
// Explicit families F_q (q = number of 1's in B), closed formulas:
//   B: q vertices labeled 1, n-q labeled 2;   C: all labeled 2;  each b_i matched to c_i.
//   targets (v0,v1,v2),(e0,e1,e2) balanced;  delta=v0-v2, Delta=e0-e2;  K1=n*v1-e1
//   p = (K1/q + m + 1 - n)/2,   R_q = 2n^2 - n*q - n + q + Delta + n*delta,   a = R_q/q - p
//   A: p ones, x2=(m-R_q/q)/2 twos, x0=m-p-x2 zeros
//   D: s=v1-p-q ones, d = delta + p - R_q/q + 2n - q  (#0-#2),  w0=(k-s+d)/2, w2=(k-s-d)/2
// Mirror (swap A<->D, B<->C) for the other side.
#include "solver.h"
#include <thread>
#include <atomic>
static bool famQ(int q,int m,int n,int k,Labeling* out){
if(q<1||q>n) return false;
long long N=m+2LL*n+k, E=(long long)n*(m+k+1);
for(auto [v1,dl]:balancedTargets(N)) for(auto [e1,De]:balancedTargets(E)){
long long K1=(long long)n*v1-e1; if(K1%q) continue;
long long tp=K1/q+m+1-n; if(tp<0||(tp&1)) continue; long long p=tp/2; if(p>m) continue;
long long Rq=2LL*n*n-(long long)n*q-n+q+De+(long long)n*dl; if(Rq%q) continue; long long T=Rq/q;
if(m<T||((m-T)&1)) continue; long long x2=(m-T)/2, x0=m-p-x2; if(x0<0||x2<0) continue;
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial\legacy\mehrshad\bahar\mehrshad\family3.cpp

Lines: 50; SHA256: 026344b4d14ea5c6c9195b4ffba533ab873e0e89baa74d5b9476d0407a95b2f5

Automatic rule markers: 

```text
// Family F_q with direct closed formulas (proof = direct edge counting, see report §9):
//   B: q vertices labeled 1, n-q labeled 2;  C: all labeled 2;  b_i -- c_i.
//   For balanced targets (v0,v1,v2) of N and (e0,e1,e2) of E, K1 = n*v1 - e1:
//     x0 = (n*v0 - e2)/q,  p = (K1 + q(m+1-n))/(2q),  x2 = m - p - x0      (labels 0,1,2 in A)
//     s  = v1 - q - p,     w0 = v0 - x0,             w2 = k - s - w0        (labels 1,0,2 in D)
//   If all six are non-negative integers, the labeling is 3-cordial.
//   Mirror: apply to Ala(k,n,m) and swap A<->D, B<->C.
// Usage: family3 n1 n2 [extra]   -> coverage report on the region m <= 2n^2+4n+extra, m <= k <= 2m+60
#include "solver.h"
#include <thread>
#include <atomic>
bool famF(int q,int m,int n,int k,Labeling* out){
long long N=m+2LL*n+k, E=(long long)n*(m+k+1);
for(auto [v1,dl]:balancedTargets(N)) for(auto [e1,De]:balancedTargets(E)){
long long v0=(N-v1+dl)/2, e0=(E-e1+De)/2, e2=E-e1-e0; (void)e0;
long long K1=(long long)n*v1-e1;
long long nx0=(long long)n*v0-e2; if(nx0<0||nx0%q) continue; long long x0=nx0/q;
long long tp=K1+(long long)q*(m+1-n); if(tp<0||tp%(2*q)) continue; long long p=tp/(2*q);
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial\legacy\mehrshad\bahar\mehrshad\famreport.cpp

Lines: 46; SHA256: 515c7f28ab57ff3501bb56ed031d49936cdebfdd15b3fab8cb4128c6355eb8ae

Automatic rule markers: 

```text
// Report fragments for the explicit family F_q:
//   report/frag/famcov.html     coverage table
//   report/frag/famexample.html worked example with all numbers
#define FAMILY_LIB
#include "family3.cpp"
int main(){
FILE* f=fopen("report/frag/famcov.html","w");
fprintf(f,"<table class=\"t\"><tr><th>n</th><th>T = 2n²+4n</th><th>گراف‌های ۳-کوردیال در 1≤m≤k≤150</th><th>برچسب با فرمول F<sub>q</sub></th><th>درصد</th>"
"<th>بازه‌ی T≤m≤T+36، m≤k≤3m: ۳-کوردیال‌های بدون فرمول</th></tr>\n");
for(int n=1;n<=24;n++){ auto core=buildCore(n);
atomic<long long> yes(0),fam(0),bad(0); atomic<int> nx(1); vector<thread> th;
for(int t=0;t<28;t++) th.emplace_back([&]{ for(;;){ int m=nx++; if(m>150) break; for(int k=m;k<=150;k++){ Labeling L;
bool fm=famAll(m,n,k,&L,nullptr,nullptr); if(fm){ fam++; yes++; if(!verifyLabeling(m,n,k,L)) bad++; } else if(solveAla(m,n,k,core,nullptr)) yes++; } } });
for(auto&x:th)x.join();
int T=2*n*n+4*n; atomic<long long> unc(0),tot(0); atomic<int> nx2(T); vector<thread> th2;
for(int t=0;t<28;t++) th2.emplace_back([&]{ for(;;){ int m=nx2++; if(m>T+36) break; for(int k=m;k<=3*m;k++){
if(famAll(m,n,k,nullptr,nullptr,nullptr)) { tot++; continue; } if(solveAla(m,n,k,core,nullptr)){ unc++; tot++; } } } });
for(auto&x:th2)x.join();
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial\legacy\mehrshad\bahar\mehrshad\farcrit.cpp

Lines: 26; SHA256: 3e1a292b8f3ffa8588f657836f95627046650031bdf044b1ca9ae87914a31360

Automatic rule markers: 

```text
// Candidate far-regime criterion (r=0 route, divisor form):
//   YES  <=>  exists balanced targets (v1,e1) and q in [1,n] with
//             K1 = n*v1 - e1,  q | K1,  j = K1/q,  j ≡ n-m-1 (mod 2),  n-m-1 <= j <= n+m-1,
//             p=(j+m-n+1)/2,  s = v1-p-q in [0,k].
// Compare with the exact solver for k >= 2m+T; report smallest T per n with no disagreement.
#include "solver.h"
static bool farCrit(int m,int n,int k){
long long N=m+2LL*n+k,E=(long long)n*(m+k+1);
for(auto [v1,dl]:balancedTargets(N))for(auto [e1,De]:balancedTargets(E)){
long long K1=(long long)n*v1-e1;
for(int q=1;q<=n;q++){ if(K1%q)continue; long long j=K1/q;
if(((j-(n-m-1))%2+2)%2)continue; if(j<n-m-1||j>n+m-1)continue;
long long p=(j+m-n+1)/2, s=v1-p-q; if(s<0||s>k)continue; return true;}
}
return false;
}
int main(int argc,char**argv){
int n1=atoi(argv[1]),n2=atoi(argv[2]),MM=atoi(argv[3]),KK=atoi(argv[4]);
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial\legacy\mehrshad\bahar\mehrshad\findno.cpp

Lines: 7; SHA256: 4755195577121ef7ae47bc1e724f7b3d4cf116d6a2582086cf2e26ae381d3001

Automatic rule markers: 

```text
// For each n in [n1,n2], exhibit one explicit NO instance (m,n,k) (searching small m, large k).
#include "solver.h"
int main(int argc,char**argv){ int n1=atoi(argv[1]),n2=atoi(argv[2]);
for(int n=n1;n<=n2;n++){ auto core=buildCore(n); bool found=false;
for(int m=1;m<=6&&!found;m++) for(int k=3000;k<3006&&!found;k++) if(!solveAla(m,n,k,core,nullptr)){ printf("n=%d: NO at (m,k)=(%d,%d)\n",n,m,k); found=true; }
for(int m=1;m<=60&&!found;m++) for(int k=m;k<=300&&!found;k++) if(!solveAla(m,n,k,core,nullptr)){ printf("n=%d: NO at (m,k)=(%d,%d)\n",n,m,k); found=true; }
if(!found) printf("n=%d: no NO found in search\n",n); fflush(stdout);} }
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial\legacy\mehrshad\bahar\mehrshad\ftail.cpp

Lines: 16; SHA256: 16319e0cef8785e0f3ebf2cfb9196c0bccad5d19b2bcc70c713b5b5ba028cce4

Automatic rule markers: 

```text
// In the tail (k -> infinity) the family F_q works iff (I1) q | n v0 - e2, (I2) q | K1 and K1/q ≡ m+1-n (mod 2),
// and x2 >= 0 :  m >= p + x0  with p=(K1/q+m+1-n)/2, x0=(n v0-e2)/q.  (s,w0,w2 >= 0 automatically for large k)
// Compare with the divisor criterion D (true tail status for m>=n by Conjecture B / verified) : for which m does
// "some F_q works" == D ?  Report per n the largest m where D holds but no F_q works.
#include "solver.h"
int main(int argc,char**argv){ int n1=atoi(argv[1]),n2=atoi(argv[2]);
for(int n=n1;n<=n2;n++){ int MM=(2*n*n+n+2)/3+2*n+10; long long lastGap=-1; long long gaps=0;
for(int m=n;m<=MM;m++) for(int t=0;t<3;t++){ long long k=6000000+t,N=m+2LL*n+k,E=(long long)n*(m+k+1);
bool D=false,F=false;
for(auto [v1,dl]:balancedTargets(N)) for(auto [e1,De]:balancedTargets(E)){ long long K1=(long long)n*v1-e1;
long long v0=(N-v1+dl)/2, e0=(E-e1+De)/2, e2=E-e1-e0; long long X0=(long long)n*v0-e2;
if(K1==0) D=true;
for(int q=1;q<=n;q++){ if(K1%q) continue; long long j=K1/q; if(((j-(n-m-1))%2+2)%2) continue; if(j<=n+m-1) D=true;
if(X0%q==0){ long long p=(j+m+1-n)/2, x0=X0/q; if(p>=0 && m>=p+x0) F=true; } } }
if(D&&!F){ gaps++; lastGap=m; } }
printf("n=%2d: cases where D holds but no F_q works: %lld, last such m=%lld (M(n)=%d, n^2=%d)\n",n,gaps,lastGap,2*n*n+11*n+9,n*n); } }
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial\legacy\mehrshad\bahar\mehrshad\liftbase.cpp

Lines: 15; SHA256: 2933b7f62eb06a3458b1f2096a7c83cb064e39f2ae4c12449a7edea02448b2bd

Automatic rule markers: 

```text
// Which (m,k) in a small box have a witness with q=0 and r=0 (liftable in both m and k)?
#include "solver.h"
int main(int argc,char**argv){ int n=atoi(argv[1]),B=atoi(argv[2]);
auto core=buildCore(n); vector<CoreEntry> c0; for(auto&e:core) if(e.q==0&&e.r==0) c0.push_back(e);
vector<CoreEntry> cq; for(auto&e:core) if(e.q==0) cq.push_back(e);
vector<CoreEntry> cr; for(auto&e:core) if(e.r==0) cr.push_back(e);
printf("n=%d   legend: B = q=r=0 witness, Q = only q=0, R = only r=0, y = yes (other), . = NO\n     k:",n);
for(int k=1;k<=B;k++)printf("%2d",k%100); printf("\n");
for(int m=1;m<=B;m++){ printf("m=%3d ",m); for(int k=1;k<=B;k++){ Witness w; char ch='.';
if(solveAla(m,n,k,c0,&w)){ ch='B'; if(!verifyLabeling(m,n,k,buildLabeling(w))) ch='!'; }
else if(solveAla(m,n,k,cq,nullptr)&&solveAla(m,n,k,cr,nullptr)) ch='2';
else if(solveAla(m,n,k,cq,nullptr)) ch='Q'; else if(solveAla(m,n,k,cr,nullptr)) ch='R';
else if(solveAla(m,n,k,core,nullptr)) ch='y';
printf(" %c",ch);} printf("\n"); }
}
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial\legacy\mehrshad\bahar\mehrshad\line.cpp

Lines: 9; SHA256: 9f49649bc83e8275f608ce7ef6548af3e3c295c8076a3ae15e5047b2252e088e

Automatic rule markers: 

```text
// Exact status along the line k = 2m + c, m even (far-parity classes), up to m<=MM.
#include "solver.h"
#include <thread>
#include <atomic>
int main(int argc,char**argv){ int n=atoi(argv[1]),c=atoi(argv[2]),MM=atoi(argv[3]); auto core=buildCore(n);
vector<char> no(MM+1,0); atomic<int> nx(1); vector<thread> th;
for(int t=0;t<28;t++) th.emplace_back([&]{ for(;;){int m=nx++; if(m>MM)break; int k=2*m+c; if(k<1)continue; no[m]=!solveAla(m,n,k,core,nullptr);} });
for(auto&x:th)x.join();
for(int r=0;r<6;r+=2){ printf("n=%d line k=2m%+d, m≡%d (mod 6): NO at m =",n,c,r); int cnt=0,last=0; for(int m=1;m<=MM;m++) if(m%6==r&&no[m]){cnt++; last=m; if(cnt<=40)printf(" %d",m);} printf("%s  (#NO=%d, last=%d)\n",cnt>40?" ...":"",cnt,last);} }
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial\legacy\mehrshad\bahar\mehrshad\lineperiod.cpp

Lines: 34; SHA256: 58625a39f07253063ac35e100b6fa8860202b4d668b1938d38aac3e8228d75b0

Automatic rule markers: contains absolute-difference logic or text, contains addition-mod-3 expression

```text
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
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial\legacy\mehrshad\bahar\mehrshad\linewit.cpp

Lines: 6; SHA256: 262173b7b8e37e054b262892acd100ee55a16ff8b93e7631d3ed8aba7a3a0713

Automatic rule markers: 

```text
#include "solver.h"
int main(int argc,char**argv){ int n=atoi(argv[1]),c=atoi(argv[2]),m1=atoi(argv[3]),m2=atoi(argv[4]); auto core=buildCore(n);
map<string,int> types;
for(int m=m1;m<=m2;m+=2){ int k=2*m+c; Witness w; if(!solveAla(m,n,k,core,&w)) continue;
char buf[200]; snprintf(buf,200,"q=%d r=%d mu=%d b=%d c=%d X=%d",w.q,w.r,w.mu,w.b,w.c,w.X); types[buf]++; }
for(auto&[s,c]:types) printf("%5d  %s\n",c,s.c_str()); }
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial\legacy\mehrshad\bahar\mehrshad\loweredge.cpp

Lines: 11; SHA256: 7daf25ac63b8d2ec9d22d64034660099b52a8f3a3c62171e4e015d5b096ebcbd

Automatic rule markers: contains addition-mod-3 expression

```text
#define FAMILY_LIB
#include "family3.cpp"
// Zone class (n≡3,5 mod 6, m even, k odd, N≡E≡0): for lines k = 2m + c with c <= ctop (ctop=-n for n≡3, -1 for n≡5),
// does the explicit family F_q (or mirror) label every point with m >= mstart?  Report the smallest m from which
// all points on lines c in [ctop-60, ctop] are covered.
int main(){ for(int n: {9,11,15,17,21,23,27,29,33,35}){ int ctop=(n%6==3)?-n:-1; long long worst=0, cnt=0;
for(int c=ctop-60;c<=ctop;c+=6){ // lines in the class: need c odd and 3m+2n+c ≡ 0 (mod 3) -> c ≡ -2n (mod 3); c step 6 keeps class
if(((2*n+c)%3+3)%3) continue;
long long lastFail=0; for(long long m=2;m<=6000;m+=2){ long long k=2*m+c; if(k<1) continue; if(!famAll((int)m,n,(int)k,nullptr,nullptr,nullptr)) lastFail=m; cnt++; }
worst=max(worst,lastFail); }
printf("n=%d ctop=%d: family covers all points on lines c in [ctop-60, ctop] for m > %lld\n",n,ctop,worst); } }
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial\legacy\mehrshad\bahar\mehrshad\loweredge2.cpp

Lines: 16; SHA256: 0748d48d4063edc13a121d9f5fb090f1bb46d1174ab07730142e135a5ff2553a

Automatic rule markers: 

```text
// Theorem 24 check: zone class (n≡3,5 mod 6, m even, k odd, N≡E≡0 mod 3).
//  n≡3: q=n/3, J=2n-1, range 5n-2<=k<=2m-n ;  n≡5: q=(2n-1)/3, J=n, range 2n+1<=k<=2m-1.
// Mirror of F_q: in D: x0=J zeros, p=(J+k+1-n)/2 ones, rest twos; in A: s=N/3-q-p ones, w0=N/3-J zeros, rest twos;
// B: all 2 except... (mirror: C gets q ones and n-q twos, B all 2).  Build and verify on the graph.
#include "solver.h"
int main(){ long long tested=0,bad=0;
for(int n=3;n<=47;n+=2){ if(n%6==1) continue; int q,J; if(n%6==3){ q=n/3; J=2*n-1; } else { q=(2*n-1)/3; J=n; }
for(int m=2;m<=260;m+=2) for(int k=1;k<=2*m;k+=2){ long long N=m+2LL*n+k,E=(long long)n*(m+k+1); if(N%3||E%3) continue;
bool inR = (n%6==3)? (k>=5*n-2 && k<=2*m-n) : (k>=2*n+1 && k<=2*m-1); if(!inR) continue;
long long v=N/3; long long p=(J+k+1-n)/2, x0=J, x2=k-p-x0, s=v-q-p, w0=v-J, w2=m-s-w0;
tested++; if(x2<0||s<0||w0<0||w2<0){ bad++; if(bad<5) printf("negative n=%d m=%d k=%d\n",n,m,k); continue; }
Labeling L; L.D.assign(x0,0); L.D.insert(L.D.end(),p,1); L.D.insert(L.D.end(),x2,2);   // D = "A" of mirrored family
L.A.assign(w0,0); L.A.insert(L.A.end(),s,1); L.A.insert(L.A.end(),w2,2);
L.C.assign(n,2); for(int i=0;i<q;i++) L.C[i]=1; L.B.assign(n,2);
if(!verifyLabeling(m,n,k,L)){ bad++; if(bad<5) printf("verify fail n=%d m=%d k=%d\n",n,m,k);} } }
printf("tested=%lld failures=%lld\n",tested,bad); }
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial\legacy\mehrshad\bahar\mehrshad\m0calc.cpp

Lines: 10; SHA256: b788087ea62508ed520c97af5c250243ee97d508bdf788947a5b2d0deba40f04

Automatic rule markers: 

```text
#include <bits/stdc++.h>
typedef long double LD;
static LD Bm(int n,long long m){ LD K1=(LD)n*(2*n-1)/3, best=-1e30;
for(int r=1;r<=n;r+=2) for(int q=r+1;q<=n;q++){ LD W=2*n-q-r, mu=r, den=(LD)r*(2*n+2*q-4*r);
LD al=(W*(3*q-4*r)-3.0L*q*(q-r))/den;
LD be=(6.0L*(q-r)*(2*(n-r)*W+2*(n-q-r+mu)-K1-(LD)(q+r)*(1-n)) - W*(6*K1+6.0L*q*(1-n)+2.0L*r*(3-7*n)+12.0L*r*(q+r)-12*mu))/(2*den);
LD ga=(-3*K1+3.0L*q*(n-1)+(LD)r*(7*n-3)-6.0L*r*(q+r)+6*mu)/r;
best=std::max(best,std::min(al*m+be,(LD)(3*q-4*r)/r*m+ga)); } return best; }
int main(){ for(int n: {3,5}){ long long last=-1; for(long long m=1;m<=100000;m++) if(Bm(n,m)>=2*m+7*n) last=m;
printf("n=%d: B(m) < 2m+7n for all m > %lld   (B(10)=%.2Lf, B(100)=%.2Lf)\n",n,last,Bm(n,10),Bm(n,100)); } }
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial\legacy\mehrshad\bahar\mehrshad\m1test.cpp

Lines: 6; SHA256: d7e1b3a9386229ff4fd5a84cc4bb56f2da7fcd901a2fea9f7efa5731cd0c9f0b

Automatic rule markers: 

```text
#include "solver.h"
// Claim: n>=15, 3∤n, m=1, k>=Kr(1,n), and k≡0 (mod 3) if n≡1 (mod 3), k≡2 (mod 3) if n≡2 (mod 3)  =>  NO.
int main(){ long long tot=0,bad=0; for(int n=15;n<=40;n++){ if(n%3==0) continue; auto core=buildCore(n);
long long Kr=6LL*n+2+6LL*n*n+10LL*n+6; int t=(n%3==1)?0:2;
for(long long k=Kr;k<Kr+40;k++){ if(k%3!=t) continue; tot++; if(solveAla(1,n,(int)k,core,nullptr)){ bad++; printf("counterexample n=%d k=%lld\n",n,k);} } }
printf("tested %lld, counterexamples %lld\n",tot,bad); }
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial\legacy\mehrshad\bahar\mehrshad\midtest.cpp

Lines: 12; SHA256: 84b804cd622dde45041ea4db2e839011551129503037375997edcc746c05ada0

Automatic rule markers: 

```text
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
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial\legacy\mehrshad\bahar\mehrshad\n2cert.cpp

Lines: 20; SHA256: b8e5083953eb566dd1978788998a15796d1284032d9474578d8d837d3b3967af

Automatic rule markers: 

```text
// Hand-checkable certificate for Theorem (n=2 always 3-cordial):
//  (a) row bases: for m=1..5 and each residue t of k mod 3, a labeling with r=0 (C has no label 1) -> lifts by L1
//  (b) every (m,k) in the box [1,9]^2 with an explicit labeling
// Output: report/frag/n2cert.html ; also prints the zone-bound m0 for n=3,5.
#include "solver.h"
static string lab(const vector<int>& v){ string s; for(int x:v) s+=char('0'+x); return s.empty()?"—":s; }
static string pairs(const Labeling& L){ string s; for(size_t i=0;i<L.B.size();i++){ if(i) s+=" "; s+="("; s+=char('0'+L.B[i]); s+=","; s+=char('0'+L.C[i]); s+=")"; } return s; }
int main(){ int n=2; auto core=buildCore(n); vector<CoreEntry> cR0; for(auto&e:core) if(e.r==0) cR0.push_back(e);
FILE* f=fopen("report/frag/n2cert.html","w");
fprintf(f,"<h4>الف) پایه‌های سطری (C بدون برچسب ۱؛ با L1 به k+3, k+6, … بالا می‌روند)</h4><table class=\"t lab\"><tr><th dir=ltr>(m,k)</th><th>A</th><th>زوج‌ها</th><th>D</th><th>رأس‌ها</th><th>یال‌ها</th></tr>\n");
for(int m=1;m<=5;m++) for(int t=0;t<3;t++){ for(int k=1;k<=12;k++){ if(k%3!=t) continue; Witness w; if(!solveAla(m,n,k,cR0,&w)) continue;
auto L=buildLabeling(w); array<int,3> vc,ec; bool ok=verifyLabeling(m,n,k,L,&vc,&ec);
fprintf(f,"<tr><td dir=ltr>(%d,%d)</td><td dir=ltr class=mono>%s</td><td dir=ltr class=mono>%s</td><td dir=ltr class=mono>%s</td><td dir=ltr>(%d,%d,%d)</td><td dir=ltr>(%d,%d,%d)%s</td></tr>\n",
m,k,lab(L.A).c_str(),pairs(L).c_str(),lab(L.D).c_str(),vc[0],vc[1],vc[2],ec[0],ec[1],ec[2],ok?"":" !!"); break; } }
fprintf(f,"</table>\n<h4>ب) همه‌ی گراف‌های مربع 1 ≤ m ≤ k ≤ 9</h4><table class=\"t lab\"><tr><th dir=ltr>(m,k)</th><th>A</th><th>زوج‌ها</th><th>D</th><th>رأس‌ها</th><th>یال‌ها</th></tr>\n");
int bad=0; for(int m=1;m<=9;m++) for(int k=m;k<=9;k++){ Witness w; if(!solveAla(m,n,k,core,&w)){ fprintf(f,"<tr><td>(%d,%d)</td><td colspan=5>!! NO</td></tr>",m,k); bad++; continue; }
auto L=buildLabeling(w); array<int,3> vc,ec; bool ok=verifyLabeling(m,n,k,L,&vc,&ec); if(!ok) bad++;
fprintf(f,"<tr><td dir=ltr>(%d,%d)</td><td dir=ltr class=mono>%s</td><td dir=ltr class=mono>%s</td><td dir=ltr class=mono>%s</td><td dir=ltr>(%d,%d,%d)</td><td dir=ltr>(%d,%d,%d)%s</td></tr>\n",
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial\legacy\mehrshad\bahar\mehrshad\paritytable.cpp

Lines: 11; SHA256: 6649d86e22379f0e8d8b61270e27ed36765e1d41262cf4258dc1e2b9b2691317

Automatic rule markers: contains addition-mod-3 expression

```text
// Verify: "every balanced target has e1 !≡ v1 (mod 2)"  <=>  N≡E≡0 (mod 3) and N !≡ E (mod 2),
// and the explicit congruences for the global-parity and far-parity families.
#include "solver.h"
static bool blocked(long long N,long long E){ for(auto [v1,dl]:balancedTargets(N))for(auto [e1,De]:balancedTargets(E)) if(((e1-v1)%2+2)%2==0) return false; return true; }
int main(){ long long bad=0,cnt=0;
for(int n=1;n<=60;n++)for(int m=1;m<=60;m++)for(int k=1;k<=60;k++){ long long N=m+2*n+k,E=(long long)n*(m+k+1);
bool b=blocked(N,E), f=(N%3==0&&E%3==0&&(N-E)%2!=0); if(b!=f)bad++; cnt++;
if(n%2==1&&m%2==0){ // global (k even) and far (k odd) families
bool formula = (n%6==3 && (m+k)%3==0) || (n%6==5 && (m+k)%3==2);
if(b!=formula) bad++; } }
printf("checked %lld triples, disagreements: %lld\n",cnt,bad); }
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial\legacy\mehrshad\bahar\mehrshad\probe.cpp

Lines: 8; SHA256: 41c4065f96ce1f5624dbd091feec4caec7beba35ce46cd19dbbbaf24d8b462b3

Automatic rule markers: 

```text
#include "solver.h"
int main(int argc,char**argv){int m=atoi(argv[1]),n=atoi(argv[2]),k=atoi(argv[3]);auto core=buildCore(n);Witness w;
bool y=solveAla(m,n,k,core,&w); printf("m=%d n=%d k=%d : %s\n",m,n,k,y?"YES":"NO");
if(y){printf(" p=%d q=%d r=%d s=%d | a=%d b=%d c=%d d=%d | mu=%d beta=%d gamma=%d X=%d\n",w.p,w.q,w.r,w.s,w.a,w.b,w.c,w.d,w.mu,w.beta,w.gamma,w.X);
auto L=buildLabeling(w); array<int,3> vc,ec; bool ok=verifyLabeling(m,n,k,L,&vc,&ec);
printf(" verified=%d  V=(%d,%d,%d) E=(%d,%d,%d)\n",ok,vc[0],vc[1],vc[2],ec[0],ec[1],ec[2]);}
long long N=m+2LL*n+k,E=(long long)n*(m+k+1); printf(" N=%lld E=%lld targets:",N,E);
for(auto [v1,dl]:balancedTargets(N))for(auto [e1,De]:balancedTargets(E))printf(" (v1=%d,dl=%d,e1=%d,De=%d,K1=%lld)",v1,dl,e1,De,(long long)n*v1-e1); printf("\n");}
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial\legacy\mehrshad\bahar\mehrshad\README.md

Lines: 41; SHA256: 0425e19a1dcf656a80c5be4e4d9a07605ecaa91ee6f21058274434f89b13132f

Automatic rule markers: 

```text
# گراف علا با هسته‌ی تطابق (t = 1) — برچسب‌گذاری ۳-کوردیال
خروجی اصلی: `Ala_t1_3cordial_fa.pdf` (گزارش فارسی با قضیه‌ها، اثبات‌ها، دسته‌بندی و برچسب‌ها).
## کامپایل (همه ++C)
در Git-bash حتماً `-static` بزنید، وگرنه DLLِ `libstdc++` اشتباه (از mingw64 گیت) بارگذاری می‌شود:
```
g++ -O2 -static -std=c++17 -pthread <file>.cpp -o <file>.exe
```
## برنامه‌ها
| فایل | کار |
|---|---|
| `solver.h` | حل‌کننده‌ی دقیقِ قضیه‌ی مشخصه + ساخت برچسب + راستی‌آزمایی روی گراف |
| `probe.cpp` | `probe.exe m n k` → هست/نیست + برچسب‌گذاری |
| `validate.cpp` | مقایسه با جست‌وجوی جامع مستقل (`validate.exe 7 12`) |
| `scan.cpp` | فهرست «نیست»ها: `scan.exe n1 n2 MK` |
| `test_lifts.cpp` | آزمون لم‌های بالابری |
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial\legacy\mehrshad\bahar\mehrshad\report.cpp

Lines: 92; SHA256: 3360a427add78d94b40c01d4030c1f1dc90d0dd5bfaee1b353bffdd4f0cdff18

Automatic rule markers: contains absolute-difference logic or text

```text
// Generates HTML/SVG fragments for the Persian PDF report:
//   frag/grid_n<N>.svg      status picture 1<=m,k<=60 (YES light, NO dark)
//   frag/examples.html      explicit labelings of sample graphs (verified)
//   frag/bases_n1.html      the 9 base labelings (q=r=0) proving n=1
//   frag/bases_n2.html      cone / row bases used for n=2
//   frag/counts.html        number of NO cases per n (1<=m<=k<=60)
//   labelings_all.txt       explicit verified labelings for all YES cases, n<=8, 1<=m<=k<=15
#include "solver.h"
#include <thread>
#include <atomic>
static string labStr(const vector<int>& v){ string s; for(size_t i=0;i<v.size();i++){ s+=char('0'+v[i]); } return s; }
static string pairsStr(const Labeling& L){ string s; for(size_t i=0;i<L.B.size();i++){ if(i) s+=" "; s+="("; s+=char('0'+L.B[i]); s+=","; s+=char('0'+L.C[i]); s+=")"; } return s; }
static string cnt(const vector<int>& v){ int c[3]={0,0,0}; for(int x:v)c[x]++; char b[64]; snprintf(b,64,"(%d,%d,%d)",c[0],c[1],c[2]); return b; }
template<class F> void parfor(int lo,int hi,F f){ int T=28; atomic<int> nx(lo); vector<thread> th;
for(int t=0;t<T;t++) th.emplace_back([&]{ for(;;){int i=nx++; if(i>hi)break; f(i);} }); for(auto&x:th)x.join(); }
int main(){
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial\legacy\mehrshad\bahar\mehrshad\rfront.cpp

Lines: 9; SHA256: 50973b241a9a5b8bef50c655fcae12d6320f2162ebf70425b7c08c7f795ef273

Automatic rule markers: 

```text
// For each n and m: largest k (<=KK) such that a witness with r>=1 exists; print k-2m.
#include "solver.h"
int main(int argc,char**argv){
int n1=atoi(argv[1]),n2=atoi(argv[2]),KK=atoi(argv[3]);
for(int n=n1;n<=n2;n++){ auto core=buildCore(n); vector<CoreEntry> c1; for(auto&e:core) if(e.r>=1) c1.push_back(e);
printf("n=%2d:",n); int worst=-1000;
for(int m=1;m<=KK/3;m+=(m<20?1:7)){ int best=-1; for(int k=KK;k>=m;k--) if(solveAla(m,n,k,c1,nullptr)){best=k;break;}
printf(" m%d:%d",m,best-2*m); worst=max(worst,best-2*m);} printf("  | max(k-2m)=%d\n",worst); fflush(stdout);}
}
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial\legacy\mehrshad\bahar\mehrshad\scan.cpp

Lines: 10; SHA256: 05b67e238de77e069aa1b7941dd75033e03d994c05837a2ddabfcc250c4cb882

Automatic rule markers: 

```text
// Scan: print NO cases for n in [n1,n2], 1<=m,k<=MK (full square, not only m<=k).
#include "solver.h"
int main(int argc,char**argv){
int n1=atoi(argv[1]), n2=atoi(argv[2]), MK=atoi(argv[3]);
for(int n=n1;n<=n2;n++){ auto core=buildCore(n);
for(int m=1;m<=MK;m++)for(int k=m;k<=MK;k++){ Witness w;
if(!solveAla(m,n,k,core,&w)) printf("NO m=%d n=%d k=%d\n",m,n,k);
else if(!verifyLabeling(m,n,k,buildLabeling(w))) printf("BADWITNESS m=%d n=%d k=%d\n",m,n,k);
} fflush(stdout);}
}
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial\legacy\mehrshad\bahar\mehrshad\shape.cpp

Lines: 19; SHA256: e170767b6fa762d2bcad91602d1551ce3aab0f469babc8ddeaa4cddf33f88e72

Automatic rule markers: 

```text
// Reads NO lines (m<=k), removes the parity family, reports geometry per n.
#include <bits/stdc++.h>
using namespace std;
bool parityFam(int m,int n,int k){ if(m%2||k%2||n%2==0)return false;
if(n%6==3) return (m+k)%6==0; if(n%6==5) return (m+k)%6==2; return false;}
int main(int argc,char**argv){
map<int,vector<array<int,2>>> rest; map<int,int> par; string line;
int MK=atoi(argv[1]);
while(getline(cin,line)){int m,n,k; if(sscanf(line.c_str(),"NO m=%d n=%d k=%d",&m,&n,&k)!=3)continue;
if(parityFam(m,n,k))par[n]++; else rest[n].push_back({m,k});}
for(int n=1;n<=40;n++){ if(!rest.count(n)&&!par.count(n))continue;
// check parity family completeness: every parity-family member in range should be NO
int expect=0; for(int m=1;m<=MK;m++)for(int k=m;k<=MK;k++)if(parityFam(m,n,k))expect++;
auto&v=rest[n]; double minr=1e9; int minkm=1e9, maxm=0; array<int,2> arg{0,0};
for(auto&x:v){ if(x[1]-2*x[0]<minkm){minkm=x[1]-2*x[0];arg=x;} maxm=max(maxm,x[0]);}
printf("n=%2d parityNO=%4d (expected %4d)  other=%4d  min(k-2m)=%4d at (m=%d,k=%d)  max m=%d\n",
n,par[n],expect,(int)v.size(),v.empty()?0:minkm,arg[0],arg[1],maxm);
}
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial\legacy\mehrshad\bahar\mehrshad\solver.h

Lines: 169; SHA256: 800190d6e00b971d1405c9f96e78d82942a536353e750f9ffe07e6ef994f60ff

Automatic rule markers: contains absolute-difference logic or text

```text
// Exact, fast decision procedure for 3-equitable labeling of Ala(m, matching, k)  (t = 1).
//
// Encoding of a colour f in {0,1,2}:  sigma = +1 (f=0), 0 (f=1), -1 (f=2).
// Edge label |f(u)-f(v)| = 1  <=> exactly one endpoint has f=1  (cut of S = f^{-1}(1)).
// e0 - e2 = sum_{edges, both !=1} sigma*sigma'  +  #(edges with both endpoints =1).
//
// Per layer:  A: p = #1, a = #0 - #2 ;  B: q, b ;  C: r, c ;  D: s, d.
// Core (perfect matching b_i c_i):  mu = #(1,1) pairs,  L = n-q-r+mu  pairs with both != 1,
//   beta/gamma = sigma-sum of the B/C ends of those L pairs,  X = sum sigma*sigma' over them.
//
//   v1 = p+q+r+s,   v0-v2 = a+b+c+d
//   e1 = n(p+s) + (m+1)q + (k+1)r - 2 e(S),     e(S) = pq + rs + mu
//   e0-e2 = ab + cd + X + e(S)
#pragma once
#include <bits/stdc++.h>
using namespace std;
struct Witness {            // full parameter set of a solution
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial\legacy\mehrshad\bahar\mehrshad\stripno.cpp

Lines: 86; SHA256: 5dd4ecf2329c7f04fd49289ab2b5b34ff54c15c37677a1beeccac5f950861840

Automatic rule markers: 

```text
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
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial\legacy\mehrshad\bahar\mehrshad\t3explore.cpp

Lines: 23; SHA256: 57a348693e3309a1fcb1eae8f88019ce224140e2ea25c5e63be5611d1024234f

Automatic rule markers: contains absolute-difference logic or text

```text
// Explore: when T1 holds (q,p from the divisor condition) and m >= n, which restricted shapes of the
// T3 solution always exist?  Shapes tested:
//  S1: b = -(n-q)  (all non-1 vertices of B labeled 2)
//  S2: S1 and c in {-n, -n+2, n-2, n}
//  S3: S1 and X = extreme (min or max of its range)
//  S4: b = -(n-q), c = -n+2z (any), gamma = c + q*sign... (any), X any, a any  == S1
#include "solver.h"
struct Sol{ bool any=false,s1=false,s2=false; };
static void t3(int n,int m,int q,int p,int dl,int De,Sol& S){
int L=n-q, u=m-p;
for(int b=-(n-q);b<=n-q;b+=2) for(int c=-n;c<=n;c+=2) for(int g=c-q;g<=c+q;g+=2){ if(abs(g)>L) continue;
int lo=abs(b+g)-L, hi=L-abs(b-g);
for(int X=lo;X<=hi;X+=4){ long long rhs=De-X-(long long)p*q+(long long)c*(b+c-dl); bool ok=false;
if(b!=c){ if(rhs%(b-c)==0){ long long a=rhs/(b-c); ok = llabs(a)<=u && ((a-u)%2==0); } } else ok=(rhs==0);
if(!ok) continue; S.any=true; if(b==-(n-q)){ S.s1=true; if(c==-n||c==-n+2||c==n-2||c==n) S.s2=true; } } } }
int main(int argc,char**argv){ int n1=atoi(argv[1]),n2=atoi(argv[2]); long long cases=0,c1=0,c2=0;
for(int n=n1;n<=n2;n++){ int MM=(2*n*n+n+2)/3+2*n+10; long long base=6000000;
for(int m=n;m<=MM;m++) for(int t=0;t<3;t++){ long long k=base+t, N=m+2LL*n+k, E=(long long)n*(m+k+1);
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial\legacy\mehrshad\bahar\mehrshad\t3min.cpp

Lines: 16; SHA256: 00a5753a1cdb2ce63b749cb2b75e94f89a4afa57e25395335f0097c2ebb5ebd6

Automatic rule markers: contains absolute-difference logic or text

```text
// For m >= n and the tail in a YES class, is T3 solvable with the q that gives the MINIMAL quotient J (per target)?
#include "solver.h"
static bool t3(int n,int m,int q,int p,int dl,int De){ int L=n-q,u=m-p;
for(int b=-(n-q);b<=n-q;b+=2) for(int c=-n;c<=n;c+=2) for(int g=c-q;g<=c+q;g+=2){ if(abs(g)>L) continue; int lo=abs(b+g)-L,hi=L-abs(b-g);
for(int X=lo;X<=hi;X+=4){ long long rhs=De-X-(long long)p*q+(long long)c*(b+c-dl);
if(b!=c){ if(rhs%(b-c)) continue; long long a=rhs/(b-c); if(llabs(a)<=u&&((a-u)%2==0)) return true; } else if(rhs==0) return true; } }
return false; }
int main(int argc,char**argv){ int n1=atoi(argv[1]),n2=atoi(argv[2]); long long cases=0,fail=0,failAll=0;
for(int n=n1;n<=n2;n++){ int MM=(2*n*n+n+2)/3+2*n+10;
for(int m=n;m<=MM;m++) for(int t=0;t<3;t++){ long long k=6000000+t,N=m+2LL*n+k,E=(long long)n*(m+k+1);
bool anyT1=false, okMin=false, okAny=false;
for(auto [v1,dl]:balancedTargets(N)) for(auto [e1,De]:balancedTargets(E)){ long long K1=(long long)n*v1-e1; if(K1<=0) continue;
int bestq=-1; for(int q=n;q>=1;q--){ if(K1%q) continue; long long j=K1/q; if(((j-(n-m-1))%2+2)%2) continue; if(j>n+m-1) continue; bestq=q; break; }
if(bestq<0) continue; anyT1=true; int p=(int)((K1/bestq-n+m+1)/2); if(t3(n,m,bestq,p,dl,De)) okMin=true; }
if(!anyT1) continue; cases++; if(!okMin){ fail++; if(fail<8) printf("min-q fails: n=%d m=%d t=%d\n",n,m,t);} } }
printf("cases with D true (m>=n): %lld ; min-J choice fails in %lld\n",cases,fail); }
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial\legacy\mehrshad\bahar\mehrshad\t3shape.cpp

Lines: 30; SHA256: 0796ab42d0ba15f9a3234d8defd509c97823b0e6317e33966c17b0ec2d33c3d6

Automatic rule markers: contains absolute-difference logic or text

```text
// For the max-q choice (m >= n, tail class YES by D), test which restricted solution shapes of T3 always exist.
// T3: a(b-c) = De - X - pq + c(b+c-dl), |a|<=u=m-p, a≡u; b≡n-q |b|<=n-q; c≡n |c|<=n; gamma, X per Lemma 5 (r=mu=0).
#include "solver.h"
struct Found{ bool any=false; bool shape[8]={}; };
static void t3(int n,int m,int q,int p,int dl,int De,Found& F){ int L=n-q,u=m-p;
for(int b=-(n-q);b<=n-q;b+=2) for(int c=-n;c<=n;c+=2) for(int g=c-q;g<=c+q;g+=2){ if(abs(g)>L) continue; int lo=abs(b+g)-L,hi=L-abs(b-g);
for(int X=lo;X<=hi;X+=4){ long long rhs=De-X-(long long)p*q+(long long)c*(b+c-dl); long long a; bool ok;
if(b!=c){ if(rhs%(b-c)) continue; a=rhs/(b-c); ok=llabs(a)<=u&&((a-u)%2==0); } else { ok=(rhs==0); a=u; }
if(!ok) continue; F.any=true;
bool bext=(abs(b)==n-q), cext=(abs(c)==n), cnear=(abs(c)>=n-2), bnear=(abs(b)>=n-q-2);
if(bext) F.shape[0]=true;
if(cext) F.shape[1]=true;
if(bext&&cext) F.shape[2]=true;
if(bnear&&cnear) F.shape[3]=true;
if(abs(b-c)<=2*q+2) F.shape[4]=true;
if(X==L||X==-L) F.shape[5]=true;
if(bext&&cnear) F.shape[6]=true;
if(g==c-q||g==c+q) F.shape[7]=true; } } }
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial\legacy\mehrshad\bahar\mehrshad\t3shape2.cpp

Lines: 22; SHA256: 09be56bbebbafbca4311a008ffac05d248902842a04e3040f6eef52e485c734c

Automatic rule markers: contains absolute-difference logic or text

```text
// For the max-q choice (m >= n, D true): does T3 have a solution with b - c = ±q (shape Q),
// or with b - c in {±q, ±(q+2), ±(q-2)} (shape Q2)?  Also report failures of shape Q with details.
#include "solver.h"
static int t3(int n,int m,int q,int p,int dl,int De,int mode){ int L=n-q,u=m-p; int found=0;
for(int b=-(n-q);b<=n-q;b+=2) for(int c=-n;c<=n;c+=2){ int D=b-c;
bool okShape = (mode==0) || (mode==1 && abs(abs(D)-q)==0) || (mode==2 && abs(abs(D)-q)<=2);
if(!okShape) continue;
for(int g=c-q;g<=c+q;g+=2){ if(abs(g)>L) continue; int lo=abs(b+g)-L,hi=L-abs(b-g);
for(int X=lo;X<=hi;X+=4){ long long rhs=De-X-(long long)p*q+(long long)c*(b+c-dl);
if(D!=0){ if(rhs%D) continue; long long a=rhs/D; if(llabs(a)<=u&&((a-u)%2==0)) return 1; } else if(rhs==0) return 1; } } }
return 0; }
int main(int argc,char**argv){ int n1=atoi(argv[1]),n2=atoi(argv[2]); long long cases=0,okQ=0,okQ2=0; int shown=0;
for(int n=n1;n<=n2;n++){ int MM=(2*n*n+n+2)/3+2*n+10;
for(int m=n;m<=MM;m++) for(int t=0;t<3;t++){ long long k=6000000+t,N=m+2LL*n+k,E=(long long)n*(m+k+1);
bool anyT1=false,aQ=false,aQ2=false;
for(auto [v1,dl]:balancedTargets(N)) for(auto [e1,De]:balancedTargets(E)){ long long K1=(long long)n*v1-e1; if(K1<=0) continue;
int bq=-1; for(int q=n;q>=1;q--){ if(K1%q) continue; long long j=K1/q; if(((j-(n-m-1))%2+2)%2) continue; if(j>n+m-1) continue; bq=q; break; }
if(bq<0) continue; anyT1=true; int p=(int)((K1/bq-n+m+1)/2);
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial\legacy\mehrshad\bahar\mehrshad\tailB.cpp

Lines: 28; SHA256: afa65310c7b843bb128b5696aada5e59e31e6abae7e2d61faba8dd23a64e91d9

Automatic rule markers: contains absolute-difference logic or text

```text
// Conjecture B check over the FULL range n <= m < M(n) = 2n^2+11n+9 (and a few beyond), for larger n.
// Only rows with m >= T(s,pi) need checking (the NO side m < T is proven).  For each such (m, residue),
// search a T3 solution, trying q from the largest admissible downward (fast when YES).
#include "solver.h"
#include <thread>
#include <atomic>
const long long INF=(long long)4e18;
static bool t3(int n,int m,int q,int p,int dl,int De){ int L=n-q,u=m-p;
for(int b=-(n-q);b<=n-q;b+=2) for(int c=-n;c<=n;c+=2) for(int g=c-q;g<=c+q;g+=2){ if(abs(g)>L) continue; int lo=abs(b+g)-L,hi=L-abs(b-g);
for(int X=lo;X<=hi;X+=4){ long long rhs=De-X-(long long)p*q+(long long)c*(b+c-dl);
if(b!=c){ if(rhs%(b-c)) continue; long long a=rhs/(b-c); if(llabs(a)<=u&&((a-u)%2==0)) return true; } else if(rhs==0) return true; } }
return false; }
int main(int argc,char**argv){ int n1=atoi(argv[1]),n2=atoi(argv[2]);
for(int n=n1;n<=n2;n++){ long long Mn=2LL*n*n+11LL*n+9; atomic<long long> checked(0),fails(0); atomic<long long> nx(n); vector<thread> th;
for(int w=0;w<28;w++) th.emplace_back([&]{ for(;;){ long long m=nx++; if(m>=Mn) break;
for(int t=0;t<3;t++){ long long k=100000000LL+t, N=m+2LL*n+k, E=(long long)n*(m+k+1);
// D (divisor criterion); if false this row is NO (proven) -> skip
bool D=false; for(auto [v1,dl]:balancedTargets(N)) for(auto [e1,De]:balancedTargets(E)){ long long K1=(long long)n*v1-e1; if(K1==0){D=true;continue;}
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial\legacy\mehrshad\bahar\mehrshad\tailcrit.cpp

Lines: 22; SHA256: ce4f69df32d7655fc47503cab1c6f352a47b5a7c92603f97f37c6e210401ea18

Automatic rule markers: contains absolute-difference logic or text

```text
// Theorem 21 check: for k >= K*(m,n), status == tail criterion:
//  exists target, q in [0,n], p in [0,m] with q(2p+n-m-1) = K1, and core (r=0, mu=0): b (|b|<=n-q, ≡n-q),
//  c (|c|<=n, ≡n), gamma (|gamma-c|<=q, |gamma|<=L=n-q, ≡L), X in [|b+gamma|-L, L-|b-gamma|] step 4,
//  and a (|a|<=m-p, a≡m-p) with  a(b-c) - c(b+c-delta) + X + pq = Delta.
#include "solver.h"
static bool tail(int m,int n,long long k){
long long N=m+2LL*n+k, E=(long long)n*(m+k+1);
for(auto [v1,dl]:balancedTargets(N)) for(auto [e1,De]:balancedTargets(E)){ long long K1=(long long)n*v1-e1;
for(int q=0;q<=n;q++) for(int p=0;p<=m;p++){ if((long long)q*(2*p+n-m-1)!=K1) continue;
int L=n-q;
for(int b=-(n-q);b<=n-q;b+=2) for(int c=-n;c<=n;c+=2) for(int g=c-q;g<=c+q;g+=2){ if(abs(g)>L) continue;
int lo=abs(b+g)-L, hi=L-abs(b-g);
for(int X=lo;X<=hi;X+=4){
long long rhs=De-X-(long long)p*q+(long long)c*(b+c-dl);   // a(b-c) = rhs
if(b!=c){ if(rhs%(b-c)) continue; long long a=rhs/(b-c); if(llabs(a)<=m-p && ((a-(m-p))%2==0)) return true; }
else { if(rhs!=0) continue; if(m-p>=0) return true; } } } } }
return false; }
int main(){ long long tested=0,bad=0;
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial\legacy\mehrshad\bahar\mehrshad\tailform.cpp

Lines: 37; SHA256: 2aea9e5846f6de4731037e0b99a5cc3615d398495b53ae491d259f33f0efdb72

Automatic rule markers: contains absolute-difference logic or text

```text
// Tail analysis for all rows: compare the exact tail criterion (Theorem 21: T1+T2+T3) with the
// pure divisor criterion D:  exists target and 1<=q<=n with q | K1, j=K1/q ≡ n-m-1 (mod 2), n-m-1 <= j <= n+m-1
// (plus q=0 allowed iff K1=0).  Report, per n, the largest m where they differ (m1(n)), and the list of
// rows m (up to MMAX) whose tail has a NO residue.
#include "solver.h"
#include <thread>
#include <atomic>
static bool tailT3(int m,int n,long long k){   // exact Theorem 21 criterion
long long N=m+2LL*n+k, E=(long long)n*(m+k+1);
for(auto [v1,dl]:balancedTargets(N)) for(auto [e1,De]:balancedTargets(E)){ long long K1=(long long)n*v1-e1;
for(int q=0;q<=n;q++){ long long p2; // 2p = K1/q - n + m + 1
if(q==0){ if(K1!=0) continue; } else { if(K1%q) continue; }
for(int p=0;p<=m;p++){ if((long long)q*(2*p+n-m-1)!=K1) continue;
int L=n-q;
for(int b=-(n-q);b<=n-q;b+=2) for(int c=-n;c<=n;c+=2){
// X range over gamma: union of [|b+g|-L, L-|b-g|] step 4 from |b+g|-L
for(int g=c-q;g<=c+q;g+=2){ if(abs(g)>L) continue; int lo=abs(b+g)-L, hi=L-abs(b-g);
for(int X=lo;X<=hi;X+=4){ long long rhs=De-X-(long long)p*q+(long long)c*(b+c-dl);
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial\legacy\mehrshad\bahar\mehrshad\tailthr.cpp

Lines: 38; SHA256: 4f4d16a64bad3547f0eebe4f06bb992005c3c1be516d12363142ff4b808a20fb

Automatic rule markers: contains absolute-difference logic or text, contains addition-mod-3 expression

```text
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
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial\legacy\mehrshad\bahar\mehrshad\test_lifts.cpp

Lines: 26; SHA256: 23fe28543a1409d0962d31047260ad81f11fd610ad279cfde923b9ae6d79944e

Automatic rule markers: contains absolute-difference logic or text

```text
// Empirical test of the lifting lemmas on explicit labelings.
#include "solver.h"
int main(){ long long tested[4]={0},fail=0;
for(int n=1;n<=9;n++){ auto core=buildCore(n);
vector<CoreEntry> cQ3,cR3,cQ0,cR0;
for(auto&e:core){int t=e.b-e.c; if(e.q==0&&e.r>=1&&(abs(t)==e.r||abs(t)==3*e.r))cQ3.push_back(e);
if(e.r==0&&e.q>=1&&(abs(t)==e.q||abs(t)==3*e.q))cR3.push_back(e); if(e.q==0)cQ0.push_back(e); if(e.r==0)cR0.push_back(e);}
for(int m=1;m<=14;m++)for(int k=1;k<=14;k++){ Witness w;
// L1: r=0 -> k+3 : add D labels 0,1,2
if(solveAla(m,n,k,cR0,&w)){ auto L=buildLabeling(w); L.D.push_back(0);L.D.push_back(1);L.D.push_back(2);
tested[0]++; if(!verifyLabeling(m,n,k+3,L)){fail++;printf("L1 fail %d %d %d\n",m,n,k);} }
// L1': q=0 -> m+3 : add A labels 0,1,2
if(solveAla(m,n,k,cQ0,&w)){ auto L=buildLabeling(w); L.A.push_back(0);L.A.push_back(1);L.A.push_back(2);
tested[1]++; if(!verifyLabeling(m+3,n,k,L)){fail++;printf("L1' fail %d %d %d\n",m,n,k);} }
// L3: q=0 -> (m+3,k+6): A gets 3 non-1 labels with sum-sign Da=-3r/(b-c); D gets 1,1,1 + 3 non-1 with Dd=-Da
if(solveAla(m,n,k,cQ3,&w)){ int Da=-3*w.r/(w.b-w.c); auto L=buildLabeling(w);
auto add3=[&](vector<int>&V,int D){ int z=(3+D)/2; for(int i=0;i<z;i++)V.push_back(0); for(int i=0;i<3-z;i++)V.push_back(2); };
add3(L.A,Da); L.D.push_back(1);L.D.push_back(1);L.D.push_back(1); add3(L.D,-Da);
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial\legacy\mehrshad\bahar\mehrshad\tgen\gassemble.cpp

Lines: 17; SHA256: 674f9ea3a800b80d782bd74025d58465f71a7b668a36a27737f32823053ea90d

Automatic rule markers: 

```text
// gassemble src out [font.ttf] : replaces <!--INC:path--> (relative to report/) and embeds the font.  Run from mehrshad/.
#include <bits/stdc++.h>
using namespace std;
static string readAll(const string& p){ ifstream f(p,ios::binary); if(!f) return ""; stringstream s; s<<f.rdbuf(); return s.str(); }
static string b64(const string& in){ static const char* T="ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
string o; int val=0,bits=-6; for(unsigned char c:in){ val=(val<<8)+c; bits+=8; while(bits>=0){ o.push_back(T[(val>>bits)&63]); bits-=6; } }
if(bits>-6) o.push_back(T[((val<<8)>>(bits+8))&63]); while(o.size()%4) o.push_back('='); return o; }
int main(int argc,char**argv){
string src=readAll(argv[1]); if(src.empty()){ fprintf(stderr,"no source\n"); return 1; }
string out; size_t pos=0;
while(true){ size_t a=src.find("<!--INC:",pos); if(a==string::npos){ out+=src.substr(pos); break; }
out+=src.substr(pos,a-pos); size_t b=src.find("-->",a); string path=src.substr(a+8,b-(a+8));
string c=readAll("report/"+path); if(c.empty()) fprintf(stderr,"missing include %s\n",path.c_str()); out+=c; pos=b+3; }
if(argc>3){ string ttf=readAll(argv[3]); if(ttf.empty()) fprintf(stderr,"font not found\n");
else { size_t u=out.find("url(\"file:///"); size_t e=out.find("\")",u); if(u!=string::npos&&e!=string::npos) out.replace(u,e+2-u,"url(data:font/ttf;base64,"+b64(ttf)+") format(\"truetype\")"); } }
ofstream f(argv[2],ios::binary); f<<out; printf("assembled %zu bytes\n",out.size());
}
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial\legacy\mehrshad\bahar\mehrshad\tgen\gclass.cpp

Lines: 7; SHA256: 0c101b73f85e2f1422f28eab9cc0dd4b69d8371cc15c8214a1ab6a5c024e01d4

Automatic rule markers: 

```text
// gclass n t gi M mmod kmod mod : print YES/NO map for points with m%mod==mmod? (all residues if mod=0) within [1,M]^2, restricted to class Z (N=E=0 mod 3) and given parities
#include "gcore.h"
using namespace gc;
int main(int argc,char**argv){ int n=atoi(argv[1]),t=atoi(argv[2]),gi=atoi(argv[3]),M=atoi(argv[4]),pm=atoi(argv[5]),pk=atoi(argv[6]);
auto Gs=enumerate(n,t); auto P=computeProfile(Gs[gi-1]);
printf("n=%d t=%d G%d  class Z (N=E=0 mod3), m%%2=%d k%%2=%d ; rows m, cols k: '#'=NO '.'=YES ' '=not in class\n",n,t,gi,pm,pk);
for(int m=1;m<=M;m++){ string row; for(int k=1;k<=M;k++){ long long N=m+2*n+k,E=(long long)n*(m+k+t); bool inZ=(N%3==0&&E%3==0&&m%2==pm&&k%2==pk); if(!inZ){row+=' ';continue;} row+= solveG(m,k,P)?'.':'#'; } printf("%3d %s\n",m,row.c_str()); } }
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial\legacy\mehrshad\bahar\mehrshad\tgen\gclassify.cpp

Lines: 221; SHA256: 4bed8c02578575f5c80df2eb88f01f4e182fe40adc3a3151d213887d83326d94

Automatic rule markers: contains absolute-difference logic or text, contains addition-mod-3 expression

```text
// gclassify n t gi [GRID] [TM] [out]  --  computer-assisted classification of Ala(m, G, k) for ONE core
// G (the gi-th t-regular class on n+n vertices, gi = 1..).  Generalises ../classify2.cpp (t = 1) to
// an arbitrary core: the core enters only through its profile Pi(G).  No m<->k symmetry is assumed:
// the transposed core G^T (profile with (q,b) <-> (r,c)) is used for the "r-side" and for columns.
//
// Proved moves (hold for EVERY core, they only touch the complete parts A-B and C-D):
//   L1' : witness with q = 0                         (m,k) -> (m+3, k)
//   L3(s): q = 0, r >= 1, D=b-c, Da=-3sr/D integer, |Da|<=3s, Da = s (mod 2)   (m,k) -> (m+3s, k+6s)
//   and the transposed moves for r = 0 witnesses.
// NO-strips are proved by exact Fourier-Motzkin elimination on the linear relaxation of Theorem G1
// (plus the exact class-invariant parity of the cut equation).
#include "gcore.h"
#include <thread>
#include <atomic>
#include <mutex>
using namespace gc;
typedef __int128 I;
int n, t, GD, TM;
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial\legacy\mehrshad\bahar\mehrshad\tgen\gcone.cpp

Lines: 63; SHA256: d1158a472779f581789aee469677c674789f92e9d8a2f7d5e358d4e234e199fd

Automatic rule markers: contains absolute-difference logic or text

```text
// gcone nmax [check]  --  asymptotic shape of the zones (Proposition G15), exact rationals.
// Class Z with a bad parity pi*.  Dropping all O(n^2) terms of Theorem G1 (limit m,k -> infinity,
// rho = k/m), an element with 1 <= q < r gives the ratio interval
//   I(q,r) = { rho > 0 :  r*rho <= 2r-3q ,  rho*(W(3r-4q) - 3Dr) >= q(W+3D) ,  rho*r(3D-W) <= W(4r-3q) - 3Dq },
//   D = r-q, W = 2n-q-r (= max |b-c|);   and I(q,r) = 1/I(r,q) for q > r.
// Parity of (K) restricts (q,r):  both sides bad (2-adic): q = r (mod 2);  A bad only: r odd if pi*=0,
// q even if pi*=1.  The diagonal zone lies asymptotically inside U I(q,r) (both bad), and the upper edge
// of the A-side wedge has slope rho* = sup U I(q,r) (A bad only).
// With 'check', the zone data of cls/ and the exact solver are compared with the prediction.
#include "gcore.h"
using namespace gc;
struct Q { long long p, q; };   // rational p/q, q > 0
static Q mk(long long a, long long b) { if (b < 0) { a = -a; b = -b; } long long g = __gcd(llabs(a), b); if (g == 0) g = 1; return {a / g, b / g}; }
static bool lessQ(Q a, Q b) { return (__int128)a.p * b.q < (__int128)b.p * a.q; }
static double dv(Q a) { return (double)a.p / a.q; }
// interval for 1 <= q < r (lo, hi, empty flag)
static bool interval(int n, int q, int r, Q& lo, Q& hi) {
long long D = r - q, W = 2LL * n - q - r; if (W < 0) return false;
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial\legacy\mehrshad\bahar\mehrshad\tgen\gcore.h

Lines: 293; SHA256: 37578ceddd8afe5edffbae739195dd68b52e2a20e0baa61a068058989fe68c0e

Automatic rule markers: contains absolute-difference logic or text

```text
// gcore.h -- 3-cordial (edge label |f(u)-f(v)|) labelings of Ala(m, G, k) for an
// ARBITRARY t-regular bipartite core G between B and C (|B| = |C| = n).
//
// Colour encoding: sigma = +1 (label 0), 0 (label 1), -1 (label 2);  S = f^{-1}(1).
//   A: p = #1, a = #0-#2 ;  B: q, b ;  C: r, c ;  D: s, d.
//   Core: mu = #core edges inside S,  X = sum sigma(u)sigma(v) over core edges with no end in S.
// Core profile  Pi(G) = { (q,b,r,c,mu,X) achievable by some labelling of B u C }.
//
// Characterisation (Theorem G1):  Ala(m,G,k) is 3-cordial  <=>  there are targets
// (v0,v1,v2), (e0,e1,e2) balanced, a profile element and (p,a),(s,d) with
//   p+q+r+s = v1,  a+b+c+d = v0-v2,
//   n(p+s) + (m+t)q + (k+t)r - 2(pq+rs+mu) = e1,
//   ab + cd + X + pq + rs + mu = e0-e2,
//   0<=p<=m, |a|<=m-p, a = m-p (mod 2), and the same for (s,d) with k.
#pragma once
#include <bits/stdc++.h>
using namespace std;
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial\legacy\mehrshad\bahar\mehrshad\tgen\gcount.cpp

Lines: 2; SHA256: 933f885b08a506827fc7b359cc2f56bc49d4f934c13d78bb053f077c40c85505

Automatic rule markers: 

```text
#include "gcore.h"
int main(int c,char**v){ printf("%zu\n", gc::enumerateCached(atoi(v[1]),atoi(v[2])).size()); }
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial\legacy\mehrshad\bahar\mehrshad\tgen\gdep.cpp

Lines: 9; SHA256: 013f5c3a21844e280c82b34a81fe595133a59a1ee5e0a0c61f79d5d805c6ebd6

Automatic rule markers: 

```text
// gdep n t M : points (m,k) in [1,M]^2 where the answer depends on the core G
#include "gcore.h"
using namespace gc;
int main(int argc,char**argv){ int n=atoi(argv[1]),t=atoi(argv[2]),M=atoi(argv[3]);
auto Gs=enumerateCached(n,t); vector<Profile> Ps; for(auto&G:Gs) Ps.push_back(computeProfile(G));
int dep=0,maxm=0,maxk=0; string s;
for(int m=1;m<=M;m++)for(int k=1;k<=M;k++){ string pat; bool any=false,all=true; for(auto&P:Ps){bool y=solveG(m,k,P); pat+=y?'Y':'n'; any|=y; all&=y;}
if(any&&!all){dep++; maxm=max(maxm,m); maxk=max(maxk,k); if(s.size()<4000) s+="("+to_string(m)+","+to_string(k)+":"+pat+")";}}
printf("n=%d t=%d classes=%zu  G-dependent points=%d  max m=%d max k=%d\n  %s\n",n,t,Gs.size(),dep,maxm,maxk,s.c_str()); }
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial\legacy\mehrshad\bahar\mehrshad\tgen\gdep2.cpp

Lines: 27; SHA256: 8bb20ad9e2eb859fe065823ccc3bf854a15a69ff1e55f2f16de8dbbb51ec9187

Automatic rule markers: 

```text
// gdep2 n t M [zoneLo zoneHi] -- where does the answer depend on the core G?
// Lists every G-dependent point (m,k) in [1,M]^2 with the minority cores, and (optionally) counts
// G-dependent points of the zone classes (class Z with a bad parity) in the window [zoneLo,zoneHi]^2.
#include "gcore.h"
#include <thread>
#include <atomic>
using namespace gc;
int main(int argc, char** argv) {
int n = atoi(argv[1]), t = atoi(argv[2]), M = atoi(argv[3]); int zl = argc > 5 ? atoi(argv[4]) : 0, zh = argc > 5 ? atoi(argv[5]) : 0;
auto Gs = enumerateCached(n, t); int C = Gs.size(); vector<Profile> Ps(C);
{ atomic<int> nx(0); vector<thread> th; for (int T = 0; T < 28; T++) th.emplace_back([&] { for (;;) { int i = nx++; if (i >= C) break; Ps[i] = computeProfile(Gs[i]); } }); for (auto& x : th) x.join(); }
auto scan = [&](vector<pair<int,int>> pts, bool print) {
vector<string> pat(pts.size()); atomic<int> nx(0); vector<thread> th;
for (int T = 0; T < 28; T++) th.emplace_back([&] { for (;;) { int i = nx++; if (i >= (int)pts.size()) break; string s; for (int g = 0; g < C; g++) s += solveG(pts[i].first, pts[i].second, Ps[g]) ? 'Y' : 'n'; pat[i] = s; } });
for (auto& x : th) x.join();
int dep = 0; map<int, int> coreHits;
for (size_t i = 0; i < pts.size(); i++) { int y = count(pat[i].begin(), pat[i].end(), 'Y'); if (y == 0 || y == C) continue; dep++;
char minor = (y <= C - y) ? 'Y' : 'n'; string who; for (int g = 0; g < C; g++) if (pat[i][g] == minor) { coreHits[g + 1]++; if (who.size() < 60) who += "G" + to_string(g + 1) + " "; }
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial\legacy\mehrshad\bahar\mehrshad\tgen\gexplore.cpp

Lines: 27; SHA256: 394981c4acfa059d2224f19116095a150123003431e7e8d8894c2118f2f47780

Automatic rule markers: 

```text
// gexplore.cpp n t M [out]  -- for every t-regular core G on n+n vertices, list all NO points
// (m,k) with 1<=m,k<=M, and report which points depend on G.
#include "gcore.h"
using namespace gc;
int main(int argc, char** argv) {
int n = atoi(argv[1]), t = atoi(argv[2]), M = atoi(argv[3]);
auto Gs = enumerate(n, t);
printf("n=%d t=%d : %zu core classes\n", n, t, Gs.size());
vector<vector<char>> yes(Gs.size(), vector<char>((M + 1) * (M + 1), 0));
for (size_t gi = 0; gi < Gs.size(); gi++) {
auto P = computeProfile(Gs[gi]);
int cnt = 0; string lst;
for (int m = 1; m <= M; m++) for (int k = 1; k <= M; k++) {
bool y = solveG(m, k, P); yes[gi][m * (M + 1) + k] = y;
if (!y) { cnt++; lst += "(" + to_string(m) + "," + to_string(k) + ")"; }
}
printf("G%zu [%s] |Pi|=%zu  NO=%d : %s\n", gi + 1, graphStr(Gs[gi]).c_str(), P.el.size(), cnt, lst.substr(0, 1500).c_str());
fflush(stdout);
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial\legacy\mehrshad\bahar\mehrshad\tgen\gfrag.cpp

Lines: 115; SHA256: 7a91a5641e6d286a3c4ef84364151e920bf0fe13f9bfcaeec8c16dd53245d688

Automatic rule markers: contains absolute-difference logic or text, contains addition-mod-3 expression

```text
// gfrag -- builds the HTML fragments of the general-t report (report/frag_g/*.html) from the results
// in cls/ and zones/ and from the closed formulas (bad parity, asymptotic cones, tail thresholds).
// Run from tgen/.
#include "gcore.h"
#include <regex>
using namespace gc;
static string readAll(const string& p) { ifstream f(p, ios::binary); if (!f) return ""; stringstream s; s << f.rdbuf(); return s.str(); }
static string M(const string& s) { return "<span class=\"m\">" + s + "</span>"; }
static string fa(long long x) { static const char* d[] = {"۰","۱","۲","۳","۴","۵","۶","۷","۸","۹"}; string s = to_string(x), o; for (char c : s) o += (c >= '0' && c <= '9') ? d[c - '0'] : string(1, c); return o; }
// ---- rationals for the cones
struct Q { long long p, q; };
static Q mk(long long a, long long b) { if (b < 0) { a = -a; b = -b; } long long g = __gcd(llabs(a), b); if (g == 0) g = 1; return {a / g, b / g}; }
static bool lessQ(Q a, Q b) { return (__int128)a.p * b.q < (__int128)b.p * a.q; }
static bool interval(int n, int q, int r, Q& lo, Q& hi) {
long long D = r - q, W = 2LL * n - q - r; if (W < 0) return false;
lo = mk(0, 1); hi = mk(2LL * r - 3LL * q, r); if (hi.p <= 0) return false;
long long c2 = W * (3LL * r - 4LL * q) - 3 * D * r, r2 = q * (W + 3 * D); if (c2 <= 0) return false; Q l2 = mk(r2, c2); if (lessQ(lo, l2)) lo = l2;
long long c3 = (long long)r * (3 * D - W), r3 = W * (4LL * r - 3LL * q) - 3 * D * q;
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial\legacy\mehrshad\bahar\mehrshad\tgen\gfrag2.cpp

Lines: 69; SHA256: 216f148030d8552d2919a24e0acc35048d692c1209f34b28f55ea0adbf6cfa84

Automatic rule markers: 

```text
// gfrag2 -- report fragments: zones.html (zone tables), gdep.html (core dependence), examples.html.
// Run from tgen/ after zones_all.sh and gdep2 runs.
#include "gcore.h"
#include <regex>
using namespace gc;
static string readAll(const string& p) { ifstream f(p, ios::binary); if (!f) return ""; stringstream s; s << f.rdbuf(); string x = s.str(); x.erase(remove(x.begin(), x.end(), '\r'), x.end()); return x; }
static string M(const string& s) { return "<span class=\"m\">" + s + "</span>"; }
static vector<string> lines(const string& s) { vector<string> v; istringstream ss(s); string l; while (getline(ss, l)) v.push_back(l); return v; }
static string activeTable(const string& file, int maxRows) {
auto L = lines(readAll(file)); ostringstream o; int cnt = 0;
o << "<table class=\"t small\"><tr><th>" << M("q") << "</th><th>" << M("b") << "</th><th>" << M("r") << "</th><th>" << M("c") << "</th><th>" << M("μ") << "</th><th>" << M("X") << "</th></tr>";
for (auto& l : L) { if (l.empty() || l[0] == '#') continue; if (++cnt > maxRows) continue; istringstream ss(l); int v[6]; for (int& x : v) ss >> x; o << "<tr>"; for (int x : v) o << "<td>" << M(to_string(x)) << "</td>"; o << "</tr>"; }
o << "</table>"; if (cnt > maxRows) o << "<p class=\"small\">(" << cnt << " عضو؛ " << maxRows << " تای اول نشان داده شده‌اند؛ فهرستِ کامل در <code>" << file << "</code>.)</p>";
return o.str(); }
static string zoneMap(int n, int t, int g, int al, int ka, char mode, int c, int win) {
// the map is produced beforehand by:  gzone.exe n t g al ka mode c win > zones/map_n{n}_t{t}_G{g}_{al}_{ka}.txt
(void)mode; (void)c; (void)win;
auto L = lines(readAll("zones/map_n" + to_string(n) + "_t" + to_string(t) + "_G" + to_string(g) + "_" + to_string(al) + "_" + to_string(ka) + ".txt")); string o = "<pre style=\"direction:ltr;font-size:7.5pt;line-height:1.05;text-align:left\">"; bool on = false;
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial\legacy\mehrshad\bahar\mehrshad\tgen\glabel.cpp

Lines: 42; SHA256: 7e4a950adfcdb47bb0c6312dc1ff6717ec9ef4d3e385f200380ca52b2f3162ab

Automatic rule markers: 

```text
// glabel n1 n2 MK out  --  explicit 3-cordial labelings of Ala(m, G, k) for every t-regular core G
// (all t, all cores up to side-preserving isomorphism), 1 <= m,k <= MK.  Every labeling is checked
// directly on the graph (all m*n + n*t + n*k edges).  NO instances are listed as such (Theorem G1:
// the solver is exact, so NO means no labeling exists).
#include "gcore.h"
#include <thread>
#include <atomic>
using namespace gc;
static string lab(const vector<int>& v) { string s; for (int x : v) s += char('0' + x); return s.empty() ? "-" : s; }
int main(int argc, char** argv) {
int n1 = atoi(argv[1]), n2 = atoi(argv[2]), MK = atoi(argv[3]); FILE* f = fopen(argv[4], "w");
fprintf(f, "Explicit 3-cordial labelings (edge label |f(u)-f(v)|, vertex and edge classes balanced within 1)\n");
fprintf(f, "of Ala(m, G, k) for EVERY t-regular bipartite core G on B={b1..bn}, C={c1..cn} (up to side-preserving isomorphism).\n");
fprintf(f, "Core G is given by its rows: row i = neighbours of b_i among c_1..c_n.\n");
fprintf(f, "Line format: (m,k): A: labels a1..am | B: labels b1..bn | C: labels c1..cn | D: labels d1..dk | V=(v0,v1,v2) E=(e0,e1,e2)\n");
fprintf(f, "Every labeling was verified directly on the graph.  'NOT 3-cordial' is exact (Theorem G1).\n\n");
long long tot = 0, yes = 0, ver = 0;
for (int n = n1; n <= n2; n++) for (int t = 1; t <= n; t++) {
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial\legacy\mehrshad\bahar\mehrshad\tgen\glarge.cpp

Lines: 24; SHA256: 94ce160c1fdd74ee927c8e506052b279398b119b9c352c7d93ffc553538f9d5f

Automatic rule markers: 

```text
// glarge.cpp nmin nmax M L  -- for every (n,t,G): NO points with L<=m,k<=M grouped by
// residue class (m mod 6, k mod 6).  Shows which classes are NO "for large graphs".
#include "gcore.h"
using namespace gc;
int main(int argc, char** argv) {
int n1 = atoi(argv[1]), n2 = atoi(argv[2]), M = atoi(argv[3]), L = atoi(argv[4]);
for (int n = n1; n <= n2; n++) for (int t = 1; t <= n; t++) {
auto Gs = enumerate(n, t);
for (size_t gi = 0; gi < Gs.size(); gi++) {
auto P = computeProfile(Gs[gi]);
int no[6][6] = {}, tot[6][6] = {};
for (int m = L; m <= M; m++) for (int k = L; k <= M; k++) { tot[m % 6][k % 6]++; if (!solveG(m, k, P)) no[m % 6][k % 6]++; }
string full, part;
for (int i = 0; i < 6; i++) for (int j = 0; j < 6; j++) {
if (no[i][j] == 0) continue;
char buf[64];
if (no[i][j] == tot[i][j]) { sprintf(buf, "(%d,%d)", i, j); full += buf; }
else { sprintf(buf, "(%d,%d:%d/%d)", i, j, no[i][j], tot[i][j]); part += buf; }
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial\legacy\mehrshad\bahar\mehrshad\tgen\glemmas.cpp

Lines: 22; SHA256: 7c782e323f030b6d284ab946f061e60d4d84fbac2907427debeeb01ab9c358fd

Automatic rule markers: 

```text
// glemmas n1 n2 : computational check of (i) complement duality  Pi(Gbar) = {(q,b,r,c,qr-mu,bc-X)}
// (ii) transpose  Pi(G^T) = {(r,c,q,b,mu,X)}, (iii) 0<->2 symmetry (q,-b,r,-c,mu,X),
// (iv) universal elements: (q,b,0,+-n,0,+-t b), (0,+-n,r,c,0,+-t c), (n,0,r,c,t r,0), (q,b,n,0,t q,0) in every Pi(G).
#include "gcore.h"
using namespace gc;
int main(int argc,char**argv){ int n1=atoi(argv[1]),n2=atoi(argv[2]); long long bad=0,checked=0;
for(int n=n1;n<=n2;n++) for(int t=1;t<=n;t++){ auto Gs=enumerateCached(n,t);
for(auto&G:Gs){ auto P=computeProfile(G); set<PT> S(P.el.begin(),P.el.end());
// complement
Graph H=G; uint32_t full=(1u<<n)-1; for(auto&r:H.rows) r^=full; H.t=n-t;
if(t<n){ auto Q=computeProfile(H); set<PT> T; for(auto e:P.el) T.insert({e.q,e.b,e.r,e.c,e.q*e.r-e.mu,e.b*e.c-e.X}); set<PT> QS(Q.el.begin(),Q.el.end()); checked++; if(T!=QS){bad++; printf("complement FAIL n=%d t=%d\n",n,t);} }
// transpose
Graph GT; GT.n=n; GT.t=t; GT.rows.assign(n,0); for(int i=0;i<n;i++) for(int j=0;j<n;j++) if((G.rows[i]>>j)&1u) GT.rows[j]|=1u<<i;
{ auto Q=computeProfile(GT); set<PT> T; for(auto e:P.el) T.insert({e.r,e.c,e.q,e.b,e.mu,e.X}); set<PT> QS(Q.el.begin(),Q.el.end()); checked++; if(T!=QS){bad++; printf("transpose FAIL\n");} }
// 0<->2
for(auto e:P.el){ checked++; if(!S.count({e.q,-e.b,e.r,-e.c,e.mu,e.X})){bad++; printf("swap FAIL\n"); break;} }
// universal
for(int q=0;q<=n;q++) for(int b=-(n-q);b<=n-q;b+=2) for(int sg=-1;sg<=1;sg+=2){ checked+=2;
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial\legacy\mehrshad\bahar\mehrshad\tgen\gtail.cpp

Lines: 31; SHA256: 00f39e26e865416dee744574a728b7588407b0ea111e18cb15c00d53b6016ea2

Automatic rule markers: contains addition-mod-3 expression

```text
// gtail n1 n2 MMAX -- row tails for general t (Theorem G23).  For every (n,t,core), every row m <= MMAX
// and every class s = (m+k) mod 3, compare the exact tail (k >= K*, Theorem G6) with the threshold rule
//   NO-tail  <=  m < T(s,pi),   pi = (n+m+t) mod 2,   T(s,pi) = min_{K in K_s} J(K,pi) - (n-t),
//   J(K,pi) = min{ K/q : 1<=q<=n, q | K, K/q = pi (mod 2) }.
// The implication "m < T => NO" is a theorem; the converse ("Conjecture B_t") is tested.
#include "gcore.h"
using namespace gc;
int n, t;
vector<long long> Kset(int s) {   // all K1 = n v1 - e1 over admissible targets when (m+k) = s (mod 3)
vector<long long> out; long long Nres = ((s + 2LL * n) % 3 + 3) % 3, Eres = ((long long)n * (s + t) % 3 + 3) % 3;
auto eps = [](long long r) { vector<int> v; if (r == 0) v = {0}; else if (r == 1) v = {-1, 2}; else v = {-2, 1}; return v; };
for (int ev : eps(Nres)) for (int ee : eps(Eres)) { long long x = (long long)n * (2 * n - t + ev) - ee; if (x % 3 == 0) out.push_back(x / 3); }
return out;
}
long long J(long long K, int pi) { long long best = LLONG_MAX; if (K == 0) return 0; if (K < 0) return LLONG_MAX;
for (int q = 1; q <= n; q++) if (K % q == 0 && ((K / q) % 2 + 2) % 2 == pi) best = min(best, K / q); return best; }
int main(int argc, char** argv) {
int n1 = atoi(argv[1]), n2 = atoi(argv[2]), MMAX = atoi(argv[3]);
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial\legacy\mehrshad\bahar\mehrshad\tgen\gthm10.cpp

Lines: 26; SHA256: ccdf8006d744ab210fcbaf837451ffb7ca22b3173d3ecf1227a63747f6f83e0b

Automatic rule markers: 

```text
// gthm10 n1 n2 samples : check the large-graph theorem (G10) against the exact solver, for a
// circulant core of every degree t.  min(m,k) >= M(n) = 2n^2+11n+9.
#include "gcore.h"
using namespace gc;
int main(int argc,char**argv){ int n1=atoi(argv[1]),n2=atoi(argv[2]),S=atoi(argv[3]); mt19937 rng(12345);
for(int n=max(3,n1);n<=n2;n++) for(int t=1;t<=n;t++){
vector<int> Sx; for(int i=0;i<t;i++) Sx.push_back(i); Graph G=circulant(n,Sx); auto P=computeProfile(G);
long long M=2LL*n*n+11*n+9; int pb=badParity(n,t);
int cnt[6]={0}; int bad=0, fbad=0;
for(int it=0;it<S;it++){
long long m=M+rng()%(3*M), k=M+rng()%(3*M); if(it%4==0) k=2*m-(rng()%60); if(it%4==1) k=m+(long long)(rng()%40)-20; if(k<M) k=M;
bool y=solveG(m,k,P);
char pred='Y';
if(classZ(m,k,n,t)&&pb>=0){ int tA=(m+t-n)&1, tD=(k+t-n)&1; bool Ab=(tA==pb), Db=(tD==pb);
long long Kr_m=6*m*n+2*m+6LL*n*n+7*n+3LL*n*t+6, Kr_k=6*k*n+2*k+6LL*n*n+7*n+3LL*n*t+6;
if(Ab&&Db) pred=(pb==0)?'P':'2';
else if(Ab){ if(2*m>=k+M) pred='Y'; else if(k>=Kr_m) pred='N'; else pred='1'; }
else if(Db){ if(2*k>=m+M) pred='Y'; else if(m>=Kr_k) pred='N'; else pred='1'; }
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial\legacy\mehrshad\bahar\mehrshad\tgen\gvalidate.cpp

Lines: 26; SHA256: 1bf03c118ca7fcb9b99c40b97bfc6251aa89a9667affb4f40edca9a779fddc7a

Automatic rule markers: 

```text
// gvalidate.cpp -- compare the profile solver (Theorem G1) with the old independent
// exhaustive search  ..\..\..\ala_3_equitable_with_labelings.txt  (n<=8, t<n, m<=k<=8).
// For every YES the explicit labelling is rebuilt and checked on the real graph.
#include "gcore.h"
using namespace gc;
int main(int argc, char** argv) {
string path = argc > 1 ? argv[1] : "../../../ala_3_equitable_with_labelings.txt";
ifstream in(path); if (!in) { printf("cannot open %s\n", path.c_str()); return 1; }
string line; map<string, Profile> cache;
long long tot = 0, agree = 0, dis = 0, yes = 0, verOK = 0;
while (getline(in, line)) {
int m, n, k, t, cls; char buf[64];
if (sscanf(line.c_str(), "m=%d, n=%d, k=%d, t=%d, G_class=%d: %40[^\n]", &m, &n, &k, &t, &cls, buf) != 6) continue;
bool oldYes = string(buf).find("NOT") == string::npos;
getline(in, line); // header
Graph G; G.n = n; G.t = t; G.rows.assign(n, 0);
for (int i = 0; i < n; i++) { getline(in, line); istringstream ss(line); for (int j = 0; j < n; j++) { int x; ss >> x; if (x) G.rows[i] |= 1u << j; } }
string key = to_string(n) + "|" + graphStr(G);
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial\legacy\mehrshad\bahar\mehrshad\tgen\gvs_t1.cpp

Lines: 6; SHA256: c8931aa7cec4a083adf540182af7e5fed99c470355b9ceb83666a34bcc53afcd

Automatic rule markers: 

```text
// cross-check: general profile solver (t=1, matching core) vs the independent t=1 solver of part I (solver.h)
#include "../solver.h"
#include "gcore.h"
int main(){ long long tot=0,dis=0; for(int n=1;n<=12;n++){ auto core=buildCore(n); auto P=gc::computeProfile(gc::matchingGraph(n));
for(int m=1;m<=150;m++) for(int k=1;k<=150;k++){ bool a=solveAla(m,n,k,core,nullptr), b=gc::solveG(m,k,P); tot++; if(a!=b){dis++; if(dis<10) printf("DIS n=%d m=%d k=%d old=%d new=%d\n",n,m,k,a,b);} } }
printf("compared %lld points, disagreements %lld\n",tot,dis); }
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial\legacy\mehrshad\bahar\mehrshad\tgen\gzone.cpp

Lines: 107; SHA256: 9a3bdfffc7b449ebb623b4f5ee44a0b3888abc03247f3e2e043be6197b34c20f

Automatic rule markers: contains absolute-difference logic or text

```text
// gzone n t gi al ka mode [c]  --  exact description of a ZONE of Ala(m, G, k) (class Z, unique target).
//   mode D : diagonal zone  {m = al, k = ka (mod 6)}                        (both sides "bad")
//   mode W : wedge zone     {m = al, k = ka (mod 6), k >= 2m + c}           (A side bad)
// A profile element e is ACTIVE if the linear relaxation of Theorem G1 (with e fixed) is feasible on
// the zone intersected with {m >= M0, k >= M0} for every M0 (tested for M0 = 10^9) and e passes the
// exact congruence test.  For every non-active element we compute (binary search) the least M0 = m0(e)
// beyond which it is infeasible; m0 = max m0(e).  Then (Theorem, exact):
//   for m, k >= m0 in the zone:  Ala(m,G,k) is 3-cordial  <=>  some ACTIVE element works.
// The program prints m0, the active elements, checks the statement against the full solver on a
// window, and draws the zone.
#include "gcore.h"
#include <thread>
#include <atomic>
using namespace gc;
typedef __int128 I;
int n, t;
static I gcdI(I a, I b) { if (a < 0) a = -a; if (b < 0) b = -b; while (b) { I x = a % b; a = b; b = x; } return a; }
struct Row { I c[5]; };
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial\legacy\mehrshad\bahar\mehrshad\tgen\psize.cpp

Lines: 5; SHA256: b09bab04dbf7e625e6a3af24bd4dc422742453eabcffe06dae53b874f78397ca

Automatic rule markers: 

```text
#include "gcore.h"
using namespace gc;
int main(int argc,char**argv){ int n=atoi(argv[1]);
for(int t=1;t<=n;t++){ auto Gs=enumerate(n,t); size_t mx=0,sum=0; auto t0=clock(); for(auto&G:Gs){auto P=computeProfile(G); mx=max(mx,P.el.size()); sum+=P.el.size();}
printf("n=%d t=%d classes=%zu maxProf=%zu avg=%zu time=%.2fs\n",n,t,Gs.size(),mx,sum/Gs.size(),(double)(clock()-t0)/CLOCKS_PER_SEC); fflush(stdout);} }
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial\legacy\mehrshad\bahar\mehrshad\tgen\README.md

Lines: 48; SHA256: 9f788072b187fc9759ba72dc3fde016cba86d8c8be383be6d1e22fc6438ee02c

Automatic rule markers: 

```text
# گراف علا با هسته‌ی t-منتظمِ دلخواه — برچسب‌گذاری ۳-کوردیال (بخش دوم)
خروجی اصلی: `..\Ala_general_t_3cordial_fa.pdf` (گزارش فارسی: قضیه‌ها، اثبات‌ها، دسته‌بندی کامل برای n ≤ 8).
## نتیجه‌های اصلی
- **قضیه‌ی G2:** برای هر هسته‌ی t-منتظم G، جواب فقط از راهِ «پروفایل» Π(G) (مجموعه‌ی شش‌تایی‌های (q,b,r,c,μ,X)) به G بستگی دارد؛ آزمونِ دقیق و سریع. با جست‌وجوی جامعِ مستقل (۱۳٬۸۲۴ حالت) صفر اختلاف.
- **قضیه‌ی G8 (گراف‌های بزرگ، هر n, t, G):** همه‌چیز با K1* = n(2n−t)/3 تعیین می‌شود؛ دو نوع مانع: زوجیت (K1* فرد) و **مانع تازه‌ی ۲-ادیک** (t زوج و 2^v2(2n−t) > بخش فردِ n).
- **قضیه‌ی G14:** Ala(m, C6, k) برای m, k زوج و 6 | m+k هرگز ۳-کوردیال نیست (اثبات دستی).
- **گزاره‌ی G17:** شکلِ مجانبیِ ناحیه‌ها با فرمول بسته.
- **قضیه‌ی G18:** دسته‌بندی کامل برای همه‌ی n ≤ 8، همه‌ی t، همه‌ی ۳۹۱ هسته.
- **قضیه‌ی G19:** وابستگی به هسته: برای n ≤ 7 و (n=8, t≠4) فقط در چند نقطه‌ی کوچک؛ برای (8,4) داخلِ ناحیه‌ها هم.
## کامپایل (++C)
```
g++ -O2 -static -std=c++17 -pthread <file>.cpp -o <file>.exe
```
## برنامه‌ها
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial\legacy\mehrshad\bahar\mehrshad\thm15test.cpp

Lines: 15; SHA256: f7c47a2e2d63596f54bc2e806a53e4d445a209c9e300edcd30c7bde8eed9ae4f

Automatic rule markers: 

```text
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
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial\legacy\mehrshad\bahar\mehrshad\validate.cpp

Lines: 39; SHA256: d4ce8a57a5f0d041f8845244b38ee7e0f64e4857fc3095ea749b179e1b597e4f

Automatic rule markers: contains absolute-difference logic or text

```text
// Cross-validation: fast solver (solver.h) vs. independent brute force over the
// 3x3 matched-pair table P (same model as the old t1_scan.cpp), plus explicit
// verification of every witness on the real graph.
#include "solver.h"
using A3 = array<int,3>;
static bool bal(const A3& c){ return *max_element(c.begin(),c.end()) - *min_element(c.begin(),c.end()) <= 1; }
static vector<A3> comps(int n){ vector<A3> v; for(int a=0;a<=n;a++)for(int b=0;b<=n-a;b++)v.push_back({a,b,n-a-b}); return v; }
static A3 conv(const A3& L,const A3& R){ A3 e{0,0,0}; for(int i=0;i<3;i++)for(int j=0;j<3;j++)e[abs(i-j)]+=L[i]*R[j]; return e; }
static bool brute(int m,int n,int k){
auto CN=comps(n),CM=comps(m),CK=comps(k);
for(const A3&be:CN)for(const A3&ga:CN)
for(int p00=0;p00<=min(be[0],ga[0]);p00++)
for(int p01=0;p01<=min(be[0]-p00,ga[1]);p01++){int p02=be[0]-p00-p01;if(p02<0||p02>ga[2])continue;
for(int p10=0;p10<=min(be[1],ga[0]-p00);p10++)
for(int p11=0;p11<=min(be[1]-p10,ga[1]-p01);p11++){int p12=be[1]-p10-p11;if(p12<0||p12>ga[2]-p02)continue;
int p20=ga[0]-p00-p10;if(p20<0||p20>be[2])continue;int p21=ga[1]-p01-p11;if(p21<0)continue;int p22=be[2]-p20-p21;if(p22<0)continue;
A3 ec0{p00+p11+p22,p01+p10+p12+p21,p02+p20};
for(const A3&al:CM)for(const A3&de:CK){
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial\legacy\mehrshad\bahar\mehrshad\wit.cpp

Lines: 7; SHA256: b6e8123a6514c40d3d7ee6b33cb26d3ce29be4e88ab527226b0e9745fefa5fc0

Automatic rule markers: contains addition-mod-3 expression

```text
// Print witness in count form: A=(x0,x1,x2) B-labels C-labels (matched) D=(w0,w1,w2)
#include "solver.h"
int main(int argc,char**argv){int n=atoi(argv[1]),m1=atoi(argv[2]),m2=atoi(argv[3]),k1=atoi(argv[4]),k2=atoi(argv[5]);auto core=buildCore(n);
for(int m=m1;m<=m2;m++)for(int k=k1;k<=k2;k++){Witness w; if(!solveAla(m,n,k,core,&w)){printf("m=%d k=%d NO\n",m,k);continue;}
auto L=buildLabeling(w); int x[3]={0},d[3]={0}; for(int v:L.A)x[v]++; for(int v:L.D)d[v]++;
printf("m=%2d k=%2d (m+k)%%3=%d  A=(%d,%d,%d) pairs:",m,k,(m+k)%3,x[0],x[1],x[2]); for(int i=0;i<n;i++)printf("%d%d ",L.B[i],L.C[i]);
printf(" D=(%d,%d,%d)\n",d[0],d[1],d[2]);}}
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial\legacy\mehrshad\bahar\mehrshad\yesall.cpp

Lines: 4; SHA256: bd8bffde7fb08de747e90c7f44de2867b9f43429f38fd974583875727d58e8ff

Automatic rule markers: 

```text
// For each n: is there any n for which NO graph is 3-cordial?  Check Ala(m,n,k) for small m,k.
#include "solver.h"
int main(){ for(int n=1;n<=40;n++){ auto core=buildCore(n); int yes=0,tot=0; for(int m=1;m<=6;m++)for(int k=m;k<=6;k++){tot++; if(solveAla(m,n,k,core,nullptr))yes++;}
printf("n=%d: %d/%d YES (1<=m<=k<=6)\n",n,yes,tot);} }
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial\legacy\mehrshad\bahar\mehrshad\zonebound.cpp

Lines: 42; SHA256: 1eed4d8af796b2285792f34fe8ddf62a6c7ee0b8f1581bf3aadfc7d9fde87e7f

Automatic rule markers: 

```text
// Zone upper edge (Theorem Z). Far-parity class: n odd, m even, k odd, N≡E≡0 (mod 3), k >= 2m+7n.
// Any solution has r odd >= 1 and r < q <= n, and then
//   k <= alpha(q,r)*m + beta(q,r)                 (from (R4),(R5) and |a|<=m-p ...)
//   k <= ((3q-4r)/r)*m + gamma(q,r)               (from p <= m)
// with (W = 2n-q-r, K1 = n(2n-1)/3, mu <= r):
//   alpha = [W(3q-4r) - 3q(q-r)] / [r(2n+2q-4r)]
//   beta  = {6(q-r)[2(n-r)W + 2(n-q-r+mu) - K1 - (q+r)(1-n)] - W[6K1 + 6q(1-n) + 2r(3-7n) + 12r(q+r) - 12mu]} / [2r(2n+2q-4r)]
//   gamma = [-3K1 + 3q(n-1) + r(7n-3) - 6r(q+r) + 6mu] / r
// B(m) = max over (q,r) of min(...).  Theorem: k > B(m) (and k>=2m+7n) => NOT 3-cordial.
// This program (1) checks the theorem against the exact solver, (2) prints the asymptotic slope alpha*(n).
#include "solver.h"
#include <thread>
#include <atomic>
typedef long double LD;
static LD Bm(int n,long long m,int* bq=nullptr,int* br=nullptr){
LD K1=(LD)n*(2*n-1)/3, best=-1e30;
for(int r=1;r<=n;r+=2) for(int q=r+1;q<=n;q++){ LD W=2*n-q-r, mu=r;
LD den=(LD)r*(2*n+2*q-4*r);
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial\legacy\mehrshad\bahar\mehrshad\zonecheck.cpp

Lines: 9; SHA256: f6396f4992421741d77e8126acc45df245bdd3f7b0b233dcc2d34b2f130f8b1f

Automatic rule markers: 

```text
#define FAMILY_LIB
#include "family3.cpp"
// For middle-zone n: every uncovered YES in the band must be in a far-parity class (m even, k odd, blocked)
// and satisfy k >= 2m - 3n  (i.e. near/above the line k=2m); print min(k-2m) and any violation.
int main(int argc,char**argv){ for(int n: {9,11,15,17,21,23}){ auto core=buildCore(n); int T=2*n*n+4*n; long long cnt=0,viol=0; int mn=1<<30;
for(int m=T;m<=T+36;m++) for(int k=m;k<=3*m;k++){ if(famAll(m,n,k,nullptr,nullptr,nullptr)) continue; if(!solveAla(m,n,k,core,nullptr)) continue;
cnt++; bool blocked = (m%2==0 && k%2==1 && ((n%6==3 && (m+k)%6==3) || (n%6==5 && (m+k)%6==5)));
mn=min(mn,k-2*m); if(!blocked) viol++; }
printf("n=%d: uncovered YES=%lld  min(k-2m)=%d  not-in-far-parity-class=%lld\n",n,cnt,mn,viol);} }
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial\legacy\mehrshad\bahar\mehrshad\zonedesc.cpp

Lines: 88; SHA256: 2305b4a0ad751d944611498658c84b6d45b26a233eaf78d11a9214cefb71c27d

Automatic rule markers: contains absolute-difference logic or text

```text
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
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial\legacy\mehrshad\bahar\mehrshad\zonerows.cpp

Lines: 37; SHA256: 53d7b0bf9e6234aca3efd08ef2403eb8f8e9a45ef5016ed15223cdf327cc680b

Automatic rule markers: 

```text
// Exact computation of the zone for the finitely many rows Mrow <= m < m0 (m even, zone class, k odd,
// k-2m >= CLO).  Upper limit for k: Theorem 18 (if m >= n-1): NO for k > max(2m+7n, B(m));
// otherwise Theorem 6/7 (k >= K*): the class is NO (far parity), so K* suffices.
// Output: results/zone_rows_n<n>.txt  (for every row: list of NO k's in the zone)
//         summary line on stdout.
#include "solver.h"
#include <thread>
#include <atomic>
typedef long double LD;
int n;
static LD Bm(long long m){ LD K1=(LD)n*(2*n-1)/3, best=-1e30;
for(int r=1;r<=n;r+=2) for(int q=r+1;q<=n;q++){ LD W=2*n-q-r, mu=r, den=(LD)r*(2*n+2*q-4*r);
LD al=(W*(3*q-4*r)-3.0L*q*(q-r))/den;
LD be=(6.0L*(q-r)*(2*(n-r)*W+2*(n-q-r+mu)-K1-(LD)(q+r)*(1-n)) - W*(6*K1+6.0L*q*(1-n)+2.0L*r*(3-7*n)+12.0L*r*(q+r)-12*mu))/(2*den);
LD ga=(-3*K1+3.0L*q*(n-1)+(LD)r*(7*n-3)-6.0L*r*(q+r)+6*mu)/r;
best=std::max(best,std::min(al*m+be,(LD)(3*q-4*r)/r*m+ga)); } return best; }
int main(int argc,char**argv){
n=atoi(argv[1]); long long CLO=atoll(argv[2]), Mrow=atoll(argv[3]), m0=atoll(argv[4]);
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial\legacy\mehrshad\bahar\mehrshad\zonesum.cpp

Lines: 13; SHA256: 179faabf92c46264186c7e03f538f03ae0bfdfad7cd505b13fca83afe9629c68

Automatic rule markers: 

```text
// Builds report/frag/zonesummary.html from results/zone_run_small.log and results/zone_run.log
#include <bits/stdc++.h>
using namespace std;
int main(){ map<int,array<long long,8>> D; // n -> {c0, tuples, m0, vfrom, vto, tested, mism, rowsNO}
for(string fn: {"results/zone_run_small.log","results/zone_run.log"}){ ifstream in(fn); string s; int cur=0;
while(getline(in,s)){ int n; long long a,b,c,d,e,f,g;
if(sscanf(s.c_str(),"n=%d CLO=%lld: active tuples=%lld (degenerate=%lld), m0=%lld",&n,&a,&b,&c,&d)==5){ cur=n; D[n][0]=a; D[n][1]=b; D[n][2]=d; }
else if(sscanf(s.c_str(),"verification m in [%lld,%lld]: tested=%lld yes=%lld mismatches=%lld",&a,&b,&c,&d,&e)==5){ D[cur][3]=a; D[cur][4]=b; D[cur][5]=c; D[cur][6]=e; }
else if(sscanf(s.c_str(),"n=%d rows [%lld,%lld): solver calls=%lld, NO points=%lld",&n,&a,&b,&c,&d)==5){ D[n][7]=d; } } }
FILE* f=fopen("report/frag/zonesummary.html","w");
fprintf(f,"<table class=\"t\"><tr><th>n</th><th>اولین خطِ ناحیه <span class=m>c<sub>0</sub></span></th><th>تعداد چندتایی‌های فعال</th><th><span class=m>m<sub>0</sub></span></th><th>راستی‌آزمایی (بازه‌ی m، نقاط، اختلاف)</th><th>نقاطِ «نیست» در سطرهای <span class=m>m &lt; m<sub>0</sub></span></th></tr>\n");
for(auto&[n,v]:D) fprintf(f,"<tr><td>%d</td><td>%lld</td><td>%lld</td><td>%lld</td><td dir=ltr>[%lld, %lld], %lld, %lld</td><td>%lld</td></tr>\n",n,v[0],v[1],v[2],v[3],v[4],v[5],v[6],v[7]);
fprintf(f,"</table>\n"); fclose(f); printf("ok (%zu rows)\n",D.size()); }
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial\legacy\mehrshad\bahar\mehrshad\zonetuples.cpp

Lines: 49; SHA256: eea045b7e0dac43fed87e582c1d5227a4516fb2af26874a9f717bbcfddd18d88

Automatic rule markers: 

```text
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
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial\legacy\mehrshad\boundary.cpp

Lines: 37; SHA256: e3534c2421a3190a90799f97cf0848a329372891beb7c203429610d71c3ae4bd

Automatic rule markers: contains absolute-difference logic or text

```text
#include <algorithm>
#include <array>
#include <cstdlib>
#include <iostream>
#include <vector>
using namespace std;
using A3=array<int,3>;
static bool bal(const A3&c){return *max_element(c.begin(),c.end())-*min_element(c.begin(),c.end())<=1;}
static vector<A3> comps(int n){vector<A3> v;for(int a=0;a<=n;a++)for(int b=0;b<=n-a;b++)v.push_back({a,b,n-a-b});return v;}
static A3 conv(const A3&L,const A3&R){A3 e{0,0,0};for(int i=0;i<3;i++)for(int j=0;j<3;j++)e[abs(i-j)]+=L[i]*R[j];return e;}
static bool is_yes(int m,int n,int k){
auto CN=comps(n),CM=comps(m),CK=comps(k);
for(const A3&be:CN)for(const A3&ga:CN)
for(int p00=0;p00<=min(be[0],ga[0]);p00++)
for(int p01=0;p01<=min(be[0]-p00,ga[1]);p01++){int p02=be[0]-p00-p01;if(p02<0||p02>ga[2])continue;
for(int p10=0;p10<=min(be[1],ga[0]-p00);p10++)
for(int p11=0;p11<=min(be[1]-p10,ga[1]-p01);p11++){int p12=be[1]-p10-p11;if(p12<0||p12>ga[2]-p02)continue;
int p20=ga[0]-p00-p10;if(p20<0||p20>be[2])continue;int p21=ga[1]-p01-p11;if(p21<0)continue;int p22=be[2]-p20-p21;if(p22<0)continue;
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial\legacy\mehrshad\construct_t1.cpp

Lines: 132; SHA256: ed8a4b4383938b3f8840dda75cf1fd46c478542c3549feba8967e53e144f3334

Automatic rule markers: contains absolute-difference logic or text

```text
// Explicit CONSTRUCTION of a 3-equitable labeling for Ala(m, matching-core, k)
// [t=1], edge rule |f(u)-f(v)|. For every "YES" (m,n,k) it builds a concrete
// labeling and VERIFIES it directly on the full edge set; for "NO" it prints
// NOT 3-CORDIAL. Output format matches ala_3_equitable_with_labelings.txt.
//
// IDEA (why it works): under |i-j| a uniform 3-coloring makes edge labels come
// out 3:4:2 (too many 1's, too few 2's), and vertex-balance forces ~N/3 color-1
// vertices which pump even more label-1 edges. So we do NOT balance each part;
// instead we SEARCH the colour-count vectors alpha(A),beta(B),gamma(C),delta(D)
// and the matched-pair table P (which fixes the core edge colours) -- for t=1
// the whole labeling is determined by these counts, so this search is exact and
// finds a labeling exactly when one exists. We then realize it concretely.
//
// Usage:
//   construct_t1 NMAX MK        -> writes construct_t1_labelings.txt for
//                                   2<=n<=NMAX, 1<=m<=k<=MK
//   construct_t1 --one m n k    -> prints one case to stdout
#include <algorithm>
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial\legacy\mehrshad\FINDINGS_t1.md

Lines: 82; SHA256: 4ce3d928c220d618528bc859bb43cc11613d2281f97779d22ef9c0a31e220d5c

Automatic rule markers: 

```text
# گراف علا Ala(m, G, k) — برچسب‌گذاری ۳-equitable: یافته‌ها
> ⚠️ **هشدار (۲۰۲۶-۰۹-۱۵):** بخشِ «قانون برای n≥۷» در این فایل **بیش‌ازحد خوش‌بینانه**
> است و بعداً نقض شد (موارد NOTِ نامتقارن با kِ بزرگ در n≥۷ هم وجود دارند). مرجعِ درستِ
> فعلی: `STATUS_ادامه_کار.md`. قضیه‌ی زوجیت یک شرطِ **کافیِ** اثبات‌شده است، نه دسته‌بندیِ کامل.
قاعده‌ی درست یال: `f*(uv) = |f(u) − f(v)|`، رنگ‌ها از `{0,1,2}`.
گراف ۳-equitable است ⇔ شمارش رأس‌های رنگ ۰،۱،۲ دوبه‌دو حداکثر ۱ اختلاف داشته باشند
**و** شمارش یال‌های برچسب ۰،۱،۲ هم دوبه‌دو حداکثر ۱ اختلاف داشته باشند.
نمادها: A(m)، B(n)، C(n)، D(k)؛ هسته‌ی G یک گراف دوبخشیِ t-منتظم بین B و C است.
`v = k` (یعنی D همان k = v رأس دارد). برای t=1 هسته یک **تطابق کامل** است.
تعداد رأس‌ها: N = m + 2n + k.   تعداد یال‌ها: E = n(m + k + t).
---
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial\legacy\mehrshad\period_check.cpp

Lines: 41; SHA256: f4834ce61f0c14a400880d94ad360c2ad435b1fd15e16712349da0592d7b5754

Automatic rule markers: contains absolute-difference logic or text

```text
#include <algorithm>
#include <array>
#include <cstdlib>
#include <iostream>
#include <map>
#include <set>
#include <vector>
using namespace std;
using A3=array<int,3>;
static bool bal(const A3&c){return *max_element(c.begin(),c.end())-*min_element(c.begin(),c.end())<=1;}
static vector<A3> comps(int n){vector<A3> v;for(int a=0;a<=n;a++)for(int b=0;b<=n-a;b++)v.push_back({a,b,n-a-b});return v;}
static A3 conv(const A3&L,const A3&R){A3 e{0,0,0};for(int i=0;i<3;i++)for(int j=0;j<3;j++)e[abs(i-j)]+=L[i]*R[j];return e;}
static bool is_yes(int m,int n,int k){
auto CN=comps(n),CM=comps(m),CK=comps(k);
for(const A3&be:CN)for(const A3&ga:CN)
for(int p00=0;p00<=min(be[0],ga[0]);p00++)
for(int p01=0;p01<=min(be[0]-p00,ga[1]);p01++){int p02=be[0]-p00-p01;if(p02<0||p02>ga[2])continue;
for(int p10=0;p10<=min(be[1],ga[0]-p00);p10++)
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial\legacy\mehrshad\PROOF_NOT_t1.md

Lines: 77; SHA256: c8a4dce76ce8202d3cb4104922fcac0a273ddff029eac3c4dc063fa678843b24

Automatic rule markers: 

```text
# اثباتِ ناممکن‌بودنِ ۳-equitable برای خانواده‌ی اصلیِ موارد بدون‌جواب (t=1)
قاعده‌ی یال: `|f(u) − f(v)|`. هسته تطابق (t=1). نمادها: A(m),B(n),C(n),D(k).
N = m+2n+k (تعداد رأس)، E = n(m+k+1) (تعداد یال).
## گزاره
اگر **m و k زوج** و **n فرد** باشند و علاوه بر آن
- n ≡ ۳ (mod ۶) و m+k ≡ ۰ (mod ۶)، **یا**
- n ≡ ۵ (mod ۶) و m+k ≡ ۲ (mod ۶)،
آنگاه Ala(m, تطابق, k) هرگز ۳-equitable **نیست**.
(این دقیقاً همان خانواده‌ی «قانونِ NOT» برای n≥۷ است؛ به‌طور جامع تأیید شد که این
گزاره‌ی زوجیت برای n≥۷ **دقیقاً** برابر مجموعه‌ی موارد بدون‌جواب است — نه کمتر نه بیشتر.)
## گام ۱: همه‌ی درجه‌ها فرد می‌شوند
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial\legacy\mehrshad\proof_t1.tex

Lines: 205; SHA256: e1dd9ff6545baa1133f12ef62b3b73a50e341d447f23f33eebe7822bfa792343

Automatic rule markers: 

```text
\documentclass[11pt]{article}
\usepackage[margin=1in]{geometry}
\usepackage{amsmath,amssymb,amsthm}
\usepackage{enumitem}
\newtheorem{theorem}{Theorem}
\newtheorem{lemma}{Lemma}
\newtheorem{corollary}{Corollary}
\theoremstyle{definition}
\newtheorem{remark}{Remark}
\newcommand{\Ala}{\mathrm{Ala}}
\newcommand{\Zt}{\{0,1,2\}}
\title{A parity obstruction to $3$-equitable labelings of the Ala graph
with a perfect-matching core}
\author{}
\date{}
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial\legacy\mehrshad\proof_t1_fa.tex

Lines: 263; SHA256: 35a5268c98728ed4797c68de99d100d1e9b13efc8f2e4e8d5273f17932fb6a4d

Automatic rule markers: 

```text
%=====================================================================
%  برچسب‌گذاری ۳-کوردیالِ (۳-equitable) گراف‌های علا — اثباتِ ناممکن‌بودن
%  حالتِ هسته‌ی تطابق (t=1)
%  کامپایل: XeLaTeX  (به‌همراه فونتِ XB Yas.ttf در کنارِ همین فایل)
%=====================================================================
\documentclass[11pt,a4paper]{article}
% --- بسته‌های ریاضی ---
\usepackage{amsmath, amssymb, amsthm}
\usepackage{geometry}
\geometry{margin=2.5cm, top=3cm, bottom=3cm}
\usepackage{array}
\usepackage{booktabs}
\usepackage{hyperref}
\hypersetup{colorlinks=true, linkcolor=blue!55!black, citecolor=green!45!black, urlcolor=blue!55!black}
% --- رسمِ گراف‌ها ---
\usepackage{tikz}
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial\legacy\mehrshad\README_ساخت_t1.md

Lines: 66; SHA256: 07681eb2e0801d6ea978a64919bbfd5d441c158a4689992353597bb1720711c7

Automatic rule markers: 

```text
# الگوریتم ساختِ برچسب‌گذاری ۳-equitable برای Ala(m, تطابق, k)  —  حالت t=1
قاعده‌ی یال: `f*(uv) = |f(u) − f(v)|`. برای t=1 هسته یک **تطابق کامل** است (b_i با c_i).
## ۱) چرا این مسئله سخت است؟ (ایده‌ی اصلی)
اگر رنگ‌ها را «یکنواخت» (هر رنگ ~ یک‌سوم) پخش کنیم، چون یال = قدرمطلق اختلاف،
برچسبِ یال‌ها با نسبت **۳ : ۴ : ۲** درمی‌آید (برچسب‌های ۰ : ۱ : ۲):
- برچسب ۰ از زوج‌های هم‌رنگ (۳ نوع: {0,0},{1,1},{2,2})،
- برچسب ۱ از زوج‌های {0,1} و {1,2} (۴ حالت)،
- برچسب ۲ فقط از زوج {0,2} (۲ حالت).
پس **برچسب ۱ ذاتاً زیاد و برچسب ۲ ذاتاً کم** تولید می‌شود. از طرفی تعادلِ رأس‌ها
ما را مجبور می‌کند حدود N/3 رأسِ رنگ‌۱ داشته باشیم، و هر رأسِ رنگ‌۱ در بخش‌های
«کامل‌دوبخشی» (A–B و C–D) کلی یالِ برچسب‑۱ می‌سازد → e(1) بیش از حد بزرگ می‌شود.
این دقیقاً **مکانیزم شکست** است (در موارد بدون‌جواب، e(1) با اختلاف ۲ زیاد می‌ماند).
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial\legacy\mehrshad\STATUS_ادامه_کار.md

Lines: 142; SHA256: 7588a778ac1999314fe1e8d7d784d0313831f4eaee86589f60be1756b81dac34

Automatic rule markers: 

```text
# سندِ وضعیت و ادامه‌ی کار — ۳-equitable گرافِ علا (حالت t=1)
**تاریخ:** ۲۰۲۶-۰۹-۱۵    **پوشه‌ی کار:** `C:\0Me\IUST\Graceful\Cordial\3-cordial\legacy\mehrshad`
> این سند برای این است که اگر بعداً برگشتی، کلِ کاری که کردیم، چیزهایی که ثابت شد،
> اشتباهاتی که تصحیح شد، و قدم‌های بعدی را کامل به‌یاد بیاوریم.
---
## ۰. مسئله دقیقاً چیست
گرافِ **علا** `Ala(m, G, k)`: چهار لایه‌ی مستقلِ رأسی
`A(m), B(n), C(n), D(k)`؛ یال‌ها: A کامل به B (`K_{m,n}`)، D کامل به C (`K_{n,k}`)،
و هسته‌ی مرکزی G یک گرافِ دوبخشیِ **t-منتظم** بین B و C.
- `|V| = N = m+2n+k`،   `|E| = E = n(m+k+t)`.
- **حالتِ t=1** = هسته یک **تطابقِ کامل** `b_i c_i` است. تمرکزِ فعلی روی همین است.
**برچسب‌گذاریِ ۳-equitable (که کاربر «۳-کوردیال» صدا می‌زند):**
`f:V→{0,1,2}`، برچسبِ یال = **`|f(u)−f(v)|`** (قدرمطلقِ تفاضل).
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial\legacy\mehrshad\t1_scan.cpp

Lines: 68; SHA256: 94eb0bf52bc429816befc0a5cb53c23bc83388131dfa76d80cbe8f4b08066064

Automatic rule markers: contains absolute-difference logic or text

```text
// Exact classification of Ala(m, matching-core, k) [t=1] for 3-EQUITABLE
// labeling (edge = |f(u)-f(v)|). Count-based exhaustive search: for t=1 the
// whole problem depends only on the colour-count vectors, so this is exact.
//
//   A(m) complete to B(n); B-C a perfect matching (n pairs); C(n) complete to D(k).
//   P = 3x3 table of matched-pair colour types (row = B colour, col = C colour),
//       sum(P) = n, rowSums = beta (B counts), colSums = gamma (C counts).
//   core edge counts: e0=P00+P11+P22, e1=P01+P10+P12+P21, e2=P02+P20.
//   AB edges depend on (alpha,beta); CD edges on (gamma,delta), rule |i-j|.
//
// Prints, for each (m,n,k) with m<=k, whether it is 3-equitable (YES/NO).
#include <algorithm>
#include <array>
#include <cstdlib>
#include <iostream>
#include <vector>
using namespace std;
using A3=array<int,3>;
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial-additive\legacy\Ala_3Cordial_FA.tex

Lines: 830; SHA256: 8bc388cc6adfa8922eeb655ce111b2a792ad02b1d9a68bda779c773d75536835

Automatic rule markers: 

```text
%=====================================================================
%  برچسب‌گذاری ۳-کوردیالِ گراف‌های علا
%  نسخه‌ی بازنویسی‌شده، دقیق و صادقانه (با شکل‌های گراف)
%  کامپایل: XeLaTeX  (به‌همراه فونتِ XB Yas.ttf در کنارِ همین فایل)
%=====================================================================
\documentclass[11pt,a4paper]{article}
% --- بسته‌های ریاضی ---
\usepackage{amsmath, amssymb, amsthm}
\usepackage{geometry}
\geometry{margin=2.5cm, top=3cm, bottom=3cm}
\usepackage{array}
\usepackage{booktabs}
\usepackage{hyperref}
\hypersetup{colorlinks=true, linkcolor=blue!55!black, citecolor=green!45!black, urlcolor=blue!55!black}
% --- رسمِ گراف‌ها ---
\usepackage{tikz}
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial-additive\legacy\ala_cordial.hpp

Lines: 117; SHA256: 9a2069520133daf06d4d96ac85ac9dbbdff162ee6a447a5e080ade856ec6506f

Automatic rule markers: contains addition-mod-3 expression

```text
// ala_cordial.hpp
// ---------------------------------------------------------------------------
// Shared definitions for 3-cordial (Z_3-cordial) labelings of the Ala graph.
//
// Ala(m, G_BC, v):
//   A = {a_0..a_{m-1}}, B = {b_0..b_{n-1}}, C = {c_0..c_{n-1}}, D = {d_0..d_{v-1}}
//   E_AB : complete bipartite between A and B          (m*n edges)
//   E_BC : the t-regular bipartite core G_BC           (n*t edges)
//   E_CD : complete bipartite between C and D          (n*v edges)
//   |V| = m + 2n + v ,  |E| = n(m + t + v).
//
// A 3-cordial (Z_3-cordial) labeling is f : V -> {0,1,2} with induced edge
// label f*(uv) = (f(u)+f(v)) mod 3 such that BOTH the three vertex-color
// classes and the three edge-color classes differ pairwise by at most 1.
//
// This header gives a fully explicit, structure-aware verifier that rebuilds
// every edge of the concrete graph. It is deliberately simple and independent
// of any solver, so it can serve as an impartial referee.
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial-additive\legacy\Ala_Graph_3Cordiality_Paper.tex

Lines: 77; SHA256: 6e3a40e7d629b22099719b34437ebba1c41ab5734c91865a6bb7e8d54cad324f

Automatic rule markers: 

```text
\documentclass[11pt,a4paper]{article}
\usepackage{amsmath, amssymb, amsthm}
\usepackage{geometry}
\geometry{margin=1in}
\usepackage{hyperref}
\usepackage{authblk}
\newtheorem{theorem}{Theorem}[section]
\newtheorem{lemma}[theorem]{Lemma}
\newtheorem{definition}[theorem]{Definition}
\newtheorem{conjecture}[theorem]{Conjecture}
\title{A Constructive Proof on the $\mathbb{Z}_3$-Cordiality of the Ala Graph Family}
\author{Mehrnaz Hosseini}
\affil{Department of Computer Engineering}
\date{\today}
\begin{document}
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial-additive\legacy\ANALYSIS.md

Lines: 168; SHA256: 8f71bf5347a57173777c9e3e6bd4b049ab1953c683dda429d78ad3c4b732d603

Automatic rule markers: 

```text
# 3-Cordial Labeling of the Ala Graph — برچسب‌گذاری ۳-کوردیال گراف علا
نویسنده: mehrshad · هسته‌ی موردنظر: تطبیقِ کامل (perfect-matching core, `t = 1`)
---
## ۱. مفهوم کوردیال و ۳-کوردیال (definitions)
برای گراف $G=(V,E)$:
* **Cordial (کوردیال کلاسیک، Cahit):** تابع $f:V\to\{0,1\}$، و برچسب هر یال $uv$ برابر $|f(u)-f(v)|$. شرط: تعداد رئوسِ ۰ و ۱ حداکثر ۱ اختلاف داشته باشند، و همین‌طور تعداد یال‌های ۰ و ۱.
* **۳-کوردیال ($\mathbb{Z}_3$-cordial، تعمیم Hovey):** تابع
$$f:V\to \mathbb{Z}_3=\{0,1,2\},\qquad f^*(uv)=\big(f(u)+f(v)\big)\bmod 3 .$$
گراف **۳-کوردیال** است هرگاه هم سه کلاسِ رنگِ **رئوس** و هم سه کلاسِ رنگِ **یال‌ها** دوبه‌دو حداکثر ۱ واحد اختلاف داشته باشند:
$$\big|\,v_f(i)-v_f(j)\,\big|\le 1,\qquad \big|\,e_f(i)-e_f(j)\,\big|\le 1\qquad (i,j\in\mathbb{Z}_3).$$
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial-additive\legacy\ANALYSIS_general.md

Lines: 136; SHA256: cb9b551f2b20a25466aecc9299800941c044a98b5ce0d25de197e761a5c364c1

Automatic rule markers: 

```text
# 3-Cordiality of the general Ala graph $\mathrm{Ala}(m,G,v)$ — تجزیه‌ی مسئله و اثبات
هدف: اثباتِ اینکه گرافِ علا با هسته‌ی **دلخواهِ** $t$-منتظم ($1\le t\le n-1$) سه‌کوردیال است، و ارائه‌ی یک **الگوی برچسب‌گذاری** صریح.
خلاصه‌ی وضعیت (صادقانه): مسئله را به چند بخش شکستم. بخش‌های ۱، ۲، ۳ (و حالتِ $t=1$) **کاملاً اثبات** شده‌اند. کلِ قضیه به **یک لمِ محوری** (لمِ هسته) فروکاسته می‌شود که برای $t=1$ اثباتِ بسته دارد و برای همه‌ی هسته‌ها تا $n=8$ (۳۸۴ کلاس، همه‌ی $t$) **به‌طور محاسباتی تأیید** شده است؛ برای حالتِ کلی یک فروکاستِ تمیز (به «افرازِ صفرمجموع») ارائه شده که مسیرِ اثبات است.
---
## بخش ۰ — دو نامتغیّرِ مسئله
برای $f:V\to\mathbb{Z}_3$ دو بردار تعریف می‌کنیم:
* بردارِ رئوس $\mathbf{v}=(v_0,v_1,v_2)$: تعداد رئوس هر رنگ.
* بردارِ یال‌ها $\mathbf{e}=(e_0,e_1,e_2)$: تعداد یال‌ها با رنگِ $f(u)+f(w)\bmod3$.
گراف سه‌کوردیال است $\iff$ هر دو بردار «متوازن تا ۱» باشند (بیشینه منهای کمینه $\le1$).
نمادها: $\alpha,\beta,\gamma,\delta$ = بردارهای شمارشِ رنگِ لایه‌های $A,B,C,D$. کانولوشن:
$$\mathrm{conv}(x,y)_s=\sum_{i+j\equiv s}x_i y_j .$$
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial-additive\legacy\construct.cpp

Lines: 314; SHA256: 06ad21c0bf41ab40d5624e4262755f371a7c3d60c08d02b4bc9a4087474e25b2

Automatic rule markers: contains addition-mod-3 expression

```text
// construct.cpp
// ---------------------------------------------------------------------------
// Explicit 3-cordial (Z_3-cordial) labeling of Ala(m, Gmatch, v), the Ala graph
// with a PERFECT-MATCHING central core (t = 1), for ALL positive m, n, v.
//
// KEY REDUCTION (why this is an exact method, not a heuristic):
//   For the matching core the graph is completely determined, up to the choice
//   of labeling, by four color-count objects:
//       alpha = color counts of A   (sum = m)
//       delta = color counts of D   (sum = v)
//       P[x][y] = # of matched pairs (b_i, c_i) with (f(b_i),f(c_i)) = (x,y)
//                                     (sum = n)
//   Because E_AB and E_CD are COMPLETE bipartite, their induced edge-color
//   counts depend only on the count vectors:
//       edgecolors(E_AB) = conv(alpha, beta),   beta  = row sums of P  (= B counts)
//       edgecolors(E_CD) = conv(gamma, delta),  gamma = col sums of P  (= C counts)
//   where conv(x,y)[s] = sum_i x[i]*y[(s-i) mod 3].
//   The matching contributes edge colors  match(P)[s] = sum_{x+y=s} P[x][y].
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial-additive\legacy\construct_general.cpp

Lines: 254; SHA256: 540704d881b95ebe26303e097a9373b3b16dbbc214fd17afe261389cf0417a7e

Automatic rule markers: contains addition-mod-3 expression

```text
// construct_general.cpp
// ---------------------------------------------------------------------------
// General 3-cordial constructor for Ala(m, G, v) with an ARBITRARY t-regular
// core G (1 <= t <= n-1).
//
// SCHEME (structure-aware, but a clean two-stage pattern):
//   Stage 1 -- color B and C, each balanced within 1. For a fixed balanced B
//     coloring, a DP over C enumerates every achievable pair
//         (gamma = C color counts,  kappa = core edge-color counts).
//     We keep those with gamma balanced within 1. (Depends only on G; cached.)
//   Stage 2 -- A/D correction. Because E_AB and E_CD are complete bipartite,
//     their edge colors are conv(alpha,beta) and conv(gamma,delta), functions of
//     counts only. Pick color counts alpha (A, sum m), delta (D, sum v) with
//         vertices: alpha+beta+gamma+delta            balanced within 1,
//         edges:    conv(alpha,beta)+kappa+conv(gamma,delta) balanced within 1.
//
// Every produced labeling is re-checked edge-by-edge by ala_cordial.hpp.
// Modes:
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial-additive\legacy\core.hpp

Lines: 130; SHA256: 34b60e49c2c4d800379d3e3bc4598596b34dd6be2c99792545cc6921425900aa

Automatic rule markers: contains addition-mod-3 expression

```text
// core.hpp
// ---------------------------------------------------------------------------
// t-regular bipartite core: enumeration (up to side-preserving isomorphism)
// and the "Core Lemma" search -- a balanced 3-coloring of B and C whose induced
// core edge colors are balanced within 1. Shared by core_lemma.cpp and
// construct_general.cpp.
// ---------------------------------------------------------------------------
#pragma once
#include <algorithm>
#include <array>
#include <cstdint>
#include <functional>
#include <numeric>
#include <unordered_map>
#include <vector>
namespace core {
using std::array;
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial-additive\legacy\core_lemma.cpp

Lines: 33; SHA256: f004935a11353a295ff92c3ccca2ba0677554c3d57ef783116cfc98887d4304e

Automatic rule markers: 

```text
// core_lemma.cpp  -- CORE LEMMA test (see core.hpp).
//
// For every t-regular bipartite core G (up to side-preserving isomorphism),
// verify there is a balanced 3-coloring of B and C whose induced core edge
// colors are balanced within 1.  Usage: ./core_lemma [NMAX]
#include "core.hpp"
#include <cstdio>
#include <cstdlib>
#include <string>
int main(int argc, char** argv) {
int NMAX = argc >= 2 ? atoi(argv[1]) : 8;
long long tested = 0, failed = 0;
std::string firstFail;
for (int n = 2; n <= NMAX; ++n) {
for (int t = 1; t < n; ++t) {
auto graphs = core::enumerate(n, t);
for (size_t gi = 0; gi < graphs.size(); ++gi) {
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial-additive\legacy\core_lemma_experiments.py

Lines: 134; SHA256: a190c48e4250079e4e9bdf796efe4b36cd981d8c25831ee548ad2f8c4ea9b594

Automatic rule markers: contains addition-mod-3 expression

```text
# core_lemma_experiments.py
# ---------------------------------------------------------------------------
# Reproducible experiments behind Section 5 of Ala_3Cordial_FA.tex.
# Writes a saved report to core_lemma_experiments_out.txt.
#
# Tests, for 3 | n (where the whole problem reduces to the Core Lemma):
#   (E1) Circulant cores: index coloring f(b_i)=g(c_j)=idx mod 3 gives EXACT
#        balance beta=gamma=(n/3), kappa=(nt/3).  [Theorem 5.1]
#   (E2) Abelian Cayley cores on Z3xZ3 (incl. non-circulant): phi-coloring gives
#        EXACT balance.                                        [Theorem 5.4]
#   (E3) FULL Core Lemma (search over balanced f, DP over g): a within-1 g always
#        exists -> never fails.
#   (E4) EXACT Core Lemma (Conjecture 5.x): searching over f, an exactly-balanced
#        kappa is always reachable -> never fails.
#
#   run:  py core_lemma_experiments.py
# ---------------------------------------------------------------------------
import itertools, random
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial-additive\legacy\crosscheck.py

Lines: 77; SHA256: 440b714a493b81c9ab346253706692eee8184d53df19ea2b55dc61deaae06ae9

Automatic rule markers: contains addition-mod-3 expression

```text
#!/usr/bin/env python3
# Independent cross-check (pure Python, no shared code with the C++ constructor
# or its verifier) of entries in ala_general_3cordial_labelings.txt.
# Rebuilds every edge of Ala(m,G,v) from scratch and checks 3-cordiality.
import re, sys, random
def balanced(counts):
return max(counts) - min(counts) <= 1
def check_entry(m, n, v, core_rows, A, B, C, D):
assert len(A) == m and len(B) == n and len(C) == n and len(D) == v
# vertex classes
vc = [0, 0, 0]
for x in A + B + C + D:
vc[x] += 1
# edge classes
ec = [0, 0, 0]
# E_AB complete
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial-additive\legacy\eq3_analyze.py

Lines: 66; SHA256: 5795e903670b4a64826422d9e2d02d90bfa09f207f2c5139b62e4bc09d076277

Automatic rule markers: 

```text
# eq3_analyze.py
# Reads eq3_matching_results.txt (from eq3_classify) and searches for the exact
# predicate characterizing when the matching-core Ala(m,G_match,v) is NOT
# 3-equitable. Writes eq3_analysis.txt.
import re
from collections import defaultdict
fails = set(); allc = set()
for line in open("eq3_matching_results.txt", encoding="utf-8", errors="replace"):
mm = re.search(r'm=(\d+) n=(\d+) v=(\d+) : (\S+)', line)
if not mm: continue
m, n, v, verd = int(mm[1]), int(mm[2]), int(mm[3]), mm[4]
allc.add((m, n, v))
if verd.startswith("NOT"): fails.add((m, n, v))
OUT = open("eq3_analysis.txt", "w", encoding="utf-8")
def log(*a):
s = " ".join(str(x) for x in a); print(s); OUT.write(s+"\n")
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial-additive\legacy\eq3_classify.cpp

Lines: 111; SHA256: af831cb9fa8a156b23adbb6a905515edcc7b08b88f33f9f60dd3daaca4227273

Automatic rule markers: contains absolute-difference logic or text

```text
// eq3_classify.cpp
// 3-EQUITABLE labeling of the matching-core Ala(m,G_match,v).  edge label=|f(u)-f(v)|.
// Vertex counts balanced within 1 AND edge-label counts balanced within 1.
// EXACT (count reduction is valid for t=1). For each (m,n,v):
//   - if 3-equitable: reconstruct an explicit labeling A,B,C,D, verify edge-by-edge, print it.
//   - else: print the CLOSEST labeling (min edge imbalance) so the obstruction is visible.
// Writes eq3_matching_results.txt (summary) and eq3_matching_labelings.txt (full labels).
#include <bits/stdc++.h>
using namespace std;
typedef array<int,3> V3;
static inline int imbal(int a,int b,int c){return max({a,b,c})-min({a,b,c});}
static inline bool w1(int a,int b,int c){return imbal(a,b,c)<=1;}
static inline V3 absform(const V3&p,const V3&q){
return { p[0]*q[0]+p[1]*q[1]+p[2]*q[2],
p[0]*q[1]+p[1]*q[0]+p[1]*q[2]+p[2]*q[1],
p[0]*q[2]+p[2]*q[0] };
}
vector<V3> comps(int s){ vector<V3> o; for(int a=0;a<=s;++a)for(int b=0;b<=s-a;++b)o.push_back({a,b,s-a-b}); return o; }
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial-additive\legacy\eq3_match.cpp

Lines: 58; SHA256: 1599a19afbbb083095f98fcc3801d1ee6dafc61bcf5bbf50c5fbc68e034cedc1

Automatic rule markers: 

```text
// 3-equitable classification for the matching-core Ala(m, G_match, v).
// edge label = |f(u)-f(v)|. EXACT count-reduction (valid for t=1).
#include <bits/stdc++.h>
using namespace std;
typedef array<int,3> V3;
static inline bool w1(int a,int b,int c){int lo=min({a,b,c}),hi=max({a,b,c});return hi-lo<=1;}
static inline V3 absform(const V3&p,const V3&q){
return { p[0]*q[0]+p[1]*q[1]+p[2]*q[2],
p[0]*q[1]+p[1]*q[0]+p[1]*q[2]+p[2]*q[1],
p[0]*q[2]+p[2]*q[0] };
}
vector<V3> comps(int s){ vector<V3> o; for(int a=0;a<=s;++a)for(int b=0;b<=s-a;++b)o.push_back({a,b,s-a-b}); return o; }
// distinct (beta,gamma,core) triples for matching core of size n
struct Tri{V3 beta,gamma,core;};
vector<Tri> triples(int n){
set<array<int,9>> seen; vector<Tri> out;
// P entries p00..p22 sum n
for(int p00=0;p00<=n;++p00)for(int p01=0;p01<=n-p00;++p01)for(int p02=0;p02<=n-p00-p01;++p02)
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial-additive\legacy\eq3_probe.cpp

Lines: 27; SHA256: fd3963e19c6435c4eb979942507767e2b9344581213b4ad85c661bfa7f68a380

Automatic rule markers: 

```text
#include <bits/stdc++.h>
using namespace std;
typedef array<int,3> V3;
static inline int imb(int a,int b,int c){return max({a,b,c})-min({a,b,c});}
static inline V3 absform(const V3&p,const V3&q){return {p[0]*q[0]+p[1]*q[1]+p[2]*q[2],p[0]*q[1]+p[1]*q[0]+p[1]*q[2]+p[2]*q[1],p[0]*q[2]+p[2]*q[0]};}
vector<V3> comps(int s){vector<V3> o;for(int a=0;a<=s;++a)for(int b=0;b<=s-a;++b)o.push_back({a,b,s-a-b});return o;}
struct Tri{V3 beta,gamma,core;};
vector<Tri> triples(int n){set<array<int,9>> seen;vector<Tri> out;
for(int a=0;a<=n;++a)for(int b=0;b<=n-a;++b)for(int c=0;c<=n-a-b;++c)for(int d=0;d<=n-a-b-c;++d)for(int e=0;e<=n-a-b-c-d;++e)for(int f=0;f<=n-a-b-c-d-e;++f)for(int g=0;g<=n-a-b-c-d-e-f;++g)for(int h=0;h<=n-a-b-c-d-e-f-g;++h){int i=n-a-b-c-d-e-f-g-h;
V3 be={a+b+c,d+e+f,g+h+i},ga={a+d+g,b+e+h,c+f+i},co={a+e+i,b+d+f+h,c+g};
array<int,9> k={be[0],be[1],be[2],ga[0],ga[1],ga[2],co[0],co[1],co[2]};
if(seen.insert(k).second)out.push_back({be,ga,co});}
return out;}
bool feas(int m,int n,int v,const vector<Tri>&T,const vector<V3>&CM,const vector<V3>&CV){
for(auto&t:T)for(auto&a:CM){V3 e=absform(a,t.beta);int u0=a[0]+t.beta[0]+t.gamma[0],u1=a[1]+t.beta[1]+t.gamma[1],u2=a[2]+t.beta[2]+t.gamma[2];
for(auto&d:CV){if(imb(u0+d[0],u1+d[1],u2+d[2])>1)continue;V3 ec=absform(t.gamma,d);
if(imb(e[0]+t.core[0]+ec[0],e[1]+t.core[1]+ec[1],e[2]+t.core[2]+ec[2])<=1)return true;}}
return false;}
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial-additive\legacy\random_evidence.cpp

Lines: 87; SHA256: 1c395a76d3f7629f6815a72668621adfad8f3d0c17866b3e452f3be3c6dc47d2

Automatic rule markers: 

```text
// random_evidence.cpp
// ---------------------------------------------------------------------------
// Evidence for the Core Lemma BEYOND the exhaustive n<=8 range: sample random
// t-regular bipartite cores for larger n and test whether a balanced B,C
// coloring with balanced core edges exists (core::coreLemma).
//
// A random t-regular bipartite graph is built as a union of t edge-disjoint
// random perfect matchings (retry on collision).
//
// usage: ./random_evidence [nmax] [samplesPerNt] [seed]
// ---------------------------------------------------------------------------
#include "core.hpp"
#include <cstdio>
#include <cstdlib>
#include <random>
static bool randomTRegular(int n, int t, std::mt19937& rng, core::Graph& G) {
for (int attempt = 0; attempt < 200; ++attempt) {
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial-additive\legacy\README.md

Lines: 42; SHA256: 7c19178ce1f9b09140da7e755acefe58153af1253a737a747ab4a6e387287767

Automatic rule markers: 

```text
# mehrshad — 3-cordiality of the Ala graph
اثبات و ساختِ **برچسب‌گذاری ۳-کوردیال** ($\mathbb{Z}_3$-cordial) برای گراف علا $\mathrm{Ala}(m,G,v)$.
## نتایج
- **هسته‌ی تطبیقِ کامل ($t=1$):** $\mathrm{Ala}(m,G_{\mathrm{match}},v)$ برای **همه‌ی** $m,n,v$ سه‌کوردیال است — اثباتِ کامل با ساختِ صریح و گواهِ ۲۷ کلاسه. ← [`ANALYSIS.md`](ANALYSIS.md)
- **هسته‌های دوری (circulant) با $3\mid n$ (نتیجه‌ی تازه، اثباتِ کامل):** با رنگ‌آمیزیِ اندیسیِ $f(b_i)=g(c_j)=\cdot\bmod3$، بردارهای $\beta,\gamma,\kappa$ دقیقاً متوازن می‌شوند؛ پس $\mathrm{Ala}(m,G_{\mathrm{circ}},v)$ برای هر $m,v$ سه‌کوردیال است. تعمیمِ اکیدِ حالتِ تطبیقی. ← بخشِ ۵ مقاله.
- **هسته‌ی عمومیِ $t$-منتظم ($1\le t\le n-1$):** یک **الگوی دو مرحله‌ای** (لمِ هسته + اصلاحِ $A/D$). قضیه برای $3\mid n$ کاملاً اثبات شده (مشروط بر لمِ هسته). شکافِ باقی‌مانده به یک مسئله‌ی توازنِ «قطرهای شکسته»ی ماتریسِ $3\times3$ بازصورت‌بندی شده و برای حالتِ غیرِدوری **باز** است (حدس). ← [`ANALYSIS_general.md`](ANALYSIS_general.md)
- **مقاله‌ی فارسیِ صادقانه با شکل‌ها:** [`Ala_3Cordial_FA.tex`](Ala_3Cordial_FA.tex) (XeLaTeX + `XB Yas.ttf`).
- **جست‌وجوی مستقلِ نمونه‌ی نقض:** [`stress_fast.cpp`](stress_fast.cpp) — تبریدِ شبیه‌سازی‌شده‌ی *افزایشی* (هر حرکت $O(t)$) روی خودِ گراف، هسته‌های تصادفیِ غیرِدوری، $9\le n\le28$، همه‌ی $t$، $m,v$ سخت. **۴۷۵۲۰ نمونه، صفر نمونه‌ی نقض** (خروجی‌ها در `stress_labelings_seed{1,777}.txt`). مستقلاً با پایتون بازبینی شد. (`stress.cpp` نسخه‌ی ساده‌ترِ اولیه است.)
**گواهِ محاسباتی:** همه‌ی هسته‌های $t$-منتظم تا $n=8$ (۳۸۴ کلاس، همه‌ی $t$) و همه‌ی $1\le m,v\le8$ ⇒ **۲۴۵۷۶/۲۴۵۷۶** نمونه سه‌کوردیالِ بررسی‌شده؛ لمِ هسته صفر شکست. (جست‌وجوی جامعِ مستقل در `../3-cordial` هم ۱۳۸۲۴/۱۳۸۲۴ می‌دهد.)
## فایل‌ها
| فایل | نقش |
|---|---|
| `ala_cordial.hpp` | ساختِ گراف + راستی‌آزمای مستقلِ ۳-کوردیال (یال‌به‌یال) |
| `core.hpp` | شمارشِ هسته‌های $t$-منتظم + جست‌وجوی لمِ هسته (DP) |
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial-additive\legacy\stress.cpp

Lines: 209; SHA256: d625ed31dea7097dab44e9c59c8b37dc4d841f368727caec69c8afbfe7d83a67

Automatic rule markers: contains addition-mod-3 expression

```text
// stress.cpp
// ---------------------------------------------------------------------------
// INDEPENDENT counterexample hunt for 3-cordiality of Ala(m, G, v) with a
// t-regular core G, at LARGE n and t (beyond the exhaustive n<=8 range).
//
// This program does NOT use the two-stage construction. It searches directly
// on the concrete graph with simulated annealing over f:V->{0,1,2}, and every
// success is re-verified edge-by-edge by ala::verify. A run that fails after
// many restarts is escalated (more restarts) and, if still failing, printed as
// a CANDIDATE COUNTEREXAMPLE with the full core adjacency for offline study.
//
// Random cores are produced by a Markov chain of edge 2-swaps starting from a
// union of t round-robin matchings, so they are generic (non-circulant)
// t-regular simple bipartite graphs.
//
//   build:  g++ -O2 -std=c++17 -o stress stress.cpp
//   run:    ./stress [nmax=20] [coresPer=6] [seed=1]
// ---------------------------------------------------------------------------
```

## C:\0Me\IUST\Graceful\Cordial\3-cordial-additive\legacy\stress_fast.cpp

Lines: 189; SHA256: 8efc2b901e9274b1de831677377c0ba59671e71908b45c87df605a37f7448b9b

Automatic rule markers: contains addition-mod-3 expression

```text
// stress_fast.cpp
// ---------------------------------------------------------------------------
// FAST independent counterexample hunt for 3-cordiality of Ala(m, G, v).
//
// Same idea as stress.cpp (simulated annealing directly on the concrete graph,
// every success re-verified edge-by-edge) but with INCREMENTAL cost updates:
// recolouring one vertex changes only its incident edges, and the two complete
// bipartite layers update in O(1) via the color-count vectors (conv = a cyclic
// shift), the core in O(t). So a move costs O(t) instead of O(mn+nt+nv).
// This makes it ~1-2 orders of magnitude faster and lets us push n much higher.
//
//   build:  g++ -O3 -march=native -std=c++17 -o stress_fast stress_fast.cpp
//   run:    ./stress_fast [nmax=30] [coresPer=6] [seed=1]
// ---------------------------------------------------------------------------
#include "ala_cordial.hpp"
#include <algorithm>
#include <array>
#include <cmath>
```

## C:\Me\Graceful\Cordial\README.md

Lines: 1; SHA256: 306b584d22ab5b12fcd26983b796090e0c7bd0b6dbbe5e764e6e39272d13879e

Automatic rule markers: 

```text
این فولدر برای چک کردن حالت های مختلف کوردیال  و 3-کوردیال بودنه تعریف کوردیال بودن رو توی قسمت facts قرار میدم که کلا 2 تا مقاله است
```
