// g++ -std=c++17 -O3 -static verify.cpp -o verify.exe
// Run with the directory containing proof.bin, extra.bin and hard.txt.
#include <bits/stdc++.h>
using namespace std;
using V=vector<int>;
using U=uint64_t;
using H=array<int,3>;
ifstream firstPass,secondPass,exceptions;
long long total=0,extra=0,hard=0;
void require(bool b){if(!b)throw runtime_error("Certificate rejected");}
U readWord(ifstream& f){
 unsigned char bytes[6];require(bool(f.read((char*)bytes,6)));
 U x=0;for(int i=5;i>=0;i--)x=256*x+bytes[i];return x;
}
unordered_set<U> valid;
vector<H> errors[3];
void cover(array<H,6> h){
 sort(h.begin(),h.end());U key=0;int m=0;
 for(auto a:h){key=key*36+6*a[0]+a[1];m+=a[1]+2*a[2];}
 if(valid.count(key))return;
 bool seen[31][31]={};
 V w={0,0,1,1,2,2};
 do{
  H c={};
  for(int i=0;i<6;i++)for(int j=0;j<3;j++)c[(j+w[i])%3]+=h[i][j];
  seen[c[0]][c[1]]=true;
 }while(next_permutation(w.begin(),w.end()));
 for(H e:errors[m%3])require(seen[10+e[0]][10+e[1]]);
 valid.insert(key);
}
void check(V rows){
 total++;
 sort(rows.begin(),rows.end());
 const U marker=(1ULL<<48)-1;
 U x=readWord(firstPass);
 if(x==marker){extra++;x=readWord(secondPass);}
 if(x==marker){
  hard++;string line;require(bool(getline(exceptions,line)));
  istringstream input(line);V r;int a;while(input>>a)r.push_back(a);
  require(r==rows);return;
 }
 H used={},capacity={};array<H,6> h={};
 for(int i=0;i<max(11,int(rows.size()));i++)capacity[i%3]++;
 for(int a:rows){
  int b=x%3;x/=3;used[b]++;
  require(a>0&&a<63);
  for(int j=0;j<6;j++)if(a&(1<<j))h[j][b]++;
 }
 require(!x);
 for(int i=0;i<3;i++)require(used[i]<=capacity[i]);
 for(auto a:h)require(a[0]+a[1]+a[2]==5);
 cover(h);
}
// A prefix can survive precisely when no permutation increases its intersection list.
unordered_map<U,bool> keep[7];
vector<V> reorder[7];
bool allowed(const V& a,int n){
 U key=0;for(int x:a)key=key*6+x;
 auto& table=keep[n];auto it=table.find(key);if(it!=table.end())return it->second;
 for(auto& q:reorder[n]){
  for(int i=0;i<(int)a.size();i++){
   if(a[q[i]]>a[i])return table[key]=false;
   if(a[q[i]]<a[i])break;
  }
 }
 return table[key]=true;
}
void enumerate(V rows,int n,V a){
 if(n==6){check(rows);return;}
 sort(rows.begin(),rows.end());
 vector<pair<int,int>> groups;
 for(int x:rows){
  if(groups.empty()||groups.back().first!=x)groups.emplace_back(x,0);
  groups.back().second++;
 }
 V take(groups.size(),0);
 int base=a.size();a.resize(base+n,0);
 function<void(int,int)> extend=[&](int start,int left){
  if(find(a.begin()+base,a.end(),5)!=a.end())return;
  if(allowed(a,n+1)){
   V next(left,1<<n);
   for(int i=0;i<(int)groups.size();i++){
    auto [x,c]=groups[i];
    next.insert(next.end(),c-take[i],x);
    next.insert(next.end(),take[i],x|(1<<n));
   }
   enumerate(next,n+1,a);
  }
  if(!left)return;
  for(int i=start;i<(int)groups.size();i++){
   auto [x,c]=groups[i];
   if(take[i]==c||__builtin_popcount(x)==5)continue;
   take[i]++;
   for(int j=0;j<n;j++)a[base+j]+=(x>>j)&1;
   extend(i,left-1);
   for(int j=0;j<n;j++)a[base+j]-=(x>>j)&1;
   take[i]--;
  }
 };
 extend(0,5);
}
int main(int argc,char**argv){
 require(argc==2);string dir=string(argv[1])+"/";
 firstPass.open(dir+"proof.bin",ios::binary);
 secondPass.open(dir+"extra.bin",ios::binary);exceptions.open(dir+"hard.txt");
 for(int i=-7;i<=7;i++)for(int j=-7;j<=7;j++){
  int k=-i-j;if(i*i+j*j+k*k<=50)errors[(j+2*k+90)%3].push_back({i,j,k});
 }
 for(int n=1;n<=6;n++){
  V p(n);iota(p.begin(),p.end(),0);
  do{
   V q;
   for(int j=1;j<n;j++)for(int i=0;i<j;i++){
    int b=max(p[i],p[j]);q.push_back(b*(b-1)/2+min(p[i],p[j]));
   }
   reorder[n].push_back(q);
  }while(next_permutation(p.begin(),p.end()));
 }
 enumerate({},0,{});
 require(firstPass.peek()==EOF&&secondPass.peek()==EOF&&exceptions.peek()==EOF);
 cout<<"PASS patterns="<<total<<" second="<<extra<<" residual="<<hard<<" profiles="<<valid.size()<<endl;
}
