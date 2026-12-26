#include<bits/stdc++.h>
using namespace std;
using H=array<int,3>;
using V=vector<int>;
H add(H a,H b){for(int i=0;i<3;i++)a[i]+=b[i];return a;}
H conv(H a,H b){H c={};for(int i=0;i<3;i++)for(int j=0;j<3;j++)c[(i+j)%3]+=a[i]*b[j];return c;}
int norm(H e){return e[0]*e[0]+e[1]*e[1]+e[2]*e[2];}
int moment(H e){return ((e[1]-e[2])%3+3)%3;}
bool bal(H a){return *max_element(a.begin(),a.end())-*min_element(a.begin(),a.end())<=1;}
struct Word{H count;int c[6];};
vector<Word> words;
struct Option{int word;H a,d,constant;};
vector<Option> options[9];
vector<H> errors[3];
V r={5,6,7,7,7,7,7,11,16,32,56,56,56,56,56,56};
vector<H> comp(int n){vector<H>s;for(int i=0;i<=n;i++)for(int j=0;j<=n-i;j++)s.push_back({i,j,n-i-j});return s;}
vector<H> targets(int n){auto c=comp(n);vector<H>out;for(auto h:c)if(bal(h))out.push_back(h);return out;}
void init(){
 for(int z=0;z<729;z++){
  Word w={};int v=z;
  for(int j=0;j<6;j++){w.c[j]=v%3;w.count[v%3]++;v/=3;}
  words.push_back(w);
 }
 for(int i=-7;i<=7;i++)for(int j=-7;j<=7;j++){
  H e={i,j,-i-j};if(norm(e)<=72)errors[moment(e)].push_back(e);
 }
 for(int m=1;m<=3;m++)for(int k=1;k<=3;k++){
  int id=(m-1)*3+k-1;
  for(int j=0;j<729;j++)for(H a:comp(m))for(H d:comp(k)){
   if(!bal(add(add(H{10,8,8},words[j].count),add(a,d))))continue;
   H outer=add(conv(a,H{6,5,5}),conv(add(H{4,3,3},words[j].count),d));
   H cross=conv(H{6,5,5},add(H{4,3,3},words[j].count));
   for(H e:targets(16*(9+m+k))){
    H constant;for(int i=0;i<3;i++)constant[i]=H{24,23,23}[i]+e[i]-outer[i]-cross[i];
    options[id].push_back({j,a,d,constant});
   }
  }
 }
}
int main(){
 init();int b[16],h[6][3],count[3]={6,5,5};
 mt19937 rng(12);V B;for(int i=0;i<16;i++)B.push_back(i<6?0:i<11?1:2);
 bool done[9]={};int remain=9;ofstream out("terminal16_comp.txt");
 for(int step=0;step<5000&&remain;step++){
  if(step)shuffle(B.begin(),B.end(),rng);
  memset(h,0,sizeof h);
  for(int i=0;i<16;i++)for(int j=0;j<6;j++)if((r[i]>>j)&1)h[j][B[i]]++;
  H agg={};for(auto x:h)for(int i=0;i<3;i++)agg[i]+=x[i];int cl=moment(agg);
  H kernel[729]={};
  for(int j=0;j<729;j++)for(int z=0;z<6;z++)for(int c=0;c<3;c++)kernel[j][(c+words[j].c[z])%3]+=h[z][c];
  for(int id=0;id<9;id++)if(!done[id]){
   map<H,Option> witness;
   for(auto &op:options[id]){
    H e=add(op.constant,kernel[op.word]);
    if(norm(e)<=72&&moment(e)==cl)witness[e]=op;
   }
   bool good=true;for(H e:errors[cl])if(!witness.count(e))good=false;
   if(!good)continue;
   done[id]=true;remain--;
   out<<id<<" ";for(int x:B)out<<x;out<<" "<<cl<<" "<<errors[cl].size()<<'\n';
   for(H e:errors[cl]){
    auto op=witness[e];for(int x:e)out<<x<<" ";
    out<<op.word<<" ";for(int x:op.a)out<<x<<" ";for(int x:op.d)out<<x<<" ";out<<'\n';
   }
   cerr<<"covered "<<id<<" step "<<step<<endl;
  }
 }
 cout<<"remaining "<<remain<<endl;
}

