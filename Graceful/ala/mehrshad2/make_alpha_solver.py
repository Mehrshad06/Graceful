from pathlib import Path
root=Path(r'C:\0Me\IUST\Graceful\Graceful\ala\mehrshad2');s=(root/'solvers/t2_exact.cpp').read_text(encoding='utf-8-sig')
s=s.replace('int m,n,k,V,q;','int alphaThreshold=-1; int m,n,k,V,q;')
s=s.replace('if(lab[v]>=0||who[x]>=0)return false;','if(lab[v]>=0||who[x]>=0)return false;\n  if(alphaThreshold>=0){bool low=(v>=m&&v<m+n)||(v>=m+2*n);if(low ? x>alphaThreshold : x<=alphaThreshold)return false;}')
s=s.replace('void run(){start=chrono::steady_clock::now();dfs(q,0);}','void run(){start=chrono::steady_clock::now();dfs(q,2);}')
s=s[:s.index('int main(')]+'''int main(int argc,char**argv){try{
 if(argc<6){cerr<<"usage: alpha_exact m k parts seconds threshold [zero_B_index]\\n";return 2;}
 vector<int>p;string a;istringstream ss(argv[3]);while(getline(ss,a,','))p.push_back(stoi(a));
 Solver z(stoi(argv[1]),stoi(argv[2]),p,stod(argv[4]),true);z.alphaThreshold=stoi(argv[5]);int zero=argc>6?stoi(argv[6]):0;
 if(!z.assign(0,z.q)||!z.assign(z.m+zero,0))throw runtime_error("inconsistent seed constraints");z.run();z.output();return 0;
 }catch(const exception&e){cerr<<e.what()<<'\\n';return 2;}}
'''
(root/'solvers/alpha_exact.cpp').write_text(s,encoding='utf-8')
