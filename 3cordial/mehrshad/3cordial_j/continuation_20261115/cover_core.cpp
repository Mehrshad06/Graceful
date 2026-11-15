#include "search_core.hpp"
#include <random>
using namespace std;
vector<string> split(string s,char d){vector<string>x;istringstream in(s);string a;while(getline(in,a,d))x.push_back(a);return x;}
int main(int argc,char**argv){try{
    if(argc!=6&&argc!=7)throw runtime_error("cover_core base_certificates.tsv row sheets seed output.tsv [fiber_degree=1]");
    int row=stoi(argv[2]),sheets=stoi(argv[3]);if(row<1||sheets<1)throw runtime_error("positive row/sheets required");
    int degree=argc==7?stoi(argv[6]):1;if(degree<1||degree>sheets)throw runtime_error("fiber_degree must be 1..sheets");
    ifstream in(argv[1]);if(!in)throw runtime_error("cannot read base certificates");string line;getline(in,line);for(int i=0;i<row;i++)if(!getline(in,line))throw runtime_error("row missing");
    auto f=split(line,'\t');if(f.size()!=12)throw runtime_error("bad certificate columns");
    string mat=f[5];replace(mat.begin(),mat.end(),'/',' ');auto base=sf::parse(mat);
    if(base.n%3||base.n!=stoi(f[0])||base.t!=stoi(f[1])||1LL*base.n*sheets>2000)throw runtime_error("base n must be divisible by 3, final n<=2000 and metadata valid");
    pk::Witness w;w.ok=true;for(char c:f[7])w.B.push_back(c-'0');for(char c:f[8])w.C.push_back(c-'0');
    if(!pk::check(base,w))throw runtime_error("base witness invalid");
    int n=base.n*sheets;sf::Graph g{n,base.t*degree,vector<string>(n,string(n,'0'))};pk::Witness v;v.ok=true;
    for(int b:w.B)for(int i=0;i<sheets;i++)v.B.push_back(b);
    for(int c:w.C)for(int i=0;i<sheets;i++)v.C.push_back(c);
    mt19937_64 rng(stoull(argv[4]));vector<int>p(sheets),q(sheets);
    for(int i=0;i<base.n;i++)for(int j=0;j<base.n;j++)if(base.rows[i][j]=='1'){
        iota(p.begin(),p.end(),0);iota(q.begin(),q.end(),0);shuffle(p.begin(),p.end(),rng);shuffle(q.begin(),q.end(),rng);
        for(int a=0;a<sheets;a++)for(int d=0;d<degree;d++)g.rows[i*sheets+p[a]][j*sheets+q[(a+d)%sheets]]='1';
    }
    // Check regularity from the constructed matrix before using the witness.
    string flat;for(auto&r:g.rows)flat+=r+' ';g=sf::parse(flat);
    if(!pk::check(g,v))throw runtime_error("lifted witness failed");
    ofstream out(argv[5]);if(!out)throw runtime_error("cannot write output");out<<"n\tt\tclass\tm\tk\tcore_rows\tA\tB\tC\tD\tV\tE\n";
    auto emit=[&](const sf::Graph& h,int id){for(int m=1;m<=3;m++)for(int k=1;k<=3;k++)sf::record(out,h,id,m,k,pk::complete(h,v,m,k));sf::record(out,h,id,37,52,pk::complete(h,v,37,52));};
    emit(g,1);
    if(g.t<n){auto dual=g;dual.t=n-g.t;for(auto&r:dual.rows)for(char&c:r)c=c=='1'?'0':'1';if(!pk::check(dual,v))throw runtime_error("complement witness failed");emit(dual,2);}
    cout<<"REGULAR_FIBER_CONSTRUCTION n="<<n<<" t="<<g.t<<" sheets="<<sheets<<" fiber_degree="<<degree<<" seed="<<argv[4]<<" core and complement certificates PASS\n";return 0;
}catch(exception&e){cerr<<e.what()<<'\n';return 2;}}
