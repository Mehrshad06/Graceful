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
    // (directory report/frag is created by the caller)
    // ---------- grids
    const int S=60;
    FILE* fc=fopen("report/frag/counts.html","w");
    fprintf(fc,"<table class=\"t\"><tr><th>n</th><th>تعداد NO در 1≤m≤k≤60</th><th>از کل</th></tr>\n");
    for(int n=1;n<=16;n++){
        auto core=buildCore(n); vector<char> no((S+1)*(S+1),0);
        parfor(1,S,[&](int m){ for(int k=1;k<=S;k++) no[m*(S+1)+k]=!solveAla(m,n,k,core,nullptr); });
        int c=0,tot=0; for(int m=1;m<=S;m++)for(int k=m;k<=S;k++){tot++; if(no[m*(S+1)+k])c++;}
        fprintf(fc,"<tr><td>%d</td><td>%d</td><td>%d</td></tr>\n",n,c,tot);
        char fn[64]; snprintf(fn,64,"report/frag/grid_n%d.svg",n); FILE* f=fopen(fn,"w");
        int cs=5, off=26, W=off+S*cs+6;
        fprintf(f,"<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"%d\" height=\"%d\" viewBox=\"0 0 %d %d\" font-family=\"Tahoma\" font-size=\"9\">\n",W,W+14,W,W+14);
        fprintf(f,"<rect x=\"%d\" y=\"%d\" width=\"%d\" height=\"%d\" fill=\"#eef4fb\"/>\n",off,off,S*cs,S*cs);
        for(int m=1;m<=S;m++)for(int k=1;k<=S;k++) if(no[m*(S+1)+k])
            fprintf(f,"<rect x=\"%d\" y=\"%d\" width=\"%d\" height=\"%d\" fill=\"#b0302a\"/>\n",off+(k-1)*cs,off+(m-1)*cs,cs,cs);
        for(int t=10;t<=S;t+=10){ fprintf(f,"<text x=\"%d\" y=\"%d\" text-anchor=\"middle\">%d</text>\n",off+(t-1)*cs+cs/2,off-4,t);
            fprintf(f,"<text x=\"%d\" y=\"%d\" text-anchor=\"end\">%d</text>\n",off-3,off+(t-1)*cs+cs,t);
            fprintf(f,"<line x1=\"%d\" y1=\"%d\" x2=\"%d\" y2=\"%d\" stroke=\"#9ab\" stroke-width=\"0.4\"/>\n",off+t*cs,off,off+t*cs,off+S*cs);
            fprintf(f,"<line x1=\"%d\" y1=\"%d\" x2=\"%d\" y2=\"%d\" stroke=\"#9ab\" stroke-width=\"0.4\"/>\n",off,off+t*cs,off+S*cs,off+t*cs); }
        fprintf(f,"<text x=\"%d\" y=\"10\" text-anchor=\"middle\" font-weight=\"bold\">k →</text>\n",off+S*cs/2);
        fprintf(f,"<text x=\"8\" y=\"%d\" text-anchor=\"middle\" font-weight=\"bold\" transform=\"rotate(-90 8 %d)\">m →</text>\n",off+S*cs/2,off+S*cs/2);
        fprintf(f,"<text x=\"%d\" y=\"%d\" text-anchor=\"middle\" font-weight=\"bold\" font-size=\"11\">n = %d</text>\n",off+S*cs/2,W+10,n);
        fprintf(f,"</svg>\n"); fclose(f);
    }
    fprintf(fc,"</table>\n"); fclose(fc);

    // ---------- explicit examples
    FILE* fe=fopen("report/frag/examples.html","w");
    fprintf(fe,"<table class=\"t lab\"><tr><th>(m,n,k)</th><th>برچسب‌های A</th><th>زوج‌های تطابق (b<sub>i</sub>,c<sub>i</sub>)</th><th>برچسب‌های D</th><th>رأس‌ها (0,1,2)</th><th>یال‌ها (0,1,2)</th></tr>\n");
    int ex[][3]={{1,1,1},{2,2,3},{3,3,3},{2,3,7},{4,4,4},{5,4,6},{3,5,8},{6,6,6},{4,7,9},{7,8,10},{5,9,12},{8,10,11}};
    for(auto& e:ex){ int m=e[0],n=e[1],k=e[2]; auto core=buildCore(n); Witness w;
        if(!solveAla(m,n,k,core,&w)){ fprintf(fe,"<tr><td dir=ltr>(%d,%d,%d)</td><td colspan=5>ندارد (NO)</td></tr>\n",m,n,k); continue; }
        auto L=buildLabeling(w); array<int,3> vc,ec; bool ok=verifyLabeling(m,n,k,L,&vc,&ec);
        fprintf(fe,"<tr><td dir=ltr>(%d,%d,%d)</td><td dir=ltr class=mono>%s</td><td dir=ltr class=mono>%s</td><td dir=ltr class=mono>%s</td><td dir=ltr>(%d,%d,%d)</td><td dir=ltr>(%d,%d,%d)%s</td></tr>\n",
            m,n,k,labStr(L.A).c_str(),pairsStr(L).c_str(),labStr(L.D).c_str(),vc[0],vc[1],vc[2],ec[0],ec[1],ec[2],ok?"":" !!"); }
    fprintf(fe,"</table>\n"); fclose(fe);

    // ---------- n=1 bases (q=r=0)
    { int n=1; auto core=buildCore(n); vector<CoreEntry> c0; for(auto&e:core) if(e.q==0&&e.r==0) c0.push_back(e);
      FILE* f=fopen("report/frag/bases_n1.html","w");
      fprintf(f,"<table class=\"t lab\"><tr><th>(m,k)</th><th>A</th><th>(b<sub>1</sub>,c<sub>1</sub>)</th><th>D</th><th>رأس‌ها</th><th>یال‌ها</th></tr>\n");
      for(int m=1;m<=3;m++)for(int k=1;k<=3;k++){ Witness w; bool y=solveAla(m,n,k,c0,&w); if(!y){fprintf(f,"<tr><td>!!</td></tr>");continue;}
        auto L=buildLabeling(w); array<int,3> vc,ec; bool ok=verifyLabeling(m,n,k,L,&vc,&ec);
        fprintf(f,"<tr><td dir=ltr>(%d,%d)</td><td dir=ltr class=mono>%s</td><td dir=ltr class=mono>%s</td><td dir=ltr class=mono>%s</td><td dir=ltr>(%d,%d,%d)</td><td dir=ltr>(%d,%d,%d)%s</td></tr>\n",
          m,k,labStr(L.A).c_str(),pairsStr(L).c_str(),labStr(L.D).c_str(),vc[0],vc[1],vc[2],ec[0],ec[1],ec[2],ok?"":" !!"); }
      fprintf(f,"</table>\n"); fclose(f); }

    // ---------- n=2 bases (cone bases + row bases), as found by coverprove
    { int n=2; auto core=buildCore(n); vector<CoreEntry> cQ3,cR0;
      for(auto&e:core){ int t=e.b-e.c; if(e.q==0&&e.r>=1&&(abs(t)==e.r||abs(t)==3*e.r)) cQ3.push_back(e); if(e.r==0) cR0.push_back(e); }
      FILE* f=fopen("report/frag/bases_n2.html","w");
      fprintf(f,"<table class=\"t lab\"><tr><th>کلاس (m mod 3, k mod 6)</th><th>پایه (m,k)</th><th>A</th><th>زوج‌ها</th><th>D</th><th dir=ltr>q, r, b−c</th></tr>\n");
      map<pair<int,int>,pair<int,int>> qb;
      for(int s=2;s<=40&&qb.size()<18;s++)for(int m=1;m<s;m++){int k=s-m; auto key=make_pair(m%3,k%6); if(qb.count(key))continue; Witness w; if(solveAla(m,n,k,cQ3,&w)) qb[key]={m,k};}
      for(auto&[key,b]:qb){ Witness w; solveAla(b.first,n,b.second,cQ3,&w); auto L=buildLabeling(w); bool ok=verifyLabeling(b.first,n,b.second,L);
        fprintf(f,"<tr><td dir=ltr>(%d, %d)</td><td dir=ltr>(%d,%d)</td><td dir=ltr class=mono>%s</td><td dir=ltr class=mono>%s</td><td dir=ltr class=mono>%s</td><td dir=ltr>%d, %d, %d%s</td></tr>\n",
          key.first,key.second,b.first,b.second,labStr(L.A).c_str(),pairsStr(L).c_str(),labStr(L.D).c_str(),w.q,w.r,w.b-w.c,ok?"":" !!"); }
      fprintf(f,"</table>\n"); fclose(f); }

    // ---------- all labelings file
    { FILE* f=fopen("labelings_all.txt","w");
      fprintf(f,"Explicit 3-equitable ('3-cordial') labelings of Ala(m, M_n, k), t=1 (core = perfect matching b_i c_i).\n");
      fprintf(f,"Format: A: labels of a_1..a_m | pairs (label b_i, label c_i) | D: labels of d_1..d_k | vertex counts | edge counts\n");
      fprintf(f,"Every labeling below was verified directly on the graph (all m*n + n + n*k edges counted).\n\n");
      for(int n=1;n<=8;n++){ auto core=buildCore(n);
        for(int m=1;m<=15;m++)for(int k=m;k<=15;k++){ Witness w;
          if(!solveAla(m,n,k,core,&w)){ fprintf(f,"(m,n,k)=(%d,%d,%d): NOT 3-equitable\n",m,n,k); continue; }
          auto L=buildLabeling(w); array<int,3> vc,ec; bool ok=verifyLabeling(m,n,k,L,&vc,&ec);
          fprintf(f,"(m,n,k)=(%d,%d,%d): A: %s | %s | D: %s | V=(%d,%d,%d) E=(%d,%d,%d)%s\n",m,n,k,labStr(L.A).c_str(),pairsStr(L).c_str(),labStr(L.D).c_str(),
            vc[0],vc[1],vc[2],ec[0],ec[1],ec[2],ok?"":"  !!FAILED"); } fprintf(f,"\n"); }
      fclose(f); }
    printf("fragments written\n");
}
