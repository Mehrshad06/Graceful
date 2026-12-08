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
  for(int p10=0;p10<=n-p00-p01-p02;++p10)for(int p11=0;p11<=n-p00-p01-p02-p10;++p11)
  for(int p12=0;p12<=n-p00-p01-p02-p10-p11;++p12)
  for(int p20=0;p20<=n-p00-p01-p02-p10-p11-p12;++p20)
  for(int p21=0;p21<=n-p00-p01-p02-p10-p11-p12-p20;++p21){
    int p22=n-p00-p01-p02-p10-p11-p12-p20-p21;
    V3 beta={p00+p01+p02,p10+p11+p12,p20+p21+p22};
    V3 gamma={p00+p10+p20,p01+p11+p21,p02+p12+p22};
    V3 core={p00+p11+p22, p01+p10+p12+p21, p02+p20};
    array<int,9> key={beta[0],beta[1],beta[2],gamma[0],gamma[1],gamma[2],core[0],core[1],core[2]};
    if(seen.insert(key).second) out.push_back({beta,gamma,core});
  }
  return out;
}
bool feasible(int m,int n,int v,const vector<Tri>&T,const vector<V3>&CM,const vector<V3>&CV){
  for(const auto&t:T){
    for(const auto&a:CM){
      V3 eab=absform(a,t.beta);
      int b0=a[0]+t.beta[0]+t.gamma[0], b1=a[1]+t.beta[1]+t.gamma[1], b2=a[2]+t.beta[2]+t.gamma[2];
      for(const auto&d:CV){
        if(!w1(b0+d[0],b1+d[1],b2+d[2])) continue;
        V3 ecd=absform(t.gamma,d);
        if(w1(eab[0]+t.core[0]+ecd[0], eab[1]+t.core[1]+ecd[1], eab[2]+t.core[2]+ecd[2])) return true;
      }
    }
  }
  return false;
}
int main(int argc,char**argv){
  int R=argc>=2?atoi(argv[1]):12;
  for(int n=1;n<=R;++n){
    auto T=triples(n);
    for(int m=1;m<=R;++m){ auto CM=comps(m);
      for(int v=1;v<=R;++v){ auto CV=comps(v);
        if(!feasible(m,n,v,T,CM,CV)) printf("NOT3EQ m=%d n=%d v=%d\n",m,n,v);
      }
    }
    fprintf(stderr,"n=%d done\n",n);
  }
  return 0;
}
