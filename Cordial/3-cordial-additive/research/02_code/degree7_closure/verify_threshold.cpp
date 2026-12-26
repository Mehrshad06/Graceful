#include<bits/stdc++.h>
using namespace std;
using V=vector<int>;
using U=uint64_t;
using H=array<int,3>;
vector<pair<V,V>> jobs;

thread_local ifstream stream;
thread_local unordered_map<U,int> cache;
atomic<int> checked{0};
set<V> exceptional;
void require(bool b){if(!b)throw runtime_error("Invalid proof");}
bool possible(const V&a,int k,int n,const vector<pair<int,int>>& groups,const V&take){
 int l[6]={},h[6][6]={};
 for(int j=1;j<k;j++)for(int i=0;i<j;i++){
  int x=a[j*(j-1)/2+i];l[i]+=x;l[j]+=x;h[i][j]=h[j][i]=x;
 }
 int i=max_element(l,l+k)-l,d=l[i];n=max(n,27);
 int need=(n-7)*d+accumulate(l,l+k,0)-210;
 if(need<=0)return true;
 if(need>(n-6)*max(0,d-7))return false;
 for(int j=0;j<6;j++)if(i!=j&&d+h[i][j]>7+l[j]){
  int w=1;
  for(int t=0;t<groups.size();t++){
   int x=groups[t].first;
   if(j==k-1 ? take[t]>0 : ((x>>j)&1))w=max(w,__builtin_popcount(x)+(take[t]>0));
  }
  need-=(7-w)*(d+h[i][j]-7-l[j]);
 }
 return need<=0;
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
 U key=0;for(auto v:h){require(v[0]+v[1]+v[2]==7);key=key*64+8*v[0]+v[1];}
 if(cache.count(key))return cache[key];
 bool seen[43][43]={};
 V w={0,0,1,1,2,2};
 do{
  H t={};
  for(int j=0;j<6;j++)for(int i=0;i<3;i++)t[(i+w[j])%3]+=h[j][i];
  seen[t[0]][t[1]]=true;
 }while(next_permutation(w.begin(),w.end()));
 int lowest=73;
 for(int x=-7;x<=7;x++)for(int y=-7;y<=7;y++){
  int z=-x-y;
  if((y-z-agg[1]+agg[2])%3==0&&!seen[14+x][14+y])
   lowest=min(lowest,x*x+y*y+z*z);
 }
 return cache[key]=lowest;
}

thread_local map<V,vector<pair<string,string>>> extra;
atomic<int> repairs{0},pairs{0},special{0};
bool strong(const V&r,const string&b){
 H agg={};
 for(int i=0;i<r.size();i++)agg[b[i]-'0']+=__builtin_popcount(r[i]);
 return agg[0]%7&&agg[1]%7&&agg[2]%7;
}
void check(V r){
 sort(r.begin(),r.end());int u=r.size();checked++;
 unsigned __int128 word=0;
 for(int i=0;i<9;i++){int x=stream.get();require(x>=0);word|=((unsigned __int128)x)<<(8*i);}
 if(word!=(((unsigned __int128)1<<72)-1)){
  string b;for(int i=0;i<u;i++){b+=char('0'+word%3);word/=3;}
  require(!word&&strength(r,b,u)>72&&strong(r,b));return;
 }
 repairs++;
 V boundary={3,3,3,3,3,3,5,10,12,12,12,12,20,24,36,40,48,48,48,48,48};
 if(r==boundary){
  string b="210200012010110222211001122";
  require(strength(r,b,27)>72);
  for(int c=0;c<3;c++)require(count(b.begin(),b.begin()+21,char('0'+c))==7);
  special++;
 }
 require(extra.count(r));int next=(r==boundary?28:max(27,u));
 for(auto &rec:extra.at(r)){
  auto b=rec.first,c=rec.second;
  int n=b.size();
  require(n==next||n==next-1);
  require(n>=max(27,u)&&strength(r,b,n)>72);
  if(c=="-"){require(strong(r,b));return;}
  require(c.size()==n&&strength(r,c,n)>72);
  int cross[9]={};
  for(int i=0;i<n;i++){
   require(b[i]>='0'&&b[i]<='2'&&c[i]>='0'&&c[i]<='2');
   cross[3*(b[i]-'0')+c[i]-'0']++;
  }
  for(int i=0;i<3;i++){
   require(count(b.begin(),b.end(),char('0'+i))==(n+2-i)/3);
   require(count(c.begin(),c.end(),char('0'+i))==(n+2-i)/3);
  }
  require(*min_element(cross,cross+9)>0&&*max_element(cross,cross+9)<=6);
  pairs++;next=n+1;
 }
 require(false);
}
// A prefix can survive precisely when no permutation increases its intersection list.
thread_local unordered_map<U,bool> keep[7];
vector<V> reorder[7];
bool allowed(const V& a,int n){
 U key=0;for(int x:a)key=key*7+x;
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
  if(find(a.begin()+base,a.end(),7)!=a.end())return;
  if(n>=2 && *max_element(a.begin()+base,a.end())>a[0])return;
  if(!possible(a,n+1,rows.size(),groups,take))return;
  if(possible(a,n+1,rows.size()+left,groups,take) && allowed(a,n+1)){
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
 extend(0,7);
}

int main(int argc,char **argv){
 require(argc==2);string dir=string(argv[1])+"/";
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
  extra.clear();
  ifstream data(dir+to_string(f)+".txt");
  string line;while(getline(data,line)){
   istringstream in(line);int n,x;string b,c;V r;in>>n>>b>>c;while(in>>x)r.push_back(x);
   require(n==b.size());extra[r].push_back({b,c});
  }
  stream.open(dir+to_string(f)+".bin",ios::binary);require(bool(stream));
  for(int j=f;j<jobs.size();j+=96)enumerate(jobs[j].first,4,jobs[j].second);
  require(stream.peek()==EOF);stream.close();
 }
 cout<<"Verified records including exceptions: "<<checked<<" repairs="<<repairs<<" pairs="<<pairs<<" special_n27="<<special<<endl;
 for(auto v:exceptional){for(int x:v)cout<<x<<" ";cout<<endl;}
}
