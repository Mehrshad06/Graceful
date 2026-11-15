// Independent validation of the stronger BC condition, reading only matrix/B/C.
#include <algorithm>
#include <array>
#include <fstream>
#include <iostream>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>
using namespace std;vector<string>split(string s,char d){vector<string>v;istringstream in(s);string a;while(getline(in,a,d))v.push_back(a);return v;}
int main(int argc,char**argv){try{if(argc<2)throw runtime_error("verify_strong_cores base_certificate_file...");set<string>seen;long long rowsChecked=0;for(int f=1;f<argc;f++){ifstream in(argv[f]);if(!in)throw runtime_error("cannot read file");string line;getline(in,line);while(getline(in,line)){if(line.empty())continue;auto a=split(line,'\t');if(a.size()!=12)throw runtime_error("wrong columns");int n=stoi(a[0]),t=stoi(a[1]);auto mat=split(a[5],'/');if((int)mat.size()!=n||(int)a[7].size()!=n||(int)a[8].size()!=n)throw runtime_error("bad sizes");array<int,3>b{},c{},e{};vector<int>col(n);for(int i=0;i<n;i++){int x=a[7][i]-'0',y=a[8][i]-'0';if(x<0||x>2||y<0||y>2)throw runtime_error("bad labels");b[x]++;c[y]++;}for(int i=0;i<n;i++){if((int)mat[i].size()!=n)throw runtime_error("bad matrix");int deg=0;for(int j=0;j<n;j++){if(mat[i][j]!='0'&&mat[i][j]!='1')throw runtime_error("nonbinary matrix");if(mat[i][j]=='1'){deg++;col[j]++;e[(a[7][i]+a[8][j]-2*'0')%3]++;}}if(deg!=t)throw runtime_error("row degree");}for(int x:col)if(x!=t)throw runtime_error("column degree");auto bal=[](array<int,3>v){return *max_element(v.begin(),v.end())-*min_element(v.begin(),v.end())<=1;};if(!bal(b)||!bal(c)||e[0]!=e[1]||e[1]!=e[2]||3*e[0]!=n*t)throw runtime_error("strong core condition fails");rowsChecked++;seen.insert(a[0]+"/"+a[1]+"/"+a[5]);}}cout<<"independent strong-core verification rows="<<rowsChecked<<" unique_matrices="<<seen.size()<<" PASS\n";return 0;}catch(exception&e){cerr<<e.what()<<'\n';return 2;}}
