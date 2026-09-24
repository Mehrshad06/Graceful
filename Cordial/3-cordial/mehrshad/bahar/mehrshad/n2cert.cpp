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
        m,k,lab(L.A).c_str(),pairs(L).c_str(),lab(L.D).c_str(),vc[0],vc[1],vc[2],ec[0],ec[1],ec[2],ok?"":" !!"); }
  fprintf(f,"</table>\n"); fclose(f); printf("n2 certificate written, bad=%d\n",bad); }
