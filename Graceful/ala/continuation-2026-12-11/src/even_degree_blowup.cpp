// Complete bipartite vertex blowup of a checked alpha-labeled Ala seed.
#define GRACEFUL_CATALOG_LIBRARY
#include "graceful_catalog.cpp"
struct GeneralGraph{int m,k,n,t,a;array<vector<ll>,4>L;vector<pair<int,int>>core;Graph seed;};
GeneralGraph expand(Graph seed,int a){
 need(a>=1,"positive clone factor required");need(verify(seed),"seed is not graceful");
 ll maxAC=max(*max_element(seed.L[0].begin(),seed.L[0].end()),*max_element(seed.L[2].begin(),seed.L[2].end()));
 ll minAC=min(*min_element(seed.L[0].begin(),seed.L[0].end()),*min_element(seed.L[2].begin(),seed.L[2].end()));
 ll maxBD=max(*max_element(seed.L[1].begin(),seed.L[1].end()),*max_element(seed.L[3].begin(),seed.L[3].end()));
 ll minBD=min(*min_element(seed.L[1].begin(),seed.L[1].end()),*min_element(seed.L[3].begin(),seed.L[3].end()));
 bool highAC=maxBD<minAC;if(!highAC&&!(maxAC<minBD))throw Unsupported("seed lacks the required global alpha separation; no blowup conclusion");
 GeneralGraph g{a*seed.m,a*seed.k,a*seed.n,2*a,a,{}, {},seed};
 for(int z=0;z<4;++z){bool high=((z==0||z==2)==highAC);for(ll x:seed.L[z])for(int j=0;j<a;++j)g.L[z].push_back(1LL*a*a*x+(high?-j:1LL*a*j));}
 int off=0;for(int r:seed.parts){for(int i=0;i<r;++i)for(int j:{i,(i+1)%r})for(int u=0;u<a;++u)for(int v=0;v<a;++v)g.core.emplace_back(a*(off+i)+u,a*(off+j)+v);off+=r;}return g;
}
bool verify_general(const GeneralGraph&g){
 ll q=ll(g.n)*(ll(g.m)+g.k+g.t);if(q>50000000)throw runtime_error("verification resource limit reached; no mathematical conclusion");
 if(g.L[0].size()!=size_t(g.m)||g.L[1].size()!=size_t(g.n)||g.L[2].size()!=size_t(g.n)||g.L[3].size()!=size_t(g.k))return false;
 vector<unsigned char>seen(q+1),used(q+1);vector<int>bdeg(g.n),cdeg(g.n);ll count=0;
 for(auto&layer:g.L)for(ll x:layer){if(x<0||x>q||seen[x])return false;seen[x]=1;}
 auto edge=[&](ll x,ll y){ll d=llabs(x-y);if(d<1||d>q||used[d])return false;used[d]=1;++count;return true;};
 auto es=g.core;sort(es.begin(),es.end());if(adjacent_find(es.begin(),es.end())!=es.end())return false;
 for(auto[i,j]:es){if(i<0||j<0||i>=g.n||j>=g.n)return false;++bdeg[i];++cdeg[j];if(!edge(g.L[1][i],g.L[2][j]))return false;}
 if(any_of(bdeg.begin(),bdeg.end(),[&](int d){return d!=g.t;})||any_of(cdeg.begin(),cdeg.end(),[&](int d){return d!=g.t;}))return false;
 for(ll x:g.L[0])for(ll y:g.L[1])if(!edge(x,y))return false;for(ll x:g.L[2])for(ll y:g.L[3])if(!edge(x,y))return false;
 return count==q;
}
void output_general(const GeneralGraph&g){
 need(verify_general(g),"expanded graph failed exact verification");cout<<"{\"status\":\"VERIFIED\",\"m\":"<<g.m<<",\"k\":"<<g.k<<",\"n\":"<<g.n<<",\"t\":"<<g.t<<",\"q\":"<<ll(g.n)*(ll(g.m)+g.k+g.t)<<",\"clone_factor\":"<<g.a<<",\"base_parts\":[";
 for(size_t i=0;i<g.seed.parts.size();++i)cout<<(i?",":"")<<g.seed.parts[i];cout<<"],\"layers\":[";for(int z=0;z<4;++z){cout<<(z?",":"")<<'[';for(size_t i=0;i<g.L[z].size();++i)cout<<(i?",":"")<<g.L[z][i];cout<<']';}cout<<"],\"core_edges\":[";for(size_t i=0;i<g.core.size();++i)cout<<(i?",":"")<<'['<<g.core[i].first<<','<<g.core[i].second<<']';cout<<"]}\n";
}
void blowup_tests(){
 long long checks=0,negative=0;
 for(auto&c:CATALOG)if(c.mode==2)for(int a:{1,2,3,5,8})for(auto orders:{pair<int,int>{3,4},{4,3}}){Graph seed=construct(orders.first,orders.second,c.parts);need(verify_general(expand(seed,a)),"blowup check failed");++checks;}
 for(int a:{2,3,4,7}){need(verify_general(expand(prior_small(3,5,{3,3}),a)),"prior alpha blowup failed");++checks;}
 vector<vector<int>>groups={{2,3,5},{4,6},{2,2,2,4}};for(int a:{2,3,5})for(auto orders:{pair<int,int>{7,8},{8,7}}){need(verify_general(expand(mix(orders.first,orders.second,groups),a)),"mixed blowup failed");++checks;}
 GeneralGraph g=expand(construct(3,4,{2,2,2,3,3}),3);g.L[0][0]=g.L[1][0];need(!verify_general(g),"blowup collision accepted");++negative;
 g=expand(construct(3,4,{2,2,2,3,3}),3);g.core[0]=g.core[1];need(!verify_general(g),"duplicate expanded edge accepted");++negative;
 try{expand(construct(5,6,{2,2,3}),2);throw runtime_error("nonalpha seed accepted");}catch(const Unsupported&){++negative;}
 cout<<"{\"full_graphs_checked\":"<<checks<<",\"negative_tests_rejected\":"<<negative<<",\"failures\":0}\n";
}
int main(int argc,char**argv){try{
 if(argc==1||string(argv[1])=="--test"){blowup_tests();return 0;}
 if(string(argv[1])=="--construct"&&argc==6){output_general(expand(construct(stoi(argv[2]),stoi(argv[3]),parse(argv[4])),stoi(argv[5])));return 0;}
 if(string(argv[1])=="--mix"&&argc==6){vector<vector<int>>groups;string x;istringstream ss(argv[4]);while(getline(ss,x,';'))groups.push_back(parse(x));output_general(expand(mix(stoi(argv[2]),stoi(argv[3]),groups),stoi(argv[5])));return 0;}
 if(string(argv[1])=="--batch"){string line;while(getline(cin,line)){istringstream ss(line);int m,k,a;string p;ss>>m>>k>>p>>a;try{output_general(expand(construct(m,k,parse(p)),a));}catch(const Unsupported&){cout<<"{\"status\":\"UNSUPPORTED\"}\n";}}return 0;}
 throw runtime_error("usage: --test | --construct base_m base_k parts factor | --mix base_m base_k 'base1;base2;...' factor | --batch");
 }catch(const Unsupported&e){cout<<"{\"status\":\"UNSUPPORTED\",\"reason\":\""<<e.what()<<"\"}\n";return 0;}catch(const exception&e){cerr<<e.what()<<'\n';return 1;}}
