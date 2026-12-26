#include<bits/stdc++.h>
using namespace std;
using V=vector<int>;
using U=uint64_t;
thread_local int A[6][6];
thread_local unordered_map<U,bool> order_cache[7];
bool maximal(int n){
 U key=0;
 for(int j=1;j<n;j++)for(int i=0;i<j;i++)key=7*key+A[i][j];
 auto &m=order_cache[n];if(n<6){auto it=m.find(key);if(it!=m.end())return it->second;}
 int p[]={0,1,2,3,4,5};
 do{
 int diff=0;
 for(int j=1;j<n&&!diff;j++)for(int i=0;i<j&&!diff;i++)diff=A[p[i]][p[j]]-A[i][j];
 if(diff>0)return n==6?false:(m[key]=false);
 }while(next_permutation(p,p+n));
 return n==6?true:(m[key]=true);
}

vector<V> jobs;
thread_local ofstream out;
thread_local long long kept;
bool filter(const V& r,int left){
 int n=max(14,int(r.size())+left),l[6]={},S=0;
 for(int i=0;i<6;i++)for(int j=i+1;j<6;j++)S+=A[i][j],l[i]+=A[i][j],l[j]+=A[i][j];
 for(int i=0;i<6;i++){
 int slack=210-2*S-(n-7)*l[i];
 if(slack>=0)continue;
 int D[6]={6,6,6,6,6,6};
 for(int x:r)for(int y=x;y;y&=y-1){int j=__builtin_ctz(y);D[j]=min(D[j],7-__builtin_popcount(x));}
 for(int j=0;j<6;j++)if(i!=j)slack+=D[j]*max(0,l[i]-7-l[j]+A[i][j]);
 if(slack<0)return false;}
 return true;
}
void leaf(V r){
 sort(r.begin(),r.end());kept++;
 char b[43];b[0]=r.size();copy(r.begin(),r.end(),b+1);
 out.write(b,r.size()+1);
}
void gen(V r,int k){
 if(k==4 && !out.is_open()){jobs.push_back(r);return;}
 sort(r.begin(),r.end());
 int n=r.size();
 function<void(int,int)> rec=[&](int start,int left){
 for(int i=0;i<k;i++)if(A[i][k]==7||(k>=2&&A[i][k]>A[0][1]))return;
 if(n+left<=15 && (k<5||filter(r,left))&&maximal(k+1)){
 V s=r;s.insert(s.end(),left,1<<k);if(k==5)leaf(s);else gen(s,k+1);}
 if(!left||n+left-(n-start)>15)return;
 for(int i=start;i<n;i++){
 if(i>start&&r[i]==r[i-1])continue;
 int x=r[i];if(__builtin_popcount(x)>=6)continue;
 r[i]+=1<<k;for(int j=0;j<k;j++)A[k][j]=A[j][k]+=x>>j&1;
 rec(i+1,left-1);
 r[i]=x;for(int j=0;j<k;j++)A[k][j]=A[j][k]-=x>>j&1;}
 };
 for(int i=0;i<k;i++)A[i][k]=A[k][i]=0;
 rec(0,7);
}

int main(){
 gen({},0);cerr<<jobs.size()<<" jobs"<<endl;
 const int chunks=96;
 #pragma omp parallel for num_threads(6) schedule(dynamic)
 for(int t=0;t<chunks;t++){
  out.open("first/"+to_string(t)+".bin",ios::binary);if(!out)abort();kept=0;
  for(int z=t;z<jobs.size();z+=chunks){
   V r=jobs[z];
   for(int i=0;i<4;i++)for(int j=0;j<i;j++){
    int v=0;for(int x:r)v+=(x>>i)&(x>>j)&1;A[i][j]=A[j][i]=v;
   }
   gen(r,4);
  }
  out.close();
  #pragma omp critical
  cout<<t<<" "<<kept<<endl;
 }
}
