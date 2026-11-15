#include "search_core.hpp"
using namespace std;
int main(int argc,char**argv){try{
    if(argc!=5)throw runtime_error("search_core graphfile output.tsv nodes_per_core max_graphs(0=all)");
    auto budget=stoull(argv[3]);int maximum=stoi(argv[4]);if(!budget||maximum<0)throw runtime_error("invalid budget or maximum");
    ifstream in(argv[1]);if(!in)throw runtime_error("cannot open graphfile");
    ofstream out(argv[2]);if(!out)throw runtime_error("cannot open output");
    out<<"n\tt\tclass\tm\tk\tcore_rows\tA\tB\tC\tD\tV\tE\n";
    string line;int id=0,yes=0,unknown=0,absent=0;unsigned long long nodes=0;
    while((!maximum||id<maximum)&&getline(in,line)){if(line.empty())continue;++id;auto g=sf::parse(line);auto r=nextsum::search(g,budget);nodes+=r.nodes;
        if(r.witness.ok){++yes;for(int m=1;m<=3;m++)for(int k=1;k<=3;k++)sf::record(out,g,id,m,k,pk::complete(g,r.witness,m,k));}
        else {if(r.exhausted)++absent;else ++unknown;cerr<<"class="<<id<<" n="<<g.n<<" t="<<g.t<<' '<<(r.exhausted?"CRITERION_ABSENT":"UNKNOWN")<<" nodes="<<r.nodes<<'\n';}
    }
    cout<<"cores="<<id<<" witnessed="<<yes<<" UNKNOWN="<<unknown<<" CRITERION_ABSENT="<<absent<<" nodes="<<nodes<<'\n';
    return unknown||absent?1:0;
}catch(exception&e){cerr<<e.what()<<'\n';return 2;}}
