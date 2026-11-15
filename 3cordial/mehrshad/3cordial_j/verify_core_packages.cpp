#include <algorithm>
#include <array>
#include <fstream>
#include <iostream>
#include <map>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>
using namespace std;vector<string>split(string s,char d){vector<string>v;istringstream in(s);string a;while(getline(in,a,d))v.push_back(a);return v;}
int main(int argc,char**argv){try{if(argc!=2)throw runtime_error("verify_core_packages base_certificates.tsv");ifstream in(argv[1]);if(!in)throw runtime_error("cannot read certificates");map<string,pair<int,int>>seen;string line;getline(in,line);int rows=0;while(getline(in,line)){if(line.empty())continue;auto a=split(line,'\t');if(a.size()!=12)throw runtime_error("wrong columns");int n=stoi(a[0]),t=stoi(a[1]),K=n*t/3,r=n*t%3;auto mat=split(a[5],'/');if((int)mat.size()!=n||(int)a[7].size()!=n||(int)a[8].size()!=n)throw runtime_error("bad sizes");array<int,3>B{},C{},E{};vector<int>columns(n);for(int i=0;i<n;i++){int b=a[7][i]-'0',c=a[8][i]-'0';if(b<0||b>2||c<0||c>2)throw runtime_error("bad label");B[b]++;C[c]++;}for(int i=0;i<n;i++){if((int)mat[i].size()!=n)throw runtime_error("bad matrix");int degree=0;for(int j=0;j<n;j++){if(mat[i][j]!='0'&&mat[i][j]!='1')throw runtime_error("not binary");if(mat[i][j]=='1'){degree++;columns[j]++;E[(a[7][i]+a[8][j]-2*'0')%3]++;}}if(degree!=t)throw runtime_error("bad row degree");}for(int d:columns)if(d!=t)throw runtime_error("bad column degree");sort(B.begin(),B.end());sort(C.begin(),C.end());if(B[2]-B[0]>1||C[2]-C[0]>1)throw runtime_error("BC not balanced");sort(E.begin(),E.end());int flag=0;if((r==0&&E==array<int,3>{K,K,K})||(r==1&&E==array<int,3>{K,K,K+1}))flag=1;if(r==2&&E==array<int,3>{K,K,K+2})flag=2;if(!flag)throw runtime_error("neither package signature");auto&entry=seen[a[0]+"/"+a[1]+"/"+a[5]];entry.first|=flag;entry.second=r==2?2:1;rows++;}for(auto&kv:seen)if(kv.second.first!=kv.second.second)throw runtime_error("missing package signature prefix="+kv.first.substr(0,8)+" flags="+to_string(kv.second.first));cout<<"independent concentrated-remainder verification rows="<<rows<<" complete_core_packages="<<seen.size()<<" PASS\n";return 0;}catch(exception&e){cerr<<e.what()<<'\n';return 2;}}


