#include <algorithm>
#include <bit>
#include <cstdint>
#include <iostream>
#include <random>
#include <vector>
using namespace std;

int n,t,p,r,target;
vector<uint32_t> rows;
uint64_t single_locked;
uint32_t single_S,single_T;
int single_h;
int edge_count(uint32_t S,uint32_t T) {
    int total=0;
    for(int i=0;i<n;++i) if(S>>i&1) total+=popcount(rows[i]&T);
    return total;
}
struct Move{uint32_t S,T;int change;bool improved;};
Move improve(uint32_t S,uint32_t T,int h) {
    vector<int> rb(n),sc(n),bs,bo,cs,co;
    for(int i=0;i<n;++i) {
        rb[i]=popcount(rows[i]&T);
        (S>>i&1?bs:bo).push_back(i);
        (T>>i&1?cs:co).push_back(i);
        for(int j=0;j<n;++j) if(S>>i&1)sc[j]+=rows[i]>>j&1;
    }
    int distance=abs(h-target);
    for(int b:bs)for(int b0:bo) {
        int delta=rb[b0]-rb[b];
        if(abs(h+delta-target)<distance)return{S^(1u<<b)^(1u<<b0),T,delta,true};
    }
    for(int c:cs)for(int c0:co) {
        int delta=sc[c0]-sc[c];
        if(abs(h+delta-target)<distance)return{S,T^(1u<<c)^(1u<<c0),delta,true};
    }
    if(!single_locked){single_S=S;single_T=T;single_h=h;}
    ++single_locked;
    for(int b:bs)for(int b0:bo)for(int c:cs)for(int c0:co) {
        int correction=int(rows[b0]>>c0&1)+int(rows[b]>>c&1)-int(rows[b0]>>c&1)-int(rows[b]>>c0&1);
        int delta=rb[b0]-rb[b]+sc[c0]-sc[c]+correction;
        if(abs(h+delta-target)<distance)return{S^(1u<<b)^(1u<<b0),T^(1u<<c)^(1u<<c0),delta,true};
    }
    return{S,T,0,false};
}
int main() {
    ios::sync_with_stdio(false);
    mt19937 rng(2026123102);
    int id,mode,repeats;
    cout<<"id,n,t,mode,starts,descent_steps,locked_states,target_states,first_S,first_T,first_h,single_locked,single_S,single_T,single_h\n";
    while(cin>>id>>n>>t>>p>>r>>target>>mode>>repeats) {
        if(n>24 || n<1)return 2;
        rows.resize(n);
        for(auto& row:rows)cin>>row;
        for(int i=0;i<n;++i) {
            if(popcount(rows[i])!=t)return 3;
            int degree=0;for(auto row:rows)degree+=row>>i&1;
            if(degree!=t)return 4;
        }
        uint64_t starts=0,steps=0,traps=0,targets=0;
        single_locked=0;single_S=single_T=0;single_h=0;
        uint32_t firstS=0,firstT=0;int firstH=0;
        auto test=[&](uint32_t S,uint32_t T,bool descent) {
            ++starts;int h=edge_count(S,T);
            while(h!=target) {
                Move m=improve(S,T,h);
                if(!m.improved) {
                    if(!traps){firstS=S;firstT=T;firstH=h;}
                    ++traps;return;
                }
                if(!descent)return;
                S=m.S;T=m.T;h+=m.change;++steps;
                if(h!=edge_count(S,T))throw 5;
            }
            ++targets;
        };
        if(mode==1) {
            vector<uint32_t> ss,tt;
            for(uint32_t m=0;m<(1u<<n);++m) {
                if(popcount(m)==p)ss.push_back(m);
                if(popcount(m)==r)tt.push_back(m);
            }
            for(auto S:ss)for(auto T:tt)test(S,T,false);
        } else {
            vector<int> vertices(n);
            for(int i=0;i<n;++i)vertices[i]=i;
            for(int j=0;j<repeats;++j) {
                shuffle(vertices.begin(),vertices.end(),rng);uint32_t S=0,T=0;
                for(int i=0;i<p;++i)S|=1u<<vertices[i];
                shuffle(vertices.begin(),vertices.end(),rng);
                for(int i=0;i<r;++i)T|=1u<<vertices[i];
                test(S,T,true);
            }
        }
        cout<<id<<','<<n<<','<<t<<','<<mode<<','<<starts<<','<<steps<<','<<traps<<','<<targets<<','<<firstS<<','<<firstT<<','<<firstH<<','<<single_locked<<','<<single_S<<','<<single_T<<','<<single_h<<endl;
    }
}
