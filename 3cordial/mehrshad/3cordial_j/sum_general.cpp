// Additive labels only. All successes have explicit graph witnesses.
// Failure of the balanced B,C construction is UNKNOWN, never a nonexistence claim.
#include <algorithm>
#include <array>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>
using namespace std;using I=long long;using V=array<I,3>;
struct Graph{int n=0,t=0;vector<string> rows;};
struct Witness{vector<int>A,B,C,D;V v{},e{};};
bool balanced(V z){return *max_element(z.begin(),z.end())-*min_element(z.begin(),z.end())<=1;}
V count(const vector<int>& z){V c{};for(int x:z){if(x<0||x>2)throw runtime_error("bad label");c[x]++;}return c;}
V conv(V a,V b){V z{};for(int i=0;i<3;i++)for(int j=0;j<3;j++)z[(i+j)%3]+=a[i]*b[j];return z;}
vector<V> comps(int m){vector<V> out;for(int a=0;a<=m;a++)for(int b=0;b<=m-a;b++)out.push_back({a,b,m-a-b});return out;}
vector<V> targets(int m){vector<V> out;for(auto a:comps(m))if(balanced(a))out.push_back(a);return out;}
vector<int> layer(V a){vector<int> out;for(int i=0;i<3;i++)out.insert(out.end(),a[i],i);return out;}
vector<vector<int>> colors(int n){vector<vector<int>> out;for(auto a:targets(n)){auto l=layer(a);do{out.push_back(l);}while(next_permutation(l.begin(),l.end()));}return out;}
Graph graph(string line){istringstream in(line);Graph g;string s;while(in>>s)g.rows.push_back(s);g.n=g.rows.size();if(g.n<1||g.n>10)throw runtime_error("core size must be 1..10 for this constructor");g.t=std::count(g.rows[0].begin(),g.rows[0].end(),'1');vector<int> col(g.n);for(auto r:g.rows){if((int)r.size()!=g.n)throw runtime_error("non-square matrix");int deg=0;for(int j=0;j<g.n;j++){if(r[j]!='0'&&r[j]!='1')throw runtime_error("non-binary matrix");if(r[j]=='1'){deg++;col[j]++;}}if(deg!=g.t)throw runtime_error("not regular");}for(int x:col)if(x!=g.t)throw runtime_error("not regular columns");if(!g.t)throw runtime_error("isolated core");return g;}
bool verify(const Graph& g,Witness& w){if(w.B.size()!=size_t(g.n)||w.C.size()!=size_t(g.n))return false;w.v={};w.e={};for(auto*p:{&w.A,&w.B,&w.C,&w.D})for(int x:*p){if(x<0||x>2)return false;w.v[x]++;}for(int x:w.A)for(int y:w.B)w.e[(x+y)%3]++;for(int i=0;i<g.n;i++)for(int j=0;j<g.n;j++)if(g.rows[i][j]=='1')w.e[(w.B[i]+w.C[j])%3]++;for(int x:w.C)for(int y:w.D)w.e[(x+y)%3]++;return balanced(w.v)&&balanced(w.e);}
// Only nine base sizes, searched simultaneously. No artificial candidate cutoffs.
array<Witness,9> bases(const Graph& g){array<Witness,9> out;array<bool,9> done{};int left=9;auto labels=colors(g.n);for(auto B:labels){auto b=count(B);for(auto C:labels){auto c=count(C);V h{};for(int i=0;i<g.n;i++)for(int j=0;j<g.n;j++)if(g.rows[i][j]=='1')h[(B[i]+C[j])%3]++;for(int m=1;m<=3;m++)for(int k=1;k<=3;k++){int id=3*(m-1)+k-1;if(done[id])continue;bool found=false;for(auto a:comps(m)){for(auto v:targets(m+2*g.n+k)){V d;bool ok=true;for(int i=0;i<3;i++){d[i]=v[i]-a[i]-b[i]-c[i];if(d[i]<0)ok=false;}if(!ok)continue;auto ab=conv(a,b),cd=conv(c,d);V e;for(int i=0;i<3;i++)e[i]=ab[i]+cd[i]+h[i];if(!balanced(e))continue;Witness w{layer(a),B,C,layer(d)};if(!verify(g,w))throw runtime_error("direct verifier rejected");out[id]=w;done[id]=true;left--;found=true;break;}if(found)break;}}if(!left)return out;}}return out;}
string str(const vector<int>& a){string s;for(int x:a)s+=char('0'+x);return s;}
void record(ostream& o,const Graph&g,int id,int m,int k,Witness w){o<<g.n<<'\t'<<g.t<<'\t'<<id<<'\t'<<m<<'\t'<<k<<'\t';for(int i=0;i<g.n;i++)o<<g.rows[i]<<(i+1==g.n?'\t':'/');if(w.A.empty()){o<<"UNKNOWN\n";return;}if(!verify(g,w))throw runtime_error("invalid certificate");o<<str(w.A)<<'\t'<<str(w.B)<<'\t'<<str(w.C)<<'\t'<<str(w.D)<<'\t';for(int i=0;i<3;i++)o<<w.v[i]<<(i==2?'\t':',');for(int i=0;i<3;i++)o<<w.e[i]<<(i==2?'\n':',');}
int integer(const char*s,int hi){size_t e=0;int x=stoi(s,&e);if(s[e]||x<1||x>hi)throw runtime_error("bad positive integer");return x;}
int main(int argc,char**argv){try{string mode=argc>1?argv[1]:"";if(mode=="--batch"&&argc==5){int hi=integer(argv[3],10);ofstream o(argv[4]);if(!o)throw runtime_error("cannot write output");o<<"n\tt\tclass\tm\tk\tcore_rows\tA\tB\tC\tD\tV\tE\n";I graphs=0,good=0,unknown=0,missing=0;for(int n=2;n<=hi;n++)for(int t=1;t<=n;t++){auto path=filesystem::path(argv[2])/("g_n"+to_string(n)+"_t"+to_string(t)+".txt");ifstream in(path);if(!in){missing++;continue;}string line;int id=0;while(getline(in,line)){if(line.empty())continue;auto g=graph(line);if(g.n!=n||g.t!=t)throw runtime_error("file metadata mismatch");id++;graphs++;auto w=bases(g);for(int m=1;m<=3;m++)for(int k=1;k<=3;k++){auto z=w[3*(m-1)+k-1];if(z.A.empty())unknown++;else good++;record(o,g,id,m,k,z);}}cout<<"n="<<n<<" t="<<t<<" cores="<<id<<" running="<<graphs<<" unknown="<<unknown<<'\n';}cout<<"SUM_MOD_3 base certificates="<<good<<" UNKNOWN="<<unknown<<" cores="<<graphs<<" missing_files="<<missing<<'\n';return unknown||missing?1:0;}
if(mode=="--show"&&argc==6){ifstream in(argv[2]);if(!in)throw runtime_error("cannot read graph file");int id=integer(argv[3],1000000),m=integer(argv[4],10000),k=integer(argv[5],10000);string line;for(int i=0;i<id;i++)if(!getline(in,line))throw runtime_error("class not found");auto g=graph(line);int mb=(m-1)%3+1,kb=(k-1)%3+1;auto w=bases(g)[3*(mb-1)+kb-1];if(w.A.empty()){cout<<"UNKNOWN: balanced-core construction failed; no impossibility proved\n";return 1;}for(int i=0;i<3;i++){w.A.insert(w.A.end(),(m-mb)/3,i);w.D.insert(w.D.end(),(k-kb)/3,i);}record(cout,g,id,m,k,w);cout<<"YES independently verified; outer lift from base "<<mb<<','<<kb<<'\n';return 0;}
cerr<<"sum_general --batch graph_dir nmax certificates.tsv\n sum_general --show graph_file class m k\n";return 2;}catch(exception&e){cerr<<e.what()<<'\n';return 2;}}
