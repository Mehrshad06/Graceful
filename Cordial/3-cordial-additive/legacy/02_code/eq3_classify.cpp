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

struct Tri{ V3 beta,gamma,core; array<int,9> P; };
vector<Tri> triples(int n){
  unordered_map<long long,int> seen; vector<Tri> out;
  auto key=[&](const V3&b,const V3&g,const V3&c)->long long{
    long long h=0; for(int x:{b[0],b[1],b[2],g[0],g[1],g[2],c[0],c[1],c[2]}) h=h*61+x; return h; };
  for(int p00=0;p00<=n;++p00)for(int p01=0;p01<=n-p00;++p01)for(int p02=0;p02<=n-p00-p01;++p02)
  for(int p10=0;p10<=n-p00-p01-p02;++p10)for(int p11=0;p11<=n-p00-p01-p02-p10;++p11)
  for(int p12=0;p12<=n-p00-p01-p02-p10-p11;++p12)
  for(int p20=0;p20<=n-p00-p01-p02-p10-p11-p12;++p20)
  for(int p21=0;p21<=n-p00-p01-p02-p10-p11-p12-p20;++p21){
    int p22=n-p00-p01-p02-p10-p11-p12-p20-p21;
    V3 beta={p00+p01+p02,p10+p11+p12,p20+p21+p22};
    V3 gamma={p00+p10+p20,p01+p11+p21,p02+p12+p22};
    V3 core={p00+p11+p22,p01+p10+p12+p21,p02+p20};
    long long k=key(beta,gamma,core);
    if(seen.insert({k,1}).second) out.push_back({beta,gamma,core,{p00,p01,p02,p10,p11,p12,p20,p21,p22}});
  }
  return out;
}
// independent verifier: rebuild actual matching-core Ala and count |diff| edge labels
struct Res{ bool eq; V3 V,E; };
Res verify(int m,int n,int v,const vector<int>&A,const vector<int>&B,const vector<int>&C,const vector<int>&D){
  V3 V={0,0,0},E={0,0,0};
  for(int x:A)V[x]++; for(int x:B)V[x]++; for(int x:C)V[x]++; for(int x:D)V[x]++;
  for(int a=0;a<m;++a)for(int b=0;b<n;++b)E[abs(A[a]-B[b])]++;
  for(int i=0;i<n;++i)E[abs(B[i]-C[i])]++;                 // matching b_i~c_i
  for(int c=0;c<n;++c)for(int d=0;d<v;++d)E[abs(C[c]-D[d])]++;
  return {w1(V[0],V[1],V[2])&&w1(E[0],E[1],E[2]),V,E};
}
void buildBC(const array<int,9>&P,vector<int>&B,vector<int>&C){
  B.clear();C.clear(); int idx=0;
  for(int x=0;x<3;++x)for(int y=0;y<3;++y){int cnt=P[x*3+y]; for(int k=0;k<cnt;++k){B.push_back(x);C.push_back(y);}}
}
void fromCounts(const V3&a,vector<int>&A){A.clear();for(int c=0;c<3;++c)for(int i=0;i<a[c];++i)A.push_back(c);}

int main(int argc,char**argv){
  int R=argc>=2?atoi(argv[1]):16;
  FILE*S=fopen("eq3_matching_results.txt","w");
  FILE*L=fopen("eq3_matching_labelings.txt","w");
  fprintf(L,"3-EQUITABLE labelings of matching-core Ala(m,G_match,v)   edge label=|f(u)-f(v)|\n");
  fprintf(L,"vertex counts balanced within 1 AND edge-label counts balanced within 1.\n");
  fprintf(L,"For NOT-3-equitable cases the CLOSEST labeling (min edge imbalance) is shown.\n");
  fprintf(L,"Matching core is b_i ~ c_i.  Range 1<=m,n,v<=%d.\n\n",R);
  long long tot=0,eq=0,neq=0;
  for(int n=1;n<=R;++n){
    auto T=triples(n);
    for(int m=1;m<=R;++m){ auto CM=comps(m);
      for(int v=1;v<=R;++v){ auto CV=comps(v); ++tot;
        int bestImb=99; V3 bE,bV; vector<int> bA,bB,bC,bD; bool found=false;
        for(const auto&t:T){
          vector<int> B,C; buildBC(t.P,B,C);
          for(const auto&a:CM){
            V3 eab=absform(a,t.beta);
            int u0=a[0]+t.beta[0]+t.gamma[0],u1=a[1]+t.beta[1]+t.gamma[1],u2=a[2]+t.beta[2]+t.gamma[2];
            for(const auto&d:CV){
              V3 V={u0+d[0],u1+d[1],u2+d[2]};
              if(imbal(V[0],V[1],V[2])>1) continue;
              V3 ecd=absform(t.gamma,d);
              V3 E={eab[0]+t.core[0]+ecd[0],eab[1]+t.core[1]+ecd[1],eab[2]+t.core[2]+ecd[2]};
              int ib=imbal(E[0],E[1],E[2]);
              if(ib<bestImb){ bestImb=ib; bE=E;bV=V;
                fromCounts(a,bA); fromCounts(d,bD); bB=B;bC=C; found=true;
                if(ib<=1) goto done;
              }
            }
          }
        }
        done:;
        // independent verification of the chosen labeling
        Res r=verify(m,n,v,bA,bB,bC,bD);
        bool is3eq=(bestImb<=1);
        if(is3eq)++eq; else ++neq;
        fprintf(S,"m=%d n=%d v=%d : %s  vert=[%d,%d,%d] edge=[%d,%d,%d] q=%d\n",
          m,n,v, is3eq?"3-EQUITABLE":"NOT-3-EQUITABLE",
          r.V[0],r.V[1],r.V[2], r.E[0],r.E[1],r.E[2], n*(m+1+v));
        fprintf(L,"m=%d n=%d v=%d : %s%s\n",m,n,v,is3eq?"3-EQUITABLE":"NOT-3-EQUITABLE(closest shown)",
          (is3eq!=r.eq)?"  [!!VERIFY-MISMATCH!!]":"");
        fprintf(L,"  A="); for(int x:bA)fprintf(L,"%d",x);
        fprintf(L," B="); for(int x:bB)fprintf(L,"%d",x);
        fprintf(L," C="); for(int x:bC)fprintf(L,"%d",x);
        fprintf(L," D="); for(int x:bD)fprintf(L,"%d",x);
        fprintf(L,"\n  vertex=[%d,%d,%d] edge=[%d,%d,%d]  edge-imbalance=%d\n\n",
          r.V[0],r.V[1],r.V[2], r.E[0],r.E[1],r.E[2], bestImb);
      }
    }
    fprintf(stderr,"n=%d done\n",n);
  }
  fprintf(S,"\nTOTAL=%lld  3-EQUITABLE=%lld  NOT=%lld\n",tot,eq,neq);
  fclose(S);fclose(L);
  printf("TOTAL=%lld  3-EQUITABLE=%lld  NOT-3-EQUITABLE=%lld\n",tot,eq,neq);
  return 0;
}
