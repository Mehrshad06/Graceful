#include<bits/stdc++.h>
using namespace std;
using V=vector<int>;
using U=uint64_t;
int C[35][7],idx[49],x[28],y[28];
unsigned char table[1200000];
int rank6(int *a){int c=0;for(int i=0;i<6;i++)c+=C[a[i]+i][i+1];return c;}
void build(int *a,int n){
 if(n<6){for(a[n]=n?a[n-1]:0;a[n]<28;a[n]++)build(a,n+1);return;}
 int w[]={0,0,1,1,2,2},h[6][3],m=0;
 for(int i=0;i<6;i++)h[i][0]=x[a[i]],h[i][1]=y[a[i]],h[i][2]=6-h[i][0]-h[i][1],m+=h[i][1]+2*h[i][2];
 bool seen[37][37]={};int s=0,t=0;
 do{
  int b=0,c=0;
  for(int i=0;i<6;i++)b+=h[i][w[i]],c+=h[i][(w[i]+1)%3];
  if(!seen[b][c]){
   seen[b][c]=true;int u=b-12,v=c-12,q=u*u+v*v+(u+v)*(u+v);
   s+=q<=50;t+=q<=72;
  }
 }while(next_permutation(w,w+6));
 table[rank6(a)]=t==42+(m%3==0)?2:s==30+(m%3==0);
}
int score(V &r,int*b){
 int p[6]={};
 for(int i=0;i<r.size();i++)if(b[i]!=2){
 for(int a=r[i];a;a&=a-1)p[__builtin_ctz(a)]+=b[i]?1:7;}
 for(int &z:p)z=idx[z];
 sort(p,p+6);
 return table[rank6(p)];
}
int main(){
 for(int i=0;i<35;i++){C[i][0]=1;for(int j=1;j<=6&&j<=i;j++)C[i][j]=C[i-1][j-1]+C[i-1][j];}
 int a[6],k=0;
 for(int i=0;i<=6;i++)for(int j=0;j<=6-i;j++)idx[7*i+j]=k,x[k]=i,y[k++]=j;
 build(a,0);
 cerr<<count(begin(table),end(table),2)<<" complete"<<endl;
 #pragma omp parallel for num_threads(7) schedule(dynamic)
 for(int f=0;f<96;f++){
  ifstream in("parts/"+to_string(f)+".bin",ios::binary);
  ofstream out("new/"+to_string(f)+".bin",ios::binary),miss("new/"+to_string(f)+".txt");
  int u,total=0,bad=0;mt19937 rng(181+f);
  while((u=in.get())!=EOF){
   V r(u);for(int&v:r)v=in.get();
   int b[36];for(int i=0;i<u;i++)b[i]=i%3;
   U word=0;
   int best=0;unsigned short seed=0;
   for(int i=1;i<=250;i++){
    shuffle(b,b+u,rng);
    int z=score(r,b);
    if(z==1){
     int sum[3]={};
     for(int j=0;j<u;j++)sum[b[j]]+=__builtin_popcount(r[j]);
     if(sum[0]%6&&sum[1]%6&&sum[2]%6)z=2;
    }
    if(z>best){
     best=z;seed=i;word=0;
     for(int j=u-1;j>=0;j--)word=word*3+b[j];
     if(z==2)break;
    }
   }
   if(best<2){
    bad++;miss<<best;for(int v:r)miss<<" "<<v;miss<<"\n";}
   word|=U(best)<<60;out.write((char*)&word,8);total++;
  }
  #pragma omp critical
  cout<<f<<" "<<total<<" "<<bad<<endl;
 }
}
