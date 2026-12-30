#include <algorithm>
#include <bit>
#include <cstdint>
#include <iostream>
#include <limits>
#include <vector>
using namespace std;

int n,t,p,r,target,current_phi,best_phi;
vector<uint32_t> rows;
vector<vector<int>> columns;
vector<int> counts;
uint64_t minima,bad_minima,leaves;
uint32_t best_T,first_bad;
vector<uint32_t> bad_sets;

bool reachable(const vector<int>& values) {
    // At n<=24 the target is at most 144; three words suffice for exact sums.
    const int words=5;
    uint64_t dp[25][words]{};
    dp[0][0]=1;
    int used=0;
    for(int value:values) {
        ++used;
        for(int size=min(p,used);size>=1;--size) {
            for(int j=words-1;j>=0;--j) {
                uint64_t added=dp[size-1][j]<<value;
                if(value && j>0) added|=dp[size-1][j-1]>>(64-value);
                dp[size][j]|=added;
            }
        }
    }
    return (dp[p][target/64]>>(target%64))&1;
}
void leaf(uint32_t chosen) {
    ++leaves;
    if(current_phi>best_phi) return;
    if(current_phi<best_phi) {
        best_phi=current_phi; minima=bad_minima=0;bad_sets.clear();best_T=chosen;
    }
    ++minima;
    if(!reachable(counts)) {
        if(!bad_minima) first_bad=chosen;
        ++bad_minima;
        bad_sets.push_back(chosen);
    }
}
void enumerate(int start,int remaining,uint32_t chosen) {
    if(!remaining) {leaf(chosen);return;}
    for(int j=start;j<=n-remaining;++j) {
        for(int b:columns[j]) {current_phi+=2*counts[b]+1;++counts[b];}
        enumerate(j+1,remaining-1,chosen|(1u<<j));
        for(int b:columns[j]) {--counts[b];current_phi-=2*counts[b]+1;}
    }
}
int main() {
    ios::sync_with_stdio(false);
    int id;
    cout<<"id,n,t,p,r,target,min_phi,minimizers,bad_minimizers,unrepaired_any,unrepaired_level,first_T,first_bad,leaves\n";
    while(cin>>id>>n>>t>>p>>r>>target) {
        if(n>24 || target>=320 || p>24) return 2;
        rows.resize(n);columns.assign(n,{});counts.assign(n,0);
        for(int i=0;i<n;++i) {
            cin>>rows[i];
            if(popcount(rows[i])!=t) return 3;
            for(int j=0;j<n;++j) if(rows[i]>>j&1) columns[j].push_back(i);
        }
        for(auto& col:columns) if((int)col.size()!=t) return 4;
        best_phi=numeric_limits<int>::max();current_phi=0;
        minima=bad_minima=leaves=0;first_bad=0;bad_sets.clear();
        enumerate(0,r,0);
        int unrepaired_any=0,unrepaired_level=0;
        for(uint32_t chosen:bad_sets) {
            bool any=false,level=false;
            vector<int> trial(n);
            for(int c=0;c<n;++c) if(chosen>>c&1)
                for(int d=0;d<n;++d) if(!(chosen>>d&1)) {
                    uint32_t other=chosen^(1u<<c)^(1u<<d);
                    int phi=0;
                    for(int i=0;i<n;++i) {trial[i]=popcount(rows[i]&other);phi+=trial[i]*trial[i];}
                    if(reachable(trial)) {any=true; if(phi==best_phi) level=true;}
                }
            unrepaired_any+=!any;unrepaired_level+=!level;
        }
        cout<<id<<','<<n<<','<<t<<','<<p<<','<<r<<','<<target<<','<<best_phi<<','<<minima<<','
            <<bad_minima<<','<<unrepaired_any<<','<<unrepaired_level<<','<<best_T<<','<<first_bad<<','<<leaves<<endl;
    }
}
