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
        fprintf(f,"<tr><td>%d</td><td>%d</td><td>%lld</td><td>%lld%s</td><td>%.1f%%</td><td>%lld%s</td></tr>\n",n,T,(long long)yes,(long long)fam,bad?" !!":"",
            100.0*fam/max(1LL,(long long)yes),(long long)unc,(n%6==3||n%6==5)&&n>=9?" (فقط ناحیه‌ی میانی)":"");
        printf("n=%d done: yes=%lld fam=%lld bad=%lld | band uncovered=%lld\n",n,(long long)yes,(long long)fam,(long long)bad,(long long)unc); fflush(stdout);
    }
    fprintf(f,"</table>\n"); fclose(f);
    // worked example
    FILE* g=fopen("report/frag/famexample.html","w");
    int m=40,n=4,k=57; long long N=m+2*n+k, E=(long long)n*(m+k+1);
    fprintf(g,"<p>مثال: <span class=m>(m, n, k) = (%d, %d, %d)</span>. پس <span class=m>N = %lld</span> و <span class=m>E = %lld</span>.</p><table class=\"t\"><tr><th>q</th><th dir=ltr>(v0,v1,v2)</th><th dir=ltr>(e0,e1,e2)</th><th>K<sub>1</sub></th><th dir=ltr>x0, p, x2</th><th dir=ltr>w0, s, w2</th><th>نتیجه</th></tr>\n",m,n,k,N,E);
    bool done=false;
    for(int q=1;q<=n&&!done;q++) for(auto [v1,dl]:balancedTargets(N)) { if(done) break; for(auto [e1,De]:balancedTargets(E)){
        long long v0=(N-v1+dl)/2, v2=N-v1-v0, e0=(E-e1+De)/2, e2=E-e1-e0, K1=(long long)n*v1-e1;
        long long nx0=(long long)n*v0-e2, tp=K1+(long long)q*(m+1-n);
        string res; char buf[200];
        if(nx0%q||tp%(2*q)){ res="کسری (غیرصحیح)"; snprintf(buf,200,"—"); fprintf(g,"<tr><td>%d</td><td dir=ltr>(%lld,%d,%lld)</td><td dir=ltr>(%lld,%d,%lld)</td><td>%lld</td><td colspan=2>—</td><td>%s</td></tr>\n",q,v0,v1,v2,e0,e1,e2,K1,res.c_str()); continue; }
        long long x0=nx0/q,p=tp/(2*q),x2=m-p-x0,s=v1-q-p,w0=v0-x0,w2=k-s-w0;
        bool ok=x2>=0&&s>=0&&w0>=0&&w2>=0;
        fprintf(g,"<tr><td>%d</td><td dir=ltr>(%lld,%d,%lld)</td><td dir=ltr>(%lld,%d,%lld)</td><td>%lld</td><td dir=ltr>%lld, %lld, %lld</td><td dir=ltr>%lld, %lld, %lld</td><td>%s</td></tr>\n",
            q,v0,v1,v2,e0,e1,e2,K1,x0,p,x2,w0,s,w2,ok?"<b>معتبر ✓</b>":"منفی");
        if(ok){ Labeling L; famF(q,m,n,k,&L); array<int,3> vc,ec; bool vv=verifyLabeling(m,n,k,L,&vc,&ec);
            fprintf(g,"</table><p>برچسب‌گذاری حاصل: B = <span class=m>(%s)</span>، C = <span class=m>(2,2,2,2)</span>؛ در A: %lld صفر، %lld یک، %lld دو؛ در D: %lld صفر، %lld یک، %lld دو. "
                "شمارش مستقیم روی گراف: رأس‌ها <span class=m dir=ltr>(%d,%d,%d)</span>، یال‌ها <span class=m dir=ltr>(%d,%d,%d)</span> %s.</p>\n",
                q==1?"1,2,2,2":q==2?"1,1,2,2":q==3?"1,1,1,2":"1,1,1,1",x0,p,x2,w0,s,w2,vc[0],vc[1],vc[2],ec[0],ec[1],ec[2],vv?"— متعادل ✓":"!!");
            done=true; break; }
    } }
    if(!done) fprintf(g,"</table>\n");
    fclose(g); printf("ok\n");
}
