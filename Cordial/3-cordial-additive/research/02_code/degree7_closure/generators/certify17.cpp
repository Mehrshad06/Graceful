#include<bits/stdc++.h>
using namespace std;
using V=vector<int>;
using U=uint64_t;
int C[42][7],idx[64],x[36],y[36];
unsigned char table[4500000];
int rank6(int *a){int c=0;for(int i=0;i<6;i++)c+=C[a[i]+i][i+1];return c;}
void build(int *a,int n){
 if(n<6){for(a[n]=n?a[n-1]:0;a[n]<36;a[n]++)build(a,n+1);return;}
 int w[]={0,0,1,1,2,2},h[6][3],m=0;
 for(int i=0;i<6;i++)h[i][0]=x[a[i]],h[i][1]=y[a[i]],h[i][2]=7-h[i][0]-h[i][1],m+=h[i][1]+2*h[i][2];
 bool seen[43][43]={};int s=0,t=0;
 do{
  int b=0,c=0;
  for(int i=0;i<6;i++)b+=h[i][w[i]],c+=h[i][(w[i]+1)%3];
  if(!seen[b][c]){
   seen[b][c]=true;int u=b-14,v=c-14,q=u*u+v*v+(u+v)*(u+v);
   s+=q<=50;t+=q<=72;
  }
 }while(next_permutation(w,w+6));
 table[rank6(a)]=t==42+(m%3==0)?2:s==30+(m%3==0);
}
int score(V &r,int*b){
 int p[6]={};
 for(int i=0;i<r.size();i++)if(b[i]!=2){
 for(int a=r[i];a;a&=a-1)p[__builtin_ctz(a)]+=b[i]?1:8;}
 for(int &z:p)z=idx[z];
 sort(p,p+6);
 return table[rank6(p)];
}

thread_local long long nodes;
bool dfs(const V&r,int i,int *b,int *count,int *p){
 nodes++;
 if(i==17){
  int v[6];for(int j=0;j<6;j++)v[j]=idx[p[j]];
  sort(v,v+6);return table[rank6(v)]==2;
 }
 for(int c=(i&&r[i]==r[i-1]?b[i-1]:0);c<3;c++){
  if(count[c]==(c==0?5:6))continue;
  count[c]++;b[i]=c;
  if(c!=2)for(int x=r[i];x;x&=x-1)p[__builtin_ctz(x)]+=c==0?8:1;
  bool ok=dfs(r,i+1,b,count,p);
  if(c!=2)for(int x=r[i];x;x&=x-1)p[__builtin_ctz(x)]-=c==0?8:1;
  count[c]--;
  if(ok)return true;
 }
 return false;
}
int main(){
 for(int i=0;i<42;i++){C[i][0]=1;for(int j=1;j<=6&&j<=i;j++)C[i][j]=C[i-1][j-1]+C[i-1][j];}
 int a[6],k=0;
 for(int i=0;i<=7;i++)for(int j=0;j<=7-i;j++)idx[8*i+j]=k,x[k]=i,y[k++]=j;
 build(a,0);

 #pragma omp parallel for num_threads(6) schedule(dynamic)
 for(int f=0;f<96;f++){
  ifstream in("patterns17/"+to_string(f)+".bin",ios::binary);
  ofstream out("proof17/"+to_string(f)+".bin",ios::binary),bad("proof17/"+to_string(f)+".txt");
  if(!in||!out||!bad)abort();
  int u;long long records=0,fail=0,work=0;
  while((u=in.get())!=EOF){
   V r(17-u,0);for(int j=0;j<u;j++)r.push_back(in.get());
   int b[17],ct[3]={},p[6]={};nodes=0;
   bool ok=dfs(r,0,b,ct,p);work+=nodes;records++;
   uint32_t word=0xffffffffu;
   if(ok){word=0;for(int j=16;j>=0;j--)word=word*3+b[j];}
   else{fail++;for(int x:r)bad<<x<<" ";bad<<'\n';}
   out.write((char*)&word,4);
   if(records%1000000==0){
    #pragma omp critical
    cerr<<"part "<<f<<" "<<records<<" "<<fail<<endl;
   }
  }
  #pragma omp critical
  cout<<f<<" "<<records<<" "<<fail<<" "<<work<<endl;
 }
}
