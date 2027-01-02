// Fixed outer blocks lock one exact interval. The remaining labels are free.
#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <iostream>
#include <mutex>
#include <numeric>
#include <random>
#include <thread>
#include <vector>
using namespace std;
struct Edge{int x,y;};
int main(int argc,char**argv){
 if(argc!=7)return 2;
 int form=argv[1][0],r=stoi(argv[2]),s=stoi(argv[3]),threads=stoi(argv[5]);
 double seconds=stod(argv[4]);unsigned seed=stoul(argv[6]);
 if((form!='A'&&form!='B'&&form!='C')||r<0||s<0||threads<1||threads>16||seconds<=0)return 2;
 int n=2*r+3*s,m=2,k=3,N=2+2*n+3,q=7*n,Q=form=='C'?5*n:4*n;
 if(n<2||n>500)return 2;
 vector<Edge> core,edges;
 for(int i=0;i<2*r;i+=2)for(int a=0;a<2;a++)for(int b=0;b<2;b++)core.push_back({2+i+a,2+n+i+b});
 for(int i=2*r;i<n;i+=3)for(int a=0;a<3;a++)for(int b=0;b<3;b++)if(a!=b)core.push_back({2+i+a,2+n+i+b});
 edges=core;
 if(form=='C')for(int i=0;i<n;i++)for(int j=0;j<3;j++)edges.push_back({2+n+i,2+2*n+j});
 else for(int i=0;i<2;i++)for(int j=0;j<n;j++)edges.push_back({i,2+j});
 vector<vector<int>>adj(N);for(int e=0;e<int(edges.size());e++){adj[edges[e].x].push_back(e);adj[edges[e].y].push_back(e);}
 vector<int> fixed(N,-1),kind(N,0),freeV,permV;
 if(form=='C'){
  fixed[0]=q;fixed[1]=q-1;
  for(int i=0;i<n;i++){fixed[2+i]=2*i;kind[2+i]=2;permV.push_back(2+i);}
  for(int i=2+n;i<N;i++){kind[i]=1;freeV.push_back(i);}
 }else{
  for(int i=0;i<n;i++){fixed[2+n+i]=(form=='A'?3:1)*i;kind[2+n+i]=2;permV.push_back(2+n+i);}
  for(int j=0;j<3;j++)fixed[2+2*n+j]=form=='A'?q-j:q-j*n;
  for(int i=0;i<2+n;i++){kind[i]=1;freeV.push_back(i);}
 }
 vector<int>pool;
 for(int x=0;x<=q;x++)if(find(fixed.begin(),fixed.end(),x)==fixed.end())pool.push_back(x);
 atomic<bool>found=false;mutex guard;int global=Q;vector<int>answer;unsigned winner=0;
 struct Stats{long long moves=0,restarts=0;int best;};vector<Stats>stats(threads);
 auto begin=chrono::steady_clock::now();
 auto elapsed=[&](){return chrono::duration<double>(chrono::steady_clock::now()-begin).count();};
 auto worker=[&](int tid){
  mt19937 rng(seed+104729*tid);auto &st=stats[tid];st.best=Q;
  vector<int>L=fixed,owner(q+1),freq(q+1),p=pool,bestL;
  while(!found&&elapsed()<seconds){
   st.restarts++;shuffle(p.begin(),p.end(),rng);L=fixed;
   for(int i=0;i<int(freeV.size());i++)L[freeV[i]]=p[i];
   vector<int>v;for(int x:permV)v.push_back(L[x]);shuffle(v.begin(),v.end(),rng);for(int i=0;i<int(v.size());i++)L[permV[i]]=v[i];
   // Occasionally restart from the best state, then perturb it below.
   if(!bestL.empty()&&st.restarts%3)L=bestL;
   if(form!='C'&&L[0]%2!=L[1]%2){
    int i=2;while(i<int(freeV.size())&&L[freeV[i]]%2!=L[0]%2)i++;
    if(i<int(freeV.size()))swap(L[1],L[freeV[i]]);
    else continue;
   }
   fill(owner.begin(),owner.end(),-1);for(int i=0;i<N;i++)owner[L[i]]=i;
   fill(freq.begin(),freq.end(),0);int score=0;
   for(auto [a,b]:edges){int d=abs(L[a]-L[b]);score+=d>Q?1:freq[d];freq[d]++;}
   int sinceBest=0;
   for(int it=0;it<1000000&&!found;it++){
    if((it&4095)==0&&elapsed()>=seconds)break;
    if(score<st.best){st.best=score;bestL=L;sinceBest=0;
     lock_guard<mutex>lock(guard);if(score<global){global=score;answer=L;winner=seed+104729*tid;}
     if(!score){found=true;break;}
    }
    if(++sinceBest>260000)break;
    st.moves++;
    int a,b,z;
    if(rng()%5==0){a=permV[rng()%permV.size()];b=permV[rng()%permV.size()];z=L[b];}
    else{
     a=freeV[rng()%freeV.size()];z=p[rng()%p.size()];
     if(rng()%3){
      int e=rng()%edges.size();
      for(int tr=0;tr<15;tr++){
       auto[u,v]=edges[e];int d=abs(L[u]-L[v]);if(d>Q||freq[d]>1)break;e=rng()%edges.size();
      }
      auto[u,v]=edges[e];a=(rng()%2?u:v);
      if(kind[a]!=1)a=(a==u?v:u);
      if(kind[a]==1){int nei=(a==u?v:u),miss=1+rng()%Q;
       for(int tr=0;tr<Q&&freq[miss];tr++)miss=1+miss%Q;
       int proposed=L[nei]+(rng()%2?miss:-miss);
       if(proposed>=0&&proposed<=q&&(owner[proposed]<0||kind[owner[proposed]]==1))z=proposed;
      }else a=freeV[rng()%freeV.size()];
     }
     b=owner[z];if(b>=0&&kind[b]!=1)continue;
    }
    if(a==b)continue;
    int old=L[a],oldb=b<0?-1:L[b];vector<int> affected=adj[a];
    if(b>=0)for(int e:adj[b])if(find(affected.begin(),affected.end(),e)==affected.end())affected.push_back(e);
    int delta=0;
    for(int e:affected){auto[u,v]=edges[e];int d=abs(L[u]-L[v]);freq[d]--;delta-=d>Q?1:freq[d];}
    L[a]=z;if(b>=0)L[b]=old;
    if(form!='C'&&L[0]%2!=L[1]%2){
     L[a]=old;if(b>=0)L[b]=oldb;
     for(int e:affected){auto[u,v]=edges[e];freq[abs(L[u]-L[v])]++;}
     continue;
    }
    for(int e:affected){auto[u,v]=edges[e];int d=abs(L[u]-L[v]);delta+=d>Q?1:freq[d];freq[d]++;}
    double phase=double(it%100000)/100000;
    double T=0.025+1.4*pow(1-phase,3);
    if(st.restarts%3)T=0.02+0.9*pow(1-phase,3);
    if(delta<=0||generate_canonical<double,53>(rng)<exp(-delta/T)){score+=delta;owner[old]=b;owner[z]=a;}
    else{
     for(int e:affected){auto[u,v]=edges[e];freq[abs(L[u]-L[v])]--;}
     L[a]=old;if(b>=0)L[b]=oldb;
     for(int e:affected){auto[u,v]=edges[e];freq[abs(L[u]-L[v])]++;}
    }
   }
  }
 };
 vector<thread>workers;for(int i=0;i<threads;i++)workers.emplace_back(worker,i);for(auto&t:workers)t.join();
 long long moves=0,restarts=0;for(auto st:stats){moves+=st.moves;restarts+=st.restarts;}
 cout<<"{\"template\":\""<<char(form)<<"\",\"status\":\""<<(found?"SAT":"TIMEOUT")<<"\",\"r\":"<<r<<",\"s\":"<<s<<",\"m\":"<<m<<",\"k\":"<<k<<",\"seconds\":"<<elapsed()<<",\"threads\":"<<threads<<",\"seed\":"<<seed<<",\"winner_seed\":"<<winner<<",\"best_penalty\":"<<global<<",\"moves\":"<<moves<<",\"restarts\":"<<restarts;
 int off=0;for(auto[name,size]:vector<pair<char,int>>{{'A',m},{'B',n},{'C',n},{'D',k}}){cout<<",\""<<name<<"\":[";for(int i=0;i<size&&!answer.empty();i++)cout<<(i?",":"")<<answer[off+i];cout<<']';off+=size;}
 cout<<",\"core_edges\":[";for(int i=0;i<int(core.size());i++)cout<<(i?",":"")<<'['<<core[i].x-2<<','<<core[i].y-2-n<<']';cout<<"],\"thread_best\":[";for(int i=0;i<threads;i++)cout<<(i?",":"")<<stats[i].best;cout<<"]}\n";
}
