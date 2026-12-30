#include <bit>
#include <iostream>
#include <vector>
using namespace std;

long long count_graphs, failures;
vector<int> rows, totals, options;
int n, t;
bool no_gap(int mask) {
    int support=0;
    for (int row: rows) support |= 1 << popcount((unsigned)(row & mask));
    support >>= countr_zero((unsigned)support);
    return (support & (support+1)) == 0;
}
void check() {
    ++count_graphs;
    for (int r: {n/2, n/2-1}) {
        if(r<0) continue;
        bool found=false;
        for (int mask=0; mask<(1<<n); ++mask)
            if (popcount((unsigned)mask)==r && no_gap(mask)) {found=true; break;}
        if (!found) {
            ++failures;
            cerr << "FAIL " << n << ' ' << t << ' ' << r;
            for(int row: rows) cerr << ' ' << row;
            cerr << '\n';
        }
    }
}
void visit(int depth) {
    if(depth==n) {check(); return;}
    for(int mask: options) {
        bool ok=true;
        for(int j=0;j<n;++j) {
            int v=totals[j]+((mask>>j)&1);
            if(v>t || v+n-depth-1<t) {ok=false;break;}
        }
        if(!ok) continue;
        rows.push_back(mask);
        for(int j=0;j<n;++j) totals[j]+=(mask>>j)&1;
        visit(depth+1);
        for(int j=0;j<n;++j) totals[j]-=(mask>>j)&1;
        rows.pop_back();
    }
}
int main() {
    cout << "n,t,labeled_matrices,failed_sizes\n";
    // Every ordered binary matrix is visited once, without isomorphism pruning.
    for(n=1;n<=6;++n) for(t=0;t<=n;++t) {
        options.clear(); totals.assign(n,0); count_graphs=failures=0;
        for(int mask=0;mask<(1<<n);++mask)
            if(popcount((unsigned)mask)==t) options.push_back(mask);
        visit(0);
        cout << n << ',' << t << ',' << count_graphs << ',' << failures << endl;
    }
}
