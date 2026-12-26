#include<bits/stdc++.h>
using namespace std;
using V=vector<int>;
using U=uint64_t;
using H=array<int,3>;
vector<pair<V,V>> jobs;
map<V,pair<int,string>> repairs;
thread_local ifstream stream;
thread_local unordered_map<U,int> cache;
atomic<int> checked{0},fixedCount{0};
set<V> exceptional;
void require(bool b){if(!b)throw runtime_error("Invalid proof");}
bool possible(const V&a,const vector<pair<int,int>>& groups,const V&take,int left){
 int v=left;for(auto p:groups)v+=p.second;
 int m=max(12,v),s=accumulate(a.begin(),a.end(),0);
 int l[6]={},h[6][6]={};
 for(int j=1;j<6;j++)for(int i=0;i<j;i++){
  int b=a[j*(j-1)/2+i];l[i]+=b;l[j]+=b;h[i][j]=h[j][i]=b;
 }
 for(int i=0;i<6;i++){
  int need=(m-7)*l[i]+2*s-150;
  if(need<=0)continue;
  for(int j=0;j<6;j++)if(i!=j && l[i]+h[i][j]>6+l[j]){
   int w=1;
   for(int k=0;k<groups.size();k++){
    int x=groups[k].first;
    if(j==5?take[k]>0:((x>>j)&1))w=max(w,__builtin_popcount(x)+(take[k]>0));
   }
   need-=(6-w)*(l[i]+h[i][j]-6-l[j]);
  }
  if(need>0)return false;
 }
 return true;
}
int strength(V &r,string b,int n){
 H cap={},used={},agg={};
 for(int i=0;i<n;i++)cap[i%3]++;
 array<H,6> h={};
 for(int i=0;i<r.size();i++){
  int c=b[i]-'0';require(c>=0&&c<3);used[c]++;
  for(int j=0;j<6;j++)if((r[i]>>j)&1)h[j][c]++,agg[c]++;
 }
 for(int i=0;i<3;i++)require(used[i]<=cap[i]);
 sort(h.begin(),h.end());
 U key=0;for(auto v:h){require(v[0]+v[1]+v[2]==6);key=key*49+7*v[0]+v[1];}
 if(cache.count(key))return cache[key];
 bool seen[37][37]={};
 V w={0,0,1,1,2,2};
 do{
  H t={};
  for(int j=0;j<6;j++)for(int i=0;i<3;i++)t[(i+w[j])%3]+=h[j][i];
  seen[t[0]][t[1]]=true;
 }while(next_permutation(w.begin(),w.end()));
 int lowest=73;
 for(int x=-7;x<=7;x++)for(int y=-7;y<=7;y++){
  int z=-x-y;
  if((y-z-agg[1]+agg[2])%3==0&&!seen[12+x][12+y])
   lowest=min(lowest,x*x+y*y+z*z);
 }
 if(lowest>50&&agg[0]%6&&agg[1]%6&&agg[2]%6)lowest=73;
 return cache[key]=lowest;
}
void check(V r){
 sort(r.begin(),r.end());int u=r.size();require(u>=12);
 checked++;U word=0;
 for(int i=0;i<8;i++){int x=stream.get();require(x>=0);word+=U(x)<<(8*i);}
 int mode=word>>60;word&=(U(1)<<60)-1;
 if(mode){
  string b;
  for(int i=0;i<u;i++){b+=char('0'+word%3);word/=3;}
  require(!word);
  int a=strength(r,b,u);
  require(a>50);
  if(a>72)return;
 }
 int start=max(16,u);
 auto it=repairs.find(r);
 if(it!=repairs.end()){
  auto [n,b]=it->second;require(n>=start&&strength(r,b,n)>72);
  fixedCount++;
  if(mode&&n==start)return;
  if(!mode&&u>=16&&n==u)return;
  if(n>start)require(n==19&&u==18);
 }
 #pragma omp critical
 {exceptional.insert(r);}
}

// A prefix can survive precisely when no permutation increases its intersection list.
thread_local unordered_map<U,bool> keep[7];
vector<V> reorder[7];
bool allowed(const V& a,int n){
 U key=0;for(int x:a)key=key*6+x;
 auto& table=keep[n];auto it=table.find(key);if(it!=table.end())return it->second;
 for(auto& q:reorder[n]){
  for(int i=0;i<(int)a.size();i++){
   if(a[q[i]]>a[i])return n==6?false:(table[key]=false);
   if(a[q[i]]<a[i])break;
  }
 }
 return n==6?true:(table[key]=true);
}
void enumerate(V rows,int n,V a){
 if(n==4&&!stream.is_open()){jobs.push_back({rows,a});return;}
 sort(rows.begin(),rows.end());
 vector<pair<int,int>> groups;
 for(int x:rows){
  if(groups.empty()||groups.back().first!=x)groups.emplace_back(x,0);
  groups.back().second++;
 }
 V take(groups.size(),0);
 int base=a.size();a.resize(base+n,0);
 function<void(int,int)> extend=[&](int start,int left){
  if(find(a.begin()+base,a.end(),6)!=a.end())return;
  if(n>=2 && *max_element(a.begin()+base,a.end())>a[0])return;
  if(n==5 && !possible(a,groups,take,left)) goto skip;
  if(allowed(a,n+1)){
   V next(left,1<<n);
   for(int i=0;i<(int)groups.size();i++){
    auto [x,c]=groups[i];
    next.insert(next.end(),c-take[i],x);
    next.insert(next.end(),take[i],x|(1<<n));
   }
   if(n==5)check(next);else enumerate(next,n+1,a);
  }
  skip: if(!left)return;
  for(int i=start;i<(int)groups.size();i++){
   auto [x,c]=groups[i];
   if(take[i]==c||__builtin_popcount(x)==6)continue;
   take[i]++;
   for(int j=0;j<n;j++)a[base+j]+=(x>>j)&1;
   extend(i,left-1);
   for(int j=0;j<n;j++)a[base+j]-=(x>>j)&1;
   take[i]--;
  }
 };
 extend(0,6);
}

int main(int argc,char **argv){
 require(argc==2);string dir=string(argv[1])+"/";
 ifstream fix(dir+"repair.txt");string line;
 while(getline(fix,line)){
  istringstream st(line);int n,d;string col;st>>n>>col>>d;V r;int x;while(st>>x)r.push_back(x);
  require(col.size()==r.size());repairs[r]={n,col};
 }
 require(repairs.size()==4861);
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
 #pragma omp parallel for num_threads(6) schedule(dynamic)
 for(int f=0;f<96;f++){
  stream.open(dir+to_string(f)+".bin",ios::binary);require(bool(stream));
  for(int j=f;j<jobs.size();j+=96)enumerate(jobs[j].first,4,jobs[j].second);
  require(stream.peek()==EOF);stream.close();
 }
 cout<<"PASS "<<checked<<" repairs="<<fixedCount<<" exceptions="<<exceptional.size()<<endl;
 for(auto v:exceptional){for(int x:v)cout<<x<<" ";cout<<endl;}
}
