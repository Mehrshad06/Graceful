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
  for(int a=0;a<6;a++)for(int b=0;b<6;b++){ auto q=qb[{a%3,b}]; auto rt=qb[{b%3,a}]; int m0=q.first,k0=q.second,m1=rt.second,k1=rt.first;
      M1=max(M1,m1); K0=max(K0,k0); Mc=max(Mc,(4*m0-2*k0+2*k1-m1)/3+1); Kc=max(Kc,(4*k1-2*m1+2*m0-k0)/3+1); }
  int L=max(M1,K0);
  fprintf(f,"<h4>الف) ۱۸ پایه‌ی مخروطی (q = 0 و b−c ∈ {±r, ±3r}؛ کلاسِ (m mod 3, k mod 6))</h4><table class=\"t lab\">%s<th>کلاس</th></tr>\n",hdr);
  for(auto&[key,b]:qb){ Witness w; solveAla(b.first,n,b.second,cQ3,&w); char ex[64]; snprintf(ex,64,"<td dir=ltr>(%d,%d)</td>",key.first,key.second); row(f,b.first,n,b.second,w,bad,ex); }
  fprintf(f,"</table>\n");
  // (2) row bases
  int KR=0; fprintf(f,"<h4>ب) پایه‌های سطری (C بدون برچسب ۱)، برای m &lt; %d</h4><table class=\"t lab\">%s</tr>\n",L,hdr);
  for(int m=1;m<L;m++) for(int t=0;t<3;t++) for(int k=1;k<=60;k++){ if(k%3!=t) continue; Witness w; if(solveAla(m,n,k,cR0,&w)){ row(f,m,n,k,w,bad); KR=max(KR,k); break; } }
  fprintf(f,"</table>\n");
  int B=max({Mc,Kc,L,KR})+3;
  fprintf(f,"<h4>ج) همه‌ی گراف‌های مربعِ 1 ≤ m ≤ k ≤ %d</h4><table class=\"t lab\">%s</tr>\n",B,hdr);
  for(int m=1;m<=B;m++) for(int k=m;k<=B;k++){ Witness w; if(!solveAla(m,n,k,core,&w)){ fprintf(f,"<tr><td>(%d,%d)</td><td colspan=5>!! NO</td></tr>",m,k); bad++; continue; } row(f,m,n,k,w,bad); }
  fprintf(f,"</table>\n"); fclose(f);
  printf("n=%d certificate: L=%d box=[1,%d]^2 (Mc=%d Kc=%d KR=%d), bad=%d -> %s\n",n,L,B,Mc,Kc,KR,bad,fn); }
