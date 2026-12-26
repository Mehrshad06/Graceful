#include<bits/stdc++.h>
using namespace std;
using V=vector<int>;
using U=uint64_t;
thread_local int A[6][6];
thread_local unordered_map<U,bool> order_cache[7];
bool maximal(int n){
 U key=0;
 for(int j=1;j<n;j++)for(int i=0;i<j;i++)key=8*key+A[i][j];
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
bool filter(const V&r,int left,int k){
 int l[6]={},s=0;
 for(int i=0;i<=k;i++)for(int j=i+1;j<=k;j++)l[i]+=A[i][j],l[j]+=A[i][j],s+=A[i][j];
 int n=max(27,int(r.size())+left);
 int i=max_element(l,l+k+1)-l,p=l[i];
 int need=(n-7)*p+2*s-210;
 if(p<=7)return need<=0;
 if(need>(n-6)*(p-7))return false;
 if(need<=0)return true;
 int d[6]={6,6,6,6,6,6};
 for(int x:r)for(int y=x;y;y&=y-1){int j=__builtin_ctz(y);d[j]=min(d[j],7-__builtin_popcount(x));}
 for(int j=0;j<6;j++)if(i!=j)need-=d[j]*max(0,p-7-l[j]+(j>k?0:A[i][j]));
 return need<=0;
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
 if(!filter(r,0,k))return; if(filter(r,left,k)&&maximal(k+1)){
 V s=r;s.insert(s.end(),left,1<<k);if(k==5){if(!filter(s,0,k))abort(); leaf(s);}else gen(s,k+1);}
 if(!left)return;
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
  out.open("patterns27/"+to_string(t)+".bin",ios::binary);if(!out)abort();kept=0;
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
