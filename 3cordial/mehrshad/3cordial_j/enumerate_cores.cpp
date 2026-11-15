// Enumeration algorithm reused from Cordial/mehrshad/core.hpp (read-only original).
// Enumerates every regular core up to side-preserving isomorphism, writes full witnesses.
#include "reference_core.hpp"
#include <filesystem>
#include <fstream>
#include <iostream>
#include <stdexcept>
int main(int argc,char**argv){try{if(argc!=3)throw std::runtime_error("enumerate_cores nmax outdir");int hi=std::stoi(argv[1]);if(hi<2||hi>8)throw std::runtime_error("nmax 2..8");std::filesystem::create_directories(argv[2]);long long total=0;for(int n=2;n<=hi;n++)for(int t=1;t<=n;t++){auto gs=core::enumerate(n,t);auto p=std::filesystem::path(argv[2])/("g_n"+std::to_string(n)+"_t"+std::to_string(t)+".txt");std::ofstream o(p);if(!o)throw std::runtime_error("cannot write graph list");for(auto&g:gs){for(int i=0;i<n;i++){for(int j=0;j<n;j++)o<<((g.rows[i]>>j)&1u);o<<(i+1==n?'\n':' ');}}total+=gs.size();std::cout<<"n="<<n<<" t="<<t<<" classes="<<gs.size()<<" total="<<total<<std::endl;}return 0;}catch(std::exception&e){std::cerr<<e.what()<<'\n';return 2;}}
