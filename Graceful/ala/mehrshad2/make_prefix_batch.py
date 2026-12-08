from pathlib import Path
p=Path(__file__).resolve().parent;s=(p/'solvers/prefix_AP_D_exact.cpp').read_text().replace('int main(int argc,char**argv)', 'int single_main(int argc,char**argv)')
s+='''
int main(){string line;while(getline(cin,line)){
 vector<string> args={"prefix_batch"};istringstream ss(line);string x;
 while(ss>>x)args.push_back(x);vector<char*> av;
 for(auto&arg:args)av.push_back(arg.data());
 if(single_main((int)av.size(),av.data()))return 2;
}return 0;}
'''
(p/'solvers/prefix_batch.cpp').write_text(s,encoding='utf-8')
