// Complete regular bipartite enumeration by column-stabilizer augmentation.
// Existing iso checker is reused; each merge has an explicit row/column bijection.
#include "../reference_core.hpp"
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
using namespace std;
core::Inv strongInv(const vector<uint32_t>& rows,int n){
    auto pack=[&](const vector<uint32_t>& rr){auto profiles=core::rowProf(rr,n);sort(profiles.begin(),profiles.end());vector<uint8_t> out;for(auto&p:profiles)for(int v:p)out.push_back(v);return out;};
    vector<uint32_t>cols(n);for(int i=0;i<n;i++)for(int j=0;j<n;j++)if((rows[i]>>j)&1u)cols[j]|=1u<<i;
    return {pack(rows),pack(cols)};
}
struct Group{vector<int>cols;int degree;};
vector<core::Graph> generate(int n,int t,long long&leaves){if(t>n/2){auto base=generate(n,n-t,leaves);uint32_t all=(1u<<n)-1;for(auto&g:base){g.t=t;for(auto&r:g.rows)r^=all;}return base;}
 vector<core::Graph>out;unordered_map<core::Inv,vector<int>,core::InvH>buckets;vector<uint32_t>rows;
 auto lex=[&](uint32_t row){uint32_t key=0;for(int i=0;i<n;i++)key=(key<<1)|((row>>i)&1u);return key;};
 auto rec=[&](auto&&self,vector<Group>groups,uint32_t previous)->void{int depth=rows.size(),remaining=n-depth;if(!remaining){for(auto&g:groups)if(g.degree!=t)return;leaves++;core::Graph cand{n,t,rows};auto key=strongInv(rows,n);auto&ids=buckets[key];for(int id:ids)if(core::isoSP(cand,out[id]))return;ids.push_back(out.size());out.push_back(move(cand));return;}
  for(auto&g:groups)if(g.degree>t||g.degree+remaining<t)return;
  auto choose=[&](auto&&next,int gi,int left,uint32_t mask,vector<Group>ng)->void{if(gi==(int)groups.size()){if(left)return;auto key=lex(mask);if(key>previous)return;rows.push_back(mask);self(self,move(ng),key);rows.pop_back();return;}auto g=groups[gi];int sz=g.cols.size(),remAfter=remaining-1;int lo=0,hi=min(sz,left);if(g.degree==t)hi=0;if(g.degree+remAfter<t)lo=sz;if(g.degree+1+remAfter<t)return;for(int take=lo;take<=hi;take++){vector<Group>updated=ng;uint32_t row=mask;if(take){Group one{{},g.degree+1};for(int i=0;i<take;i++){one.cols.push_back(g.cols[i]);row|=1u<<g.cols[i];}updated.push_back(move(one));}if(take<sz){Group zero{{},g.degree};for(int i=take;i<sz;i++)zero.cols.push_back(g.cols[i]);updated.push_back(move(zero));}next(next,gi+1,left-take,row,move(updated));}};
  choose(choose,0,t,0,{});
 };Group start{{},0};for(int j=0;j<n;j++)start.cols.push_back(j);rec(rec,{start},(1u<<n)-1);return out;}
core::Graph parse(string s,int n,int t){istringstream in(s);core::Graph g{n,t,{}};string r;while(in>>r){uint32_t b=0;for(int j=0;j<n;j++)if(r[j]=='1')b|=1u<<j;g.rows.push_back(b);}if((int)g.rows.size()!=n)throw runtime_error("bad reference row count");return g;}
int main(int argc,char**argv){try{if(argc<5||argc>6)throw runtime_error("enumerate_refined n t output_file reference_file_optional_keyword");int n=stoi(argv[1]),t=stoi(argv[2]);if(n<1||n>12||t<1||t>n)throw runtime_error("n 1..12, t 1..n");long long leaves=0;auto gs=generate(n,t,leaves);ofstream out(argv[3]);if(!out)throw runtime_error("cannot write output");for(auto&g:gs){for(int i=0;i<n;i++){for(int j=0;j<n;j++)out<<((g.rows[i]>>j)&1u);out<<(i+1==n?'\n':' ');}}
 if(string(argv[4])!="-"){ifstream ref(argv[4]);if(!ref)throw runtime_error("cannot read reference");string line;int found=0;while(getline(ref,line)){if(line.empty())continue;auto old=parse(line,n,t);bool match=false;for(auto&g:gs)if(core::isoSP(old,g)){match=true;break;}if(!match)throw runtime_error("reference class missing");found++;}if(found!=(int)gs.size())throw runtime_error("different class counts");cout<<"reference isomorphism coverage PASS ";}
 cout<<"n="<<n<<" t="<<t<<" leaves="<<leaves<<" classes="<<gs.size()<<endl;return 0;}catch(exception&e){cerr<<e.what()<<'\n';return 2;}}

