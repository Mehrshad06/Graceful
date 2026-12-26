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
int main(){
 for(int i=0;i<42;i++){C[i][0]=1;for(int j=1;j<=6&&j<=i;j++)C[i][j]=C[i-1][j-1]+C[i-1][j];}
 int a[6],k=0;
 for(int i=0;i<=7;i++)for(int j=0;j<=7-i;j++)idx[8*i+j]=k,x[k]=i,y[k++]=j;
 build(a,0);
 #pragma omp parallel for num_threads(6) schedule(dynamic)
 for(int f=0;f<96;f++){
  ifstream in("patterns27/"+to_string(f)+".bin",ios::binary);
  ofstream out("proof27/"+to_string(f)+".bin",ios::binary),miss("proof27/"+to_string(f)+".txt");
  if(!in||!out)abort();
  int u,total=0,bad=0;mt19937 rng(170+f);
  while((u=in.get())!=EOF){
   V r(u);for(int&v:r)v=in.get();
   int b[48];for(int i=0;i<u;i++)b[i]=i%3;
   unsigned char word[9];memset(word,255,9);
   for(int i=1;i<=500;i++){
    shuffle(b,b+u,rng);
    if(score(r,b)==2){
     int c[3]={};for(int j=0;j<u;j++)c[b[j]]+=__builtin_popcount(r[j]);
     if(c[0]%7==0||c[1]%7==0||c[2]%7==0)continue;
     memset(word,0,9);for(int j=u-1;j>=0;j--){
      int carry=b[j];for(int k=0;k<9;k++){int v=word[k]*3+carry;word[k]=v%256;carry=v/256;}}break;
    }
   }
   if(word[8]==255){
    bad++;for(int v:r)miss<<v<<" ";miss<<"\n";}
   out.write((char*)word,9);total++;
  }
  #pragma omp critical
  cout<<f<<" "<<total<<" "<<bad<<endl;
 }
}
