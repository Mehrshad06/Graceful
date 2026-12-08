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
int main(int argc,char**argv){
 int MV=argc>=2?atoi(argv[1]):30;
 for(int n:{5,9,12,15}){auto T=triples(n);
   printf("n=%d failures up to m,v=%d (even-even & m+v shown):\n",n,MV);
   int cnt=0;
   for(int m=1;m<=MV;++m){auto CM=comps(m);for(int v=1;v<=MV;++v){auto CV=comps(v);
     if(!feas(m,n,v,T,CM,CV)){++cnt; if(cnt<=40)printf("  (m=%d,v=%d) m+v=%d (m+v)%%6=%d par=%d%d\n",m,v,m+v,(m+v)%6,m%2,v%2);}}}
   printf("  n=%d total failures (m,v<=%d): %d\n\n",n,MV,cnt);}
 return 0;}
