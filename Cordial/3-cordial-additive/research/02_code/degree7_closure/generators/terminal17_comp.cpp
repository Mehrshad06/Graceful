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
V r;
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
   if(!bal(add(add(H{8,10,10},words[j].count),add(a,d))))continue;
   H outer=add(conv(a,H{5,6,6}),conv(add(H{3,4,4},words[j].count),d));
   H cross=conv(H{5,6,6},add(H{3,4,4},words[j].count));
   for(H e:targets(17*(10+m+k))){
    H constant;for(int i=0;i<3;i++)constant[i]=H{25,26,26}[i]+e[i]-outer[i]-cross[i];
    options[id].push_back({j,a,d,constant});
   }
  }
 }
}

int main(){
 init();ofstream out("terminal17_comp.txt"),failure("terminal17_comp_remaining.txt");
 vector<V> patterns;
 for(int f=0;f<96;f++){
  ifstream in("proof17/"+to_string(f)+".txt");string line;
  while(getline(in,line)){
   istringstream a(line);V r;int x;while(a>>x)r.push_back(x);patterns.push_back(r);
  }
 }
 cerr<<"residuals "<<patterns.size()<<endl;
 int donePatterns=0;
 for(int code=0;code<patterns.size();code++){
  r=patterns[code];
  int h[6][3];mt19937 rng(120+code);
  V B;for(int i=0;i<17;i++)B.push_back(i<5?0:i<11?1:2);
  bool done[9]={};int remain=9;
  for(int step=0;step<15000&&remain;step++){
   if(step)shuffle(B.begin(),B.end(),rng);
   memset(h,0,sizeof h);
   for(int i=0;i<17;i++)for(int j=0;j<6;j++)if((r[i]>>j)&1)h[j][B[i]]++;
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
    out<<code<<" "<<id<<" ";for(int x:B)out<<x;out<<" "<<cl<<" "<<errors[cl].size()<<'\n';
    for(H e:errors[cl]){
     auto op=witness[e];for(int x:e)out<<x<<" ";
     out<<op.word<<" ";for(int x:op.a)out<<x<<" ";for(int x:op.d)out<<x<<" ";out<<'\n';
    }
   }
  }
  for(int id=0;id<9;id++)if(!done[id]){failure<<code<<" "<<id<<" ";for(int x:r)failure<<x<<" ";failure<<'\n';}
  cout<<code<<" "<<remain<<endl;donePatterns+=!remain;
 }
 cerr<<"closed "<<donePatterns<<" / "<<patterns.size()<<endl;
}
