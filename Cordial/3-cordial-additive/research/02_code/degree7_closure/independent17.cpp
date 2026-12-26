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
bool possible(const V&a,const vector<pair<int,int>>& groups,const V&take,int left){
 int v=left;for(auto p:groups)v+=p.second;
 int m=17,s=accumulate(a.begin(),a.end(),0);
 int l[6]={},h[6][6]={};
 for(int j=1;j<6;j++)for(int i=0;i<j;i++){
  int b=a[j*(j-1)/2+i];l[i]+=b;l[j]+=b;h[i][j]=h[j][i]=b;
 }
 for(int i=0;i<6;i++){
  int need=(m-7)*l[i]+2*s-210;
  if(need<=0)continue;
  for(int j=0;j<6;j++)if(i!=j && l[i]+h[i][j]>7+l[j]){
   int w=1;
   for(int k=0;k<groups.size();k++){
    int x=groups[k].first;
    if(j==5?take[k]>0:((x>>j)&1))w=max(w,__builtin_popcount(x)+(take[k]>0));
   }
   need-=(7-w)*(l[i]+h[i][j]-7-l[j]);
  }
  if(need>0)return false;
 }
 return true;
}
int strength(V &r,string b,int n){
 H cap={},used={},agg={};
 for(int i=0;i<n;i++)cap[i<5?0:i<11?1:2]++;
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


struct Seed{V A,D;int b,c;};
vector<Seed> seeds[2];atomic<long long> walk_count{0};
bool bal(H h){return *max_element(h.begin(),h.end())-*min_element(h.begin(),h.end())<=1;}
void init_seeds(){
 V labels;for(int i=0;i<17;i++)labels.push_back(i<5?0:i<11?1:2);
 for(int flip=0;flip<2;flip++)for(int m=1;m<=3;m++)for(int k=1;k<=3;k++){
  bool found=false;Seed chosen;H base=flip?H{58,56,56}:H{41,39,39};
  for(int ac=0;ac<(int)pow(3,m)&&!found;ac++)for(int dc=0;dc<(int)pow(3,k)&&!found;dc++){
   V A(m),D(k);int a=ac,d=dc;for(int&i:A)i=a%3,a/=3;for(int&i:D)i=d%3,d/=3;
   for(int b=0;b<3&&!found;b++)for(int c=0;c<3&&!found;c++){
    H v={},e={};for(int x:A)v[x]++;for(int x:D)v[x]++;
    for(int x:labels)v[(x+b)%3]++,v[(x+c)%3]++;
    for(int i=0;i<3;i++)e[(i+b+c)%3]=base[i];
    for(int x:A)for(int y:labels)e[(x+y+b)%3]++;
    for(int x:D)for(int y:labels)e[(x+y+c)%3]++;
    if(bal(v)&&bal(e))chosen={A,D,b,c},found=true;
   }
  }
  require(found);seeds[flip].push_back(chosen);
 }
}
H sum_profile(const array<H,17>&h,V ids,V cols){
 H e={};for(int j=0;j<ids.size();j++)for(int c=0;c<3;c++)e[(c+cols[j])%3]+=h[ids[j]][c];return e;
}
int sq(H e){return e[0]*e[0]+e[1]*e[1]+e[2]*e[2];}
void full_walk(const V&r,const string&b){
 bool adj[17][17]={};int left[17]={};array<H,17>h={};
 for(int i=0;i<17;i++){left[i]=7-__builtin_popcount(r[i]);for(int j=0;j<6;j++)adj[i][j]=(r[i]>>j)&1;}
 for(int j=6;j<17;j++){
  V rows(17);iota(rows.begin(),rows.end(),0);
  sort(rows.begin(),rows.end(),[&](int a,int b){return left[a]!=left[b]?left[a]>left[b]:a<b;});
  for(int x=0;x<7;x++){int i=rows[x];require(left[i]>0);left[i]--;adj[i][j]=true;}
 }
 for(int x:left)require(x==0);
 for(int i=0;i<17;i++)for(int j=0;j<17;j++)if(adj[i][j])h[j][b[i]-'0']++;
 for(int flip=0;flip<2;flip++){
  V C(17,-1);H E=flip?H{4,5,5}:H{6,4,4};
  auto step=[&](V ids,V word){
   sort(word.begin(),word.end());V best;H bestE;int cost=INT_MAX;
   do{H s=sum_profile(h,ids,word),d;for(int i=0;i<3;i++)d[i]=E[i]-s[i];
    if(sq(d)<cost)cost=sq(d),best=word,bestE=d;
   }while(next_permutation(word.begin(),word.end()));
   E=bestE;for(int i=0;i<ids.size();i++)C[ids[i]]=best[i];require(sq(E)<=72);
  };
  step({6,7},{1,2});
  for(int j=8;j<17;j+=3){for(int&i:E)i+=7;step({j,j+1,j+2},{0,1,2});}
  V w={0,0,1,1,2,2};bool found=false;
  do{if(sum_profile(h,{0,1,2,3,4,5},w)==H{14+E[0],14+E[1],14+E[2]}){found=true;break;}}
  while(next_permutation(w.begin(),w.end()));
  require(found);copy(w.begin(),w.end(),C.begin());
  H raw={},nb={},nc={};
  for(int i=0;i<17;i++)nb[b[i]-'0']++,nc[C[i]]++;
  require(nb==H{5,6,6}&&nc==H{5,6,6});
  for(int i=0;i<17;i++)for(int j=0;j<17;j++)if(adj[i][j]!=bool(flip))raw[(b[i]-'0'+C[j])%3]++;
  require(raw==(flip?H{58,56,56}:H{41,39,39}));
  for(auto &s:seeds[flip]){
   H vertices={},edges={};
   for(int i=0;i<3;i++){vertices[(i+s.b)%3]+=nb[i];vertices[(i+s.c)%3]+=nc[i];edges[(i+s.b+s.c)%3]+=raw[i];}
   for(int a:s.A){vertices[a]++;for(int i=0;i<17;i++)edges[(a+b[i]-'0'+s.b)%3]++;}
   for(int d:s.D){vertices[d]++;for(int j=0;j<17;j++)edges[(d+C[j]+s.c)%3]++;}
   require(bal(vertices)&&bal(edges));
  }
  walk_count+=9;
 }
}
void check(V r){
 sort(r.begin(),r.end());require(r.size()<=17);r.insert(r.begin(),17-r.size(),0);
 checked++;U word=0;
 for(int i=0;i<4;i++){int x=stream.get();require(x>=0);word|=U(x)<<(8*i);}
 if(word==0xffffffffu){ 
  #pragma omp critical
  {exceptional.insert(r);}
  return;
 }
 string b;for(int i=0;i<17;i++)b+=char('0'+word%3),word/=3;
 require(word==0&&strength(r,b,17)>72);
 full_walk(r,b);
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
  if(n==5 && !possible(a,groups,take,left)) goto skip;
  if(rows.size()+left<=17 && allowed(a,n+1)){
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
 require(argc==2);init_seeds();string dir=string(argv[1])+"/";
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
 cout<<"PASS patterns="<<checked<<" positive="<<(checked-exceptional.size())<<" classified_cases="<<exceptional.size()<<" full_outer_walks="<<walk_count<<" errors=0"<<endl;
 for(auto v:exceptional){for(int x:v)cout<<x<<" ";cout<<endl;}
}
