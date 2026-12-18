#include "dependencies/sum_family.hpp"
#include <fstream>
int main(int argc,char**argv){try{
 if(argc!=4)throw std::runtime_error("family_bridge matrix_file m k");
 std::ifstream in(argv[1]);std::string line;std::getline(in,line);
 auto g=sf::parse(line);int m=std::stoi(argv[2]),k=std::stoi(argv[3]);
 auto w=sf::construct(g,m,k);if(!sf::verify(g,m,k,w))throw std::runtime_error("verification failed");
 std::cout<<"{\"m\":"<<m<<",\"n\":"<<g.n<<",\"k\":"<<k<<",\"t\":"<<g.t;
 auto emit=[](const char*name,const std::vector<int>&v){std::cout<<",\""<<name<<"\":[";for(size_t i=0;i<v.size();i++)std::cout<<(i?",":"")<<v[i];std::cout<<"]";};
 emit("A",w.A);emit("B",w.B);emit("C",w.C);emit("D",w.D);std::cout<<"}";
 }catch(std::exception&e){std::cerr<<e.what();return 2;}}
