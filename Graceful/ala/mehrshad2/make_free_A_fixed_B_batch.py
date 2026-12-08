from pathlib import Path
p=Path(__file__).resolve().parent;s=(p/'solvers/fixed_AP_B_exact.cpp').read_text()
s=s.replace('bool assign(int v,int x){','bool assign(int v,int x){\n if(x<0||x>q)return false;')
s=s.replace('for(int a=0;a<m;a++)if(!assign(a,q-a))return;','')
s=s.replace('dfs(q,n+m);','dfs(q,n);')
s=s.replace('int main(int argc,char**argv)', 'int single_main(int argc,char**argv)')
s+='''
int main(){string line;while(getline(cin,line)){
 vector<string> args={"free_A_fixed_B_batch"};istringstream ss(line);string x;
 while(ss>>x)args.push_back(x);vector<char*> av;
 for(auto&arg:args)av.push_back(arg.data());
 if(single_main((int)av.size(),av.data()))return 2;
}return 0;}
'''
(p/'solvers/free_A_fixed_B_batch.cpp').write_text(s,encoding='utf-8')
