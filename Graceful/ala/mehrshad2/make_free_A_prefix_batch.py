from pathlib import Path
p=Path(__file__).resolve().parent;s=(p/'solvers/prefix_AP_D_exact.cpp').read_text().replace('vector<int> dFixed;', 'vector<int> aFixed; vector<int> dFixed;')
s=s.replace('bool assign(int v,int x){','bool assign(int v,int x){\n if(x<0||x>q)return false;')
s=s.replace('for(int a=0;a<m;a++)if(!assign(a,q-a))return;', 'if(!aFixed.empty() && (int)aFixed.size()!=m)throw runtime_error("A size");\n for(int a=0;a<m;a++)if(!assign(a,aFixed.empty()?q-a:aFixed[a]))return;')
s=s.replace('if(argc>9){','if(argc>9 && string(argv[9])!="-"){')
s=s.replace('z.run();z.output();return 0;', 'if(argc>10){istringstream as(argv[10]);while(getline(as,s,\',\'))z.aFixed.push_back(stoi(s));}\n z.run();z.output();return 0;')
s=s.replace('int main(int argc,char**argv)', 'int single_main(int argc,char**argv)')
s+='''
int main(){string line;while(getline(cin,line)){
 vector<string> args={"free_A_prefix_batch"};istringstream ss(line);string x;
 while(ss>>x)args.push_back(x);vector<char*> av;
 for(auto&arg:args)av.push_back(arg.data());
 if(single_main((int)av.size(),av.data()))return 2;
}return 0;}
'''
(p/'solvers/free_A_prefix_batch.cpp').write_text(s,encoding='utf-8')
