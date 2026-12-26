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

 ofstream report("remaining.txt"),proof("repair.txt");
 mt19937 rng(177);
 for(int f=0;f<96;f++){
  ifstream in("new/"+to_string(f)+".txt");
  string line;
  while(getline(in,line)){
   istringstream iss(line);V r;int a,z;iss>>z;while(iss>>a)r.push_back(a);
   int u=r.size();
   for(int n=max(16,u);n<=max(16,u)+3;n++){
    int b[40];for(int i=0;i<n;i++)b[i]=i%3;
    bool ok=false;
    for(int t=0;t<10000;t++){
     shuffle(b,b+n,rng);
     int sc=score(r,b);
     int sum[3]={};
     for(int j=0;j<u;j++)sum[b[j]]+=__builtin_popcount(r[j]);
     if(sc==2||(sc==1&&sum[0]%6&&sum[1]%6&&sum[2]%6)){
      proof<<n<<" ";for(int i=0;i<u;i++)proof<<b[i];proof<<" "<<line<<"\n";ok=true;break;}
    }
    if(ok)break;
    report<<n<<" "<<line<<"\n";
   }
  }
 }
}
