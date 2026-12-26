// Heuristic discovery with exact witness verification outside this program.
// UNKNOWN is never a nongracefulness result. Template: B={0,...,n-1},
// A_j=n(k+3+j); other labels may be anywhere in [0,q] except used A,B labels.
#include <bits/stdc++.h>
using namespace std;
int main(int argc,char**argv){
 if(argc<5)return 2;int m=stoi(argv[1]),k=m+1;double limit=stod(argv[3]);uint64_t seed=stoull(argv[4]);vector<int>parts;string s;istringstream in(argv[2]);while(getline(in,s,','))parts.push_back(stoi(s));int n=accumulate(parts.begin(),parts.end(),0),Q=n*(k+2),V=2*n+k;
 vector<pair<int,int>>edges;int off=0;for(int r:parts){if(r<2)return 2;for(int i=0;i<r;++i){edges.emplace_back(off+i,n+off+i);edges.emplace_back(off+i,n+off+(i+1)%r);}off+=r;}for(int c=0;c<n;++c)for(int d=0;d<k;++d)edges.emplace_back(n+c,2*n+d);
 int q=n*(m+k+2);vector<vector<int>>adj(V);for(int i=0;i<(int)edges.size();++i){auto[a,b]=edges[i];adj[a].push_back(i);adj[b].push_back(i);}
 mt19937_64 rng(seed);auto start=chrono::steady_clock::now();auto elapsed=[&](){return chrono::duration<double>(chrono::steady_clock::now()-start).count();};vector<int>L(V),owner(q+1),freq(q+1),bestL;int best=INT_MAX;long long steps=0,restarts=0;bool found=false;
 while(elapsed()<limit&&!found){++restarts;fill(owner.begin(),owner.end(),-1);iota(L.begin(),L.begin()+n,0);shuffle(L.begin(),L.begin()+n,rng);vector<int>pool;for(int x=n;x<=q;++x)pool.push_back(x);for(int j=0;j<m;++j)owner[n*(k+3+j)]=-2;pool.erase(remove_if(pool.begin(),pool.end(),[&](int x){return owner[x]==-2;}),pool.end());shuffle(pool.begin(),pool.end(),rng);for(int i=n;i<V;++i)L[i]=pool[i-n];for(int i=0;i<V;++i)owner[L[i]]=i;fill(freq.begin(),freq.end(),0);int score=0;for(auto[a,b]:edges){int d=abs(L[a]-L[b]);score+=(d>Q?1:freq[d]);++freq[d];}
 for(int it=0;it<800000&&elapsed()<limit&&!found;++it){++steps;int a,b=-1,val;
 if(rng()%5==0){a=rng()%n;b=rng()%n;val=L[b];}else{a=n+rng()%(V-n);do{val=n+rng()%(q-n+1);}while(owner[val]==-2);
  if(rng()%3){for(int tr=0;tr<15;++tr){auto[u,v]=edges[rng()%edges.size()];int dif=abs(L[u]-L[v]);if(dif<=Q&&freq[dif]<2)continue;if(u<n){a=v;}else a=(rng()%2?u:v);int nei=(a==u?v:u);int miss=1+rng()%Q;for(int z=0;z<Q&&freq[miss];++z)miss=1+miss%Q;int proposed=L[nei]+(rng()%2?miss:-miss);if(proposed>=n&&proposed<=q&&owner[proposed]!=-2)val=proposed;break;}}
  b=owner[val];}
 if(a==b)continue;int oldA=L[a],oldB=b<0?-1:L[b];vector<int>affected=adj[a];if(b>=0){for(int e:adj[b])if(find(affected.begin(),affected.end(),e)==affected.end())affected.push_back(e);}
 int delta=0;for(int e:affected){auto[u,v]=edges[e];int d=abs(L[u]-L[v]);--freq[d];delta-=(d>Q?1:freq[d]);}
 L[a]=val;if(b>=0)L[b]=oldA;
 for(int e:affected){auto[u,v]=edges[e];int d=abs(L[u]-L[v]);delta+=(d>Q?1:freq[d]);++freq[d];}
 double T=0.12+2.8*pow(1.0-double(it)/800000.0,2);
 bool accept=delta<=0||generate_canonical<double,53>(rng)<exp(-delta/T);
 if(accept){score+=delta;owner[oldA]=b;owner[val]=a;if(score<best){best=score;bestL=L;}if(score==0)found=true;}
 else{for(int e:affected){auto[u,v]=edges[e];--freq[abs(L[u]-L[v])];}L[a]=oldA;if(b>=0)L[b]=oldB;for(int e:affected){auto[u,v]=edges[e];++freq[abs(L[u]-L[v])];}}
 }
 }
 cout<<"{\"status\":\""<<(found?"FOUND":"UNKNOWN")<<"\",\"m\":"<<m<<",\"k\":"<<k<<",\"parts\":[";for(size_t i=0;i<parts.size();++i)cout<<(i?",":"")<<parts[i];cout<<"],\"best_penalty\":"<<best<<",\"steps\":"<<steps<<",\"seed\":"<<seed<<",\"seconds\":"<<elapsed()<<",\"template\":\"B consecutive; A fixed high; full label range; no graph-negative conclusion\",\"labels\":[";
 if(found){bool comma=false;auto put=[&](int x){cout<<(comma?",":"")<<x;comma=true;};for(int j=0;j<m;++j)put(n*(k+3+j));for(int x:bestL)put(x);}cout<<"]}\n";
}
