from pathlib import Path
p=Path(__file__).resolve().parent;s=(p/'solvers/prefix_AP_D_exact.cpp').read_text()
s=s.replace('bool assign(int v,int x){','bool assign(int v,int x){\n if(x<0||x>q)return false;\n if(v>=m && v<m+n && (x%gStep || x/gStep>=n))return false;')
s=s.replace('for(int i=0;i<n;i++)if(!assign(m+i,gStep*bOrder[i]))return;','if(!assign(m,0))return;')
s=s.replace('dfs(q,n+m+k);','dfs(q,m+k+1);')
s=s.replace('int main(int argc,char**argv)', 'int single_main(int argc,char**argv)')
s+='''
int main(){string line;while(getline(cin,line)){
 vector<string> args={"variable_B_prefix_batch"};istringstream ss(line);string x;
 while(ss>>x)args.push_back(x);vector<char*> av;
 for(auto&arg:args)av.push_back(arg.data());
 if(single_main((int)av.size(),av.data()))return 2;
}return 0;}
'''
(p/'solvers/variable_B_prefix_batch.cpp').write_text(s,encoding='utf-8')
