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

 #pragma omp parallel for num_threads(5) schedule(dynamic)
 for(int f=0;f<96;f++){
  ifstream in("proof27/"+to_string(f)+".txt");ofstream out("repairs27/"+to_string(f)+".txt"),miss("repairs27/"+to_string(f)+".bad");
  string l;mt19937 rng(f+555);
  while(getline(in,l)){
   V r;istringstream is(l);int x;while(is>>x)r.push_back(x);
   int u=r.size(),n=max(27,u);
   bool ok=false;
   for(;n<=max(27,u+4);n++){
    int b[48];for(int i=0;i<n;i++)b[i]=i%3;
    vector<string> cand;
    bool pair=false;
    for(int t=0;t<4000;t++){
     shuffle(b,b+n,rng);if(score(r,b)!=2)continue;
     int sum[3]={};for(int j=0;j<u;j++)sum[b[j]]+=__builtin_popcount(r[j]);
     string word;for(int j=0;j<n;j++)word+=char('0'+b[j]);
     if(sum[0]%7&&sum[1]%7&&sum[2]%7){
      out<<n<<" "<<word<<" - "<<l<<'\n';ok=true;break;}
     if(pair||n>u+2)continue;
     for(auto &p:cand){
      int C[9]={};
      for(int j=0;j<n;j++)C[3*b[j]+p[j]-'0']++;
      if(*min_element(C,C+9)>0&&*max_element(C,C+9)<=6){
       pair=true;out<<n<<" "<<word<<" "<<p<<" "<<l<<'\n';break;}
     }
     if(cand.size()<40)cand.push_back(word);
     if(pair&&t>100)break;
    }
    if(ok)break;
    if(!pair)miss<<n<<" "<<l<<'\n';
   }
  }
 }
}
