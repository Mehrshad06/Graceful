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
            if(s.find("UNRESOLVED")!=string::npos){ unres=true; fprintf(f,"<li dir=ltr>%s</li>\n",mathify(s).c_str()); }
            else if(s.find("whole class")!=string::npos){ whole++;
                int a,b; sscanf(s.c_str()," whole class m≡%d, k≡%d",&a,&b);
                fprintf(f,"<li>کل کلاس <span class=m dir=ltr>m ≡ %d, k ≡ %d (mod 6)</span>: ۳-کوردیال <b>نیست</b> (قضیه‌ی زوجیت).</li>\n",a,b); }
            else if(s.find("ZONE")!=string::npos){ zone++;
                int a,b; long long c; sscanf(s.c_str()," ZONE class m≡%d, k≡%d (mod 6): YES for k<=2m%lld",&a,&b,&c);
                fprintf(f,"<li>کلاس <span class=m dir=ltr>m ≡ %d, k ≡ %d (mod 6)</span>: برای <span class=m dir=ltr>k ≤ 2m %c %lld</span> (و m بیرون از سطرهای استثنایی) ۳-کوردیال <b>هست</b>؛ برای <span class=m dir=ltr>k ≥ 6mn+2m+6n²+10n+6</span> <b>نیست</b> (زوجیتِ دوردست)؛ بین این دو: «ناحیه‌ی میانی»، که با قضیه‌ی ۲۰ کاملاً حل شده است (فایل‌های <code>results/zone_tuples_n%d.txt</code> و <code>zone_rows_n%d.txt</code>). + حالت متقارن.</li>\n",
                    a,b,c<0?'-':'+',llabs(c),n,n); }
            else if(s.find("(strip;")!=string::npos && s.find("sporadic")==string::npos){ strip++;
                int a,b,ml; long long c; sscanf(s.c_str()," m≡%d, k≡%d (mod 6), m>=%d, k>=2m%lld",&a,&b,&ml,&c);
                bool irr=s.find("irregular")!=string::npos;
                fprintf(f,"<li>نوار دوردست: <span class=m dir=ltr>m ≡ %d, k ≡ %d (mod 6), m ≥ %d, k ≥ 2m %c %lld</span>: ۳-کوردیال <b>نیست</b> (+ حالت متقارن)%s.</li>\n",
                    a,b,ml,c<0?'-':'+',llabs(c),irr?" — زیرِ آن خطِ نامنظم وجود دارد":""); }
            else if(s.find("  row m=")==0){ rows++; int m; sscanf(s.c_str(),"  row m=%d",&m); maxrow=max(maxrow,m);
                string t=s.substr(s.find(':')+1); size_t kp=t.find("[K*"); string kst; if(kp!=string::npos){ kst=t.substr(kp); t=t.substr(0,kp); }
                t=rep(t,"NO for k in ","k ∈ "); t=mathify(t); t=rep(t,"{ }","∅");
                fprintf(f,"<li>سطر <span class=m dir=ltr>m = %d</span>: ۳-کوردیال نیست دقیقاً برای <span class=\"m w\" dir=ltr>%s</span> <small dir=ltr>%s</small></li>\n",m,t.c_str(),esc(kst).c_str()); }
            else if(s.find("sporadic NO")==0){ size_t p=s.find(':'); string t=s.substr(p+1); if(t.find("none")!=string::npos) spor="ندارد"; else spor=t;
                fprintf(f,"<li>نقاط پراکنده (خارج از سطرها/کلاس‌ها/نوارها): <span dir=ltr>%s</span></li>\n",mathify(spor).c_str()); }
            else if(s.find("irregular line")==0){ fprintf(f,"<li dir=ltr class=small>%s</li>\n",mathify(s).c_str()); }
            else if(s.find("rows/columns computed")==0){ int M; sscanf(s.c_str(),"rows/columns computed exactly: m < %d",&M);
                fprintf(f,"<li>سطرهای <span class=m dir=ltr>m &lt; %d</span> به‌طور دقیق محاسبه شدند (دُمِ تناوبی طبق قضیه‌ی تناوب). سطرهایی که ذکر نشده‌اند هیچ استثنایی ندارند.</li>\n",M); }
        }
        fprintf(f,"<li>همه‌ی حالت‌های دیگر%s ۳-کوردیال <b>هستند</b>. (وضعیت در <span dir=ltr>m ↔ k</span> متقارن است.)</li></ul></div>\n",
            zone?" (بیرون از ناحیه‌ی میانی)":"");
        fclose(f);
        fprintf(fs,"<tr><td>%d</td><td>%d</td><td>%d</td><td>%d</td><td>%d</td><td>%d</td><td dir=ltr>%s</td><td>%s</td></tr>\n",n,whole,strip,zone,rows,maxrow,mathify(spor).c_str(),
            unres?"حل‌نشده":(zone?"<b>دسته‌بندی کامل</b> (ناحیه‌ی میانی: قضیه‌ی ۲۰)":"<b>دسته‌بندی کامل</b>"));
    }
    fprintf(fs,"</table>\n"); fclose(fs); printf("ok\n");
}
