from pathlib import Path
p=Path(__file__).resolve().parent;s=(p/'solvers/fixed_AP_B_exact.cpp').read_text()
s=s.replace('int gStep=1;', 'int parameter=20; vector<int> dOffsets,dPrefix,aFixed,dLabels; int gStep=1;')
s=s.replace('bool assign(int v,int x){','bool assign(int v,int x){\n if(x<0||x>q)return false;\n if(v>=m+n && v<m+2*n && !dLabels.empty() && x>=*min_element(dLabels.begin()+dPrefix.size(),dLabels.end()) && x<=*max_element(dLabels.begin()+dPrefix.size(),dLabels.end()))return false;')
s=s.replace('for(int a=0;a<m;a++)if(!assign(a,q-a))return;',
'''if(parameter<1 || dOffsets.empty())throw runtime_error("positive parameter and nonempty streams required");
 dLabels=dPrefix;int period=n*(int)dOffsets.size();
 for(int d:dOffsets)for(int t=0;t<parameter;t++)dLabels.push_back(d+period*t);
 if((int)dLabels.size()!=k)throw runtime_error("D count");
 if(!aFixed.empty() && (int)aFixed.size()!=m)throw runtime_error("A size");
 for(int a=0;a<m;a++)if(!assign(a,aFixed.empty()?q-a:aFixed[a]))return;''')
s=s.replace('dfs(q,n+m);','for(int i=0;i<k;i++)if(!assign(m+2*n+i,dLabels[i]))return;\n dfs(q,n+m+k);')
s=s.replace('z.run();z.output();return 0;',
'''if(argc>8){istringstream os(argv[8]);while(getline(os,s,','))z.dOffsets.push_back(stoi(s));}
if(argc>9 && string(argv[9])!="-"){istringstream os(argv[9]);while(getline(os,s,','))z.dPrefix.push_back(stoi(s));}
if(argc>10 && string(argv[10])!="-"){istringstream os(argv[10]);while(getline(os,s,','))z.aFixed.push_back(stoi(s));}
if(argc>11)z.parameter=stoi(argv[11]);
z.run();z.output();return 0;''')
s=s.replace('int main(int argc,char**argv)', 'int single_main(int argc,char**argv)')
s+='''
int main(){string line;while(getline(cin,line)){
 vector<string> args={"multi_D_batch"};istringstream ss(line);string x;
 while(ss>>x)args.push_back(x);vector<char*> av;
 for(auto&arg:args)av.push_back(arg.data());
 if(single_main((int)av.size(),av.data()))return 2;
}return 0;}
'''
(p/'solvers/multi_D_batch.cpp').write_text(s,encoding='utf-8')
