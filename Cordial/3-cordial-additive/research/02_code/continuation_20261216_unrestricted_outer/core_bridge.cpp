// Compile with -I <research/02_code>. Exact criterion search, not full Ala NO.
#include "continuation_20261115/search_core.hpp"
#include <fstream>
int main(int argc,char**argv){try{
 if(argc!=3)throw std::runtime_error("core_bridge matrix_file node_budget");
 std::ifstream in(argv[1]);std::string line;std::getline(in,line);auto g=sf::parse(line);
 auto r=nextsum::search(g,std::stoull(argv[2]));
 std::cout<<"{\"nodes\":"<<r.nodes<<",\"status\":\""<<(r.witness.ok?"YES":r.exhausted?"CRITERION_ABSENT":"UNKNOWN")<<"\"";
 if(r.witness.ok){
  auto emit=[](const char*name,const std::vector<int>&v){std::cout<<",\""<<name<<"\":[";for(size_t i=0;i<v.size();i++)std::cout<<(i?",":"")<<v[i];std::cout<<"]";};emit("B",r.witness.B);emit("C",r.witness.C);
 }
 std::cout<<"}";
 }catch(std::exception&e){std::cerr<<e.what();return 2;}}
