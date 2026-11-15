#include "search_core.hpp"
#include <random>
using namespace std;
int main(int argc,char**argv){try{if(argc!=3)throw runtime_error("generate_samples output.txt seed");ofstream out(argv[1]);if(!out)throw runtime_error("cannot write samples");mt19937_64 rng(stoull(argv[2]));int count=0;
    for(int n=10;n<=18;n++)for(int t=3;t<=n-3;t++)for(int sample=0;sample<2;sample++){
        sf::Graph g{n,t,vector<string>(n,string(n,'0'))};for(int i=0;i<n;i++)for(int d=0;d<t;d++)g.rows[i][(i+d)%n]='1';
        for(int trial=0;trial<50*n*n;trial++){int a=rng()%n,b=rng()%n,c=rng()%n,d=rng()%n;if(a==b||c==d)continue;if(g.rows[a][c]=='1'&&g.rows[b][d]=='1'&&g.rows[a][d]=='0'&&g.rows[b][c]=='0'){g.rows[a][c]=g.rows[b][d]='0';g.rows[a][d]=g.rows[b][c]='1';}}
        for(int i=0;i<n;i++)out<<g.rows[i]<<(i+1==n?'\n':' ');count++;
    }cout<<"regular labeled samples="<<count<<" n=10..18, t=3..n-3, two per pair, seed="<<argv[2]<<" (not exhaustive, not uniform)\n";
    return 0;}catch(exception&e){cerr<<e.what()<<'\n';return 2;}}
