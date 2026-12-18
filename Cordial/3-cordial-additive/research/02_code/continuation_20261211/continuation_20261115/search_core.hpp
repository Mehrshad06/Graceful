#pragma once
#include "../sum_core_package.hpp"
#include <limits>
// Exact concentrated-remainder search, bounded by visited search nodes.
// A budget exhaustion is UNKNOWN; an exhausted search disproves ONLY this criterion.
namespace nextsum {
struct Result { pk::Witness witness; unsigned long long nodes=0; bool exhausted=false; };
inline Result search(const sf::Graph& g, unsigned long long limit) {
    if(g.n<1 || g.n>120) throw std::runtime_error("search n must be 1..120");
    Result out; auto B=sf::layer(sb::canonical(g.n));
    const auto target=pk::edgeTarget(g);
    bool stopped=false;
    auto tick=[&](){ if(out.nodes>=limit){stopped=true;return false;} ++out.nodes;return true;};
    do {
        if(!tick())break;
        std::vector<std::array<int,3>> nb(g.n);
        for(int i=0;i<g.n;i++)for(int j=0;j<g.n;j++)if(g.rows[i][j]=='1')nb[j][B[i]]++;
        std::vector<int> order(g.n);std::iota(order.begin(),order.end(),0);
        std::stable_sort(order.begin(),order.end(),[&](int a,int b){
            return *std::max_element(nb[a].begin(),nb[a].end())-*std::min_element(nb[a].begin(),nb[a].end())>
                   *std::max_element(nb[b].begin(),nb[b].end())-*std::min_element(nb[b].begin(),nb[b].end());});
        std::vector<int> lo(g.n+1),hi(g.n+1),C(g.n);
        for(int d=g.n-1;d>=0;d--){auto x=nb[order[d]];lo[d]=lo[d+1]+*std::min_element(x.begin(),x.end());hi[d]=hi[d+1]+*std::max_element(x.begin(),x.end());}
        auto cap=sb::canonical(g.n);sf::V e{};
        auto dfs=[&](auto&&self,int d)->bool {
            if(!tick())return false;
            for(int r=0;r<3;r++)if(e[r]+lo[d]>target[r]||e[r]+hi[d]<target[r])return false;
            if(d==g.n)return e==target;
            int j=order[d];std::array<int,3> colors{0,1,2};
            auto score=[&](int c){long long z=0;for(int r=0;r<3;r++){long long delta=target[r]-e[r]-nb[j][(r-c+3)%3];z+=delta*delta;}return z;};
            std::stable_sort(colors.begin(),colors.end(),[&](int a,int b){return score(a)<score(b);});
            for(int c:colors)if(cap[c]){
                cap[c]--;C[j]=c;for(int r=0;r<3;r++)e[r]+=nb[j][(r-c+3)%3];
                if(self(self,d+1))return true;
                for(int r=0;r<3;r++)e[r]-=nb[j][(r-c+3)%3];
                cap[c]++;
                if(stopped)return false;
            }
            return false;
        };
        if(dfs(dfs,0)){out.witness={B,C,true};if(!pk::check(g,out.witness))throw std::runtime_error("search witness check failed");return out;}
        if(stopped)break;
    }while(std::next_permutation(B.begin(),B.end()));
    out.exhausted=!stopped;return out;
}
}
