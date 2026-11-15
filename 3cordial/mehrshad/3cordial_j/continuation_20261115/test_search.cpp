#include "search_core.hpp"
using namespace std;
int main(){try{
    int checked=0;unsigned long long total=0;
    // Exhaust all labeled regular binary matrices through n=4, all positive degrees.
    for(int n=1;n<=4;n++)for(unsigned mask=0;mask<(1u<<(n*n));mask++){
        sf::Graph g{n,0,vector<string>(n,string(n,'0'))};vector<int>col(n);bool regular=true;
        for(int i=0;i<n;i++){int degree=0;for(int j=0;j<n;j++)if(mask&(1u<<(i*n+j))){g.rows[i][j]='1';degree++;col[j]++;}if(i==0)g.t=degree;else if(degree!=g.t)regular=false;}
        for(int c:col)if(c!=g.t)regular=false;if(!regular||!g.t)continue;
        auto old=pk::find(g);auto got=nextsum::search(g,10000000);
        if(old.ok!=got.witness.ok||(!got.witness.ok&&!got.exhausted))throw runtime_error("brute-force cross-check mismatch");
        if(got.witness.ok)for(int m=1;m<=3;m++)for(int k=1;k<=3;k++){auto L=pk::complete(g,got.witness,m,k);if(!sf::verify(g,m,k,L))throw runtime_error("completion failed");}
        checked++;total+=got.nodes;
    }
    auto g=sf::complete(4,false);auto zero=nextsum::search(g,0),one=nextsum::search(g,1);
    if(zero.exhausted||zero.witness.ok||one.exhausted||one.witness.ok)throw runtime_error("budget incorrectly reported exhaustion");
    cout<<"all labeled regular matrices n<=4="<<checked<<" old/new criterion agreement PASS; completion PASS; budget UNKNOWN PASS; nodes="<<total<<'\n';
    return 0;
}catch(exception&e){cerr<<e.what()<<'\n';return 2;}}
