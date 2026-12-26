#include<bits/stdc++.h>
using namespace std;
using V=vector<int>;
using U=uint64_t;
int A[6][6];
unordered_map<U,bool> order_cache[7];
bool maximal(int n){
 U key=0;
 for(int j=1;j<n;j++)for(int i=0;i<j;i++)key=5*key+A[i][j];
 auto &m=order_cache[n];auto it=m.find(key);if(it!=m.end())return it->second;
 int p[]={0,1,2,3,4,5};
 do{
 int diff=0;
 for(int j=1;j<n&&!diff;j++)for(int i=0;i<j&&!diff;i++)diff=A[p[i]][p[j]]-A[i][j];
 if(diff>0)return m[key]=false;
 }while(next_permutation(p,p+n));
 return m[key]=true;
}
int cache[1<<23];
int idx[36],xv[21],yv[21];
bool good(int *v){
 sort(v,v+6);
 U b=0;for(int i=0;i<6;i++)b=b*21+v[i];
 int &entry=cache[(b*2654435761ULL)>>0 & ((1<<23)-1)];
 if(entry&&abs(entry)==int(b+1))return entry>0;
 int h[6][3],m=0;
 for(int i=0;i<6;i++){int x=xv[v[i]],y=yv[v[i]];h[i][0]=x;h[i][1]=y;h[i][2]=5-x-y;m+=y+2*h[i][2];}
 int w[]={0,0,1,1,2,2};bool seen[31][31]={};int cnt=0;
 do{
 int a=0,b=0;
 for(int i=0;i<6;i++){a+=h[i][w[i]];b+=h[i][(w[i]+1)%3];}
 if(!seen[a][b]){
 seen[a][b]=true;int u=a-10,v=b-10;
 cnt+=u*u+v*v+(u+v)*(u+v)<=50;}
 }while(next_permutation(w,w+6));
 bool ok=cnt==(m%3?30:31);entry=(ok?1:-1)*int(b+1);return ok;
}
long long total=0,failed=0;
mt19937 rng(91);
ofstream miss("hard.txt"),proof("extra.bin",ios::binary);
void leaf(V r){
 sort(r.begin(),r.end());
 if(++total%1000000==0)cerr<<total<<" "<<failed<<endl;
 int u=r.size(),n=max(11,u),b[30];for(int i=0;i<n;i++)b[i]=i%3;
 for(int z=0;z<3000;z++){
 shuffle(b,b+n,rng);
 int p[6]={};
 for(int i=0;i<u;i++)if(b[i]!=2){
 for(int a=r[i];a;a&=a-1)p[__builtin_ctz(a)]+=b[i]?1:6;}
 for(int &x:p)x=idx[x];
 if(good(p)){
 U code=0;for(int i=u-1;i>=0;i--)code=code*3+b[i];
 proof.write((char*)&code,6);return;}
 }
 failed++;for(int i:r)miss<<i<<" ";miss<<"\n";
 U mark=(1ULL<<48)-1;proof.write((char*)&mark,6);
}
void gen(V r,int k){
 if(k==6){leaf(r);return;}
 sort(r.begin(),r.end());
 int n=r.size();
 function<void(int,int)> rec=[&](int start,int left){
 for(int i=0;i<k;i++)if(A[i][k]==5)return;
 if(maximal(k+1)){
 V s=r;s.insert(s.end(),left,1<<k);gen(s,k+1);}
 if(!left)return;
 for(int i=start;i<n;i++){
 if(i>start&&r[i]==r[i-1])continue;
 int x=r[i];if(__builtin_popcount(x)>=5)continue;
 r[i]+=1<<k;for(int j=0;j<k;j++)A[k][j]=A[j][k]+=x>>j&1;
 rec(i+1,left-1);
 r[i]=x;for(int j=0;j<k;j++)A[k][j]=A[j][k]-=x>>j&1;}
 };
 for(int i=0;i<k;i++)A[i][k]=A[k][i]=0;
 rec(0,5);
}
int main(){int i=0;for(int x=0;x<=5;x++)for(int y=0;y<=5-x;y++)idx[6*x+y]=i,xv[i]=x,yv[i++]=y;

 string line;
 ifstream f("miss.txt");
 while(getline(f,line)){istringstream in(line);V r;int x;while(in>>x)r.push_back(x);leaf(r);}
 cout<<total<<" "<<failed<<endl;}
