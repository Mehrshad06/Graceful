// Standalone independent checker: no solver headers and no completion tables.
// Checks actual matrix, core labels, graph6 coverage and all nine outer bases.
#include <algorithm>
#include <array>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>
using namespace std;using V=array<long long,3>;
vector<string>split(string s,char c){vector<string>r;istringstream in(s);string a;while(getline(in,a,c))r.push_back(a);return r;}
V counts(string s){V x{};for(char c:s){if(c<'0'||c>'2')throw runtime_error("label outside Z3");x[c-'0']++;}return x;}
bool balanced(V x){return *max_element(x.begin(),x.end())-*min_element(x.begin(),x.end())<=1;}
vector<string>decode(string s,int side,bool complement){if(!s.empty()&&s.back()=='\r')s.pop_back();int N=s.empty()?-1:(unsigned char)s[0]-63;if(N!=2*side||s.size()!=size_t(1+(N*(N-1)/2+5)/6))throw runtime_error("g6 size");vector<string>M(side,string(side,complement?'1':'0'));int bit=0;for(int col=1;col<N;col++)for(int row=0;row<col;row++,bit++){int value=(unsigned char)s[1+bit/6]-63;if(value<0||value>63)throw runtime_error("g6 char");if((value>>(5-bit%6))&1){if(row>=side||col<side)throw runtime_error("not bicolored in expected order");M[row][col-side]=complement?'0':'1';}}return M;}
V add(V a,V b){for(int i=0;i<3;i++)a[i]+=b[i];return a;}
V convolution(V a,V b){V x{};for(int i=0;i<3;i++)for(int j=0;j<3;j++)x[(i+j)%3]+=a[i]*b[j];return x;}
V rotate(V a,int shift){V b{};for(int i=0;i<3;i++)b[(i+shift)%3]=a[i];return b;}
struct Completion{V A,D;int b,c;};
vector<V>compositions(int n){vector<V>v;for(int a=0;a<=n;a++)for(int b=0;b<=n-a;b++)v.push_back({a,b,n-a-b});return v;}
vector<Completion>baseCompletions(int n,int t){int q=n/3,r=n%3;V b{q,q,q};if(r==1)b[0]++;if(r==2){b[1]++;b[2]++;}V core{n*t/3+n*t%3,n*t/3,n*t/3};vector<Completion>out;
 for(int m=1;m<=3;m++)for(int k=1;k<=3;k++){bool found=false;for(auto a:compositions(m)){for(auto d:compositions(k)){for(int sb=0;sb<3;sb++){for(int sc=0;sc<3;sc++){auto B=rotate(b,sb),C=rotate(b,sc);auto Vv=add(add(a,B),add(C,d));auto Ee=add(add(convolution(a,B),rotate(core,(sb+sc)%3)),convolution(C,d));if(balanced(Vv)&&balanced(Ee)){out.push_back({a,d,sb,sc});found=true;break;}}if(found)break;}if(found)break;}if(found)break;}if(!found)throw runtime_error("no independent completion for outer base");}
 return out;
}
int main(int argc,char**argv){try{
 if(argc!=3&&argc!=5)throw runtime_error("verify_witnesses witnesses.tsv summary.json [source_file mode(0=g6,1=complement_g6,2=matrix)]");
 ifstream in(argv[1]),g6;int mode=0;if(argc==5){g6.open(argv[3]);mode=stoi(argv[4]);if(mode<0||mode>2||!g6)throw runtime_error("cannot read input or invalid mode");}if(!in)throw runtime_error("cannot read witness");
 string line,gline;getline(in,line);long long rows=0,bases=0;int lastn=0,lastt=0;vector<Completion>complete;
 while(getline(in,line)){if(!line.empty()&&line.back()=='\r')line.pop_back();if(line.empty())continue;auto f=split(line,'\t');if(f.size()!=8)throw runtime_error("wrong columns");int n=stoi(f[0]),t=stoi(f[1]);if(n<1||t<1||t>n||stoll(f[2])!=rows+1)throw runtime_error("metadata/order");auto M=split(f[3],'/');if(M.size()!=size_t(n)||f[4].size()!=size_t(n)||f[5].size()!=size_t(n))throw runtime_error("matrix/labels size");
  if(argc==5){if(!getline(g6,gline))throw runtime_error("missing input graph");vector<string>expected;if(mode==2){istringstream s(gline);string r;while(s>>r)expected.push_back(r);}else expected=decode(gline,n,mode==1);if(M!=expected)throw runtime_error("incorrect ordered input coverage");}
  auto B=counts(f[4]),C=counts(f[5]);V E{};vector<int>col(n);for(int i=0;i<n;i++){if(M[i].size()!=size_t(n))throw runtime_error("matrix row size");int deg=0;for(int j=0;j<n;j++){if(M[i][j]!='0'&&M[i][j]!='1')throw runtime_error("matrix binary");if(M[i][j]=='1'){deg++;col[j]++;E[(f[4][i]+f[5][j]-2*'0')%3]++;}}if(deg!=t)throw runtime_error("row degree");}for(int d:col)if(d!=t)throw runtime_error("column degree");
  V target{1LL*n*t/3+n*t%3,1LL*n*t/3,1LL*n*t/3};int q=n/3,r=n%3;V canon{q,q,q};if(r==1)canon[0]++;if(r==2){canon[1]++;canon[2]++;}auto declared=split(f[6],',');if(declared.size()!=3)throw runtime_error("count columns");V recorded{stoll(declared[0]),stoll(declared[1]),stoll(declared[2])};if(B!=canon||C!=canon||E!=target||E!=recorded)throw runtime_error("core count/criterion mismatch");
  if(n!=lastn||t!=lastt){complete=baseCompletions(n,t);lastn=n;lastt=t;}
  for(auto p:complete){V vv=add(p.A,p.D),ee{};for(char b:f[4])vv[(b-'0'+p.b)%3]++;for(char c:f[5])vv[(c-'0'+p.c)%3]++;
   for(int i=0;i<n;i++)for(int j=0;j<n;j++)if(M[i][j]=='1')ee[(f[4][i]+f[5][j]-2*'0'+p.b+p.c)%3]++;
   for(int label=0;label<3;label++){for(long long a=0;a<p.A[label];a++)for(char b:f[4])ee[(label+b-'0'+p.b)%3]++;for(long long d=0;d<p.D[label];d++)for(char c:f[5])ee[(label+c-'0'+p.c)%3]++;}
   if(!balanced(vv)||!balanced(ee))throw runtime_error("direct outer-base check failed");bases++;
  }rows++;
 }
 if(argc==5&&getline(g6,gline))throw runtime_error("extra uncovered input graph");
 ofstream out(argv[2]);out<<"{\"status\":\"PASS\",\"core_witnesses\":"<<rows<<",\"independent_outer_base_walks\":"<<bases<<",\"ordered_g6_coverage_checked\":"<<(argc==5?"true":"false")<<"}\n";
 cout<<"PASS core_witnesses="<<rows<<" independent_outer_base_walks="<<bases<<" ordered_g6_coverage="<<(argc==5)<<'\n';return 0;
}catch(exception&e){cerr<<e.what()<<'\n';return 2;}}
