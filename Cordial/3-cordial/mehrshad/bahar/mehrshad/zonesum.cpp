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
