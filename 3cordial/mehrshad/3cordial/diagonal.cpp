#include "diagonal.hpp"
#include <iostream>
#include <string>
using namespace std;
int main(int argc,char**argv){try{if(argc<2||argc>3)throw runtime_error("Usage: diagonal.exe n [--labels]");auto a=diagonal::make(stoll(argv[1]));auto [v,e]=diagonal::counts(a);cout<<"YES n="<<a.n<<" m=k=n t=1 edge=abs(u-v)\n";int id=0;for(auto z:{a.x,a.y,a.z,a.w}){cout<<"XYZW"[id++]<<":";for(auto x:z)cout<<' '<<x;cout<<'\n';}cout<<"P:\n";for(int i=0;i<9;i++)cout<<a.p[i]<<(i%3==2?'\n':' ');for(auto z:{v,e}){cout<<(id++==4?"V:":"E:");for(auto x:z)cout<<' '<<x;cout<<'\n';}if(argc==3){if(string(argv[2])!="--labels")throw runtime_error("expected --labels");auto L=diagonal::expand(a);if(a.n<=1000 && diagonal::direct(L)!=make_pair(v,e))throw runtime_error("direct verification failed");for(int i=0;i<4;i++){cout<<"ABCD"[i]<<":";for(int c:L[i])cout<<c;cout<<'\n';}}return 0;}catch(exception&e){cerr<<e.what()<<'\n';return 2;}}
