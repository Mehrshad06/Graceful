// Additive Z_3 only. Successful core witnesses prove all outer sizes by the
// concentrated-remainder completion theorem. Failure is never a negative graph.
#include "continuation_20261115/search_core.hpp"
#include <chrono>
using namespace std;
sf::Graph decode(string s,int side){
 if(!s.empty()&&s.back()=='\r')s.pop_back();
 if(s.empty()||s[0]=='>'||s[0]=='~')throw runtime_error("expected short graph6, no header");
 int N=(unsigned char)s[0]-63;
 if(N!=2*side||s.size()!=size_t(1+(N*(N-1)/2+5)/6))throw runtime_error("graph6 size");
 sf::Graph g{side,0,vector<string>(side,string(side,'0'))};int bit=0;
 for(int j=1;j<N;j++)for(int i=0;i<j;i++,bit++){
  int c=(unsigned char)s[1+bit/6]-63;if(c<0||c>63)throw runtime_error("graph6 character");
  if((c>>(5-bit%6))&1){if(i>=side||j<side)throw runtime_error("genbg bipartition not preserved");g.rows[i][j-side]='1';}
 }
 string rows;for(auto&r:g.rows)rows+=r+' ';return sf::parse(rows);
}
void record(ostream&out,const sf::Graph&g,const pk::Witness&w,long long id,unsigned long long nodes){
 if(!pk::check(g,w))throw runtime_error("invalid core witness");
 out<<g.n<<'\t'<<g.t<<'\t'<<id<<'\t';
 for(int i=0;i<g.n;i++)out<<g.rows[i]<<(i+1==g.n?'\t':'/');
 out<<sf::labelString(w.B)<<'\t'<<sf::labelString(w.C)<<'\t';sf::printV(out,pk::edgeTarget(g));out<<'\t'<<nodes<<'\n';
}
int main(int argc,char**argv){try{
 if(argc!=6&&argc!=7)throw runtime_error("certify_g6 input.g6 side witnesses.tsv nodes_per_core summary.json [complement.tsv]");
 ifstream in(argv[1]);ofstream out(argv[3]);if(!in||!out)throw runtime_error("I/O error");
 int side=stoi(argv[2]);auto limit=stoull(argv[4]);if(side<0||side>31||!limit)throw runtime_error("invalid side/budget (0 means matrix lines)");
 string header="n\tt\tclass\tcore_rows\tB\tC\tcore_counts\tnodes\n";out<<header;ofstream comp;
 if(argc==7){comp.open(argv[6]);if(!comp)throw runtime_error("complement output");comp<<header;}
 auto begin=chrono::steady_clock::now();long long count=0,yes=0,unknown=0,absent=0,dualAttempts=0;unsigned long long nodes=0,maxNodes=0;string line;
 while(getline(in,line)){if(line.empty())continue;auto g=side?decode(line,side):sf::parse(line);auto result=nextsum::search(g,limit);
  // For remainder 0 or 1, a canonical concentrated witness of the complement
  // is also a canonical concentrated witness of G (complete-pair counts).
  if(!result.witness.ok&&(g.n*g.t)%3!=2&&g.t<g.n){auto h=g;h.t=g.n-g.t;for(auto&r:h.rows)for(char&c:r)c=c=='0'?'1':'0';auto dual=nextsum::search(h,limit);dualAttempts++;result.nodes+=dual.nodes;if(dual.witness.ok){result.witness=dual.witness;if(!pk::check(g,result.witness))throw runtime_error("dual conversion failed");}}
  ++count;nodes+=result.nodes;maxNodes=max(maxNodes,result.nodes);
  if(result.witness.ok){++yes;record(out,g,result.witness,count,result.nodes);
   if(comp.is_open()){auto h=g;h.t=g.n-g.t;for(auto&r:h.rows)for(char&c:r)c=c=='0'?'1':'0';record(comp,h,result.witness,count,result.nodes);}
  }else{if(result.exhausted)++absent;else ++unknown;cerr<<"core="<<count<<' '<<(result.exhausted?"CRITERION_ABSENT":"UNKNOWN")<<" nodes="<<result.nodes<<'\n';}
  if(count%10000==0)cerr<<"processed="<<count<<" witnessed="<<yes<<" unresolved="<<unknown+absent<<'\n';
 }
 double seconds=chrono::duration<double>(chrono::steady_clock::now()-begin).count();
 ofstream summary(argv[5]);summary<<"{\n\"cores\":"<<count<<",\"witnessed\":"<<yes<<",\"unknown\":"<<unknown<<",\"criterion_absent\":"<<absent<<",\"dual_attempts\":"<<dualAttempts<<",\"nodes\":"<<nodes<<",\"max_nodes_per_core\":"<<maxNodes<<",\"seconds\":"<<seconds<<"\n}\n";
 cout<<"cores="<<count<<" witnessed="<<yes<<" UNKNOWN="<<unknown<<" CRITERION_ABSENT="<<absent<<" nodes="<<nodes<<" max_nodes="<<maxNodes<<" seconds="<<seconds<<'\n';
 return unknown||absent?1:0;
}catch(exception&e){cerr<<e.what()<<'\n';return 2;}}
