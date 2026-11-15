// Standalone verifier for sum_general certificates. Does not invoke any solver.
#include <algorithm>
#include <array>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>
using namespace std;using V=array<long long,3>;
vector<string> split(string s,char d){vector<string>r;istringstream in(s);string z;while(getline(in,z,d))r.push_back(z);return r;}
V counts(string s){V a{};for(char c:s){if(c<'0'||c>'2')throw runtime_error("bad color");a[c-'0']++;}return a;}
bool bal(V a){return *max_element(a.begin(),a.end())-*min_element(a.begin(),a.end())<=1;}
V parsed(string s){auto a=split(s,',');if(a.size()!=3)throw runtime_error("bad count triple");return {stoll(a[0]),stoll(a[1]),stoll(a[2])};}
int main(int argc,char**argv){try{if(argc!=2)throw runtime_error("verify_sum_certificates file.tsv");ifstream in(argv[1]);if(!in)throw runtime_error("cannot read file");string line;getline(in,line);int checked=0;while(getline(in,line)){if(line.empty())continue;auto f=split(line,'\t');if(f.size()!=12)throw runtime_error("wrong columns");int n=stoi(f[0]),t=stoi(f[1]),m=stoi(f[3]),k=stoi(f[4]);auto rows=split(f[5],'/');if((int)rows.size()!=n||f[6].size()!=size_t(m)||f[7].size()!=size_t(n)||f[8].size()!=size_t(n)||f[9].size()!=size_t(k))throw runtime_error("wrong sizes");vector<int>col(n);V v{},e{};for(int i=6;i<=9;i++){auto a=counts(f[i]);for(int j=0;j<3;j++)v[j]+=a[j];}for(int i=0;i<n;i++){if((int)rows[i].size()!=n)throw runtime_error("row size");int deg=0;for(int j=0;j<n;j++){char c=rows[i][j];if(c!='0'&&c!='1')throw runtime_error("bad matrix");if(c=='1'){col[j]++;deg++;e[(f[7][i]+f[8][j]-2*'0')%3]++;}}if(deg!=t)throw runtime_error("row degree");}for(int x:col)if(x!=t)throw runtime_error("column degree");for(char a:f[6])for(char b:f[7])e[(a+b-2*'0')%3]++;for(char c:f[8])for(char d:f[9])e[(c+d-2*'0')%3]++;if(v!=parsed(f[10])||e!=parsed(f[11])||!bal(v)||!bal(e))throw runtime_error("count mismatch or imbalance");checked++;}cout<<"SUM_MOD_3 independently checked certificates="<<checked<<" PASS\n";return 0;}catch(exception&e){cerr<<e.what()<<'\n';return 2;}}
