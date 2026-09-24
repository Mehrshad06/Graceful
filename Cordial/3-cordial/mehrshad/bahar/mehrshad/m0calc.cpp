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
