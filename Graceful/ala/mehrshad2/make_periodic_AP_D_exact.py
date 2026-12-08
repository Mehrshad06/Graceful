from pathlib import Path
p=Path(__file__).resolve().parent;s=(p/'solvers/fixed_AP_B_exact.cpp').read_text()
s=s.replace('int gStep=1;', 'int dBase=0; int gStep=1;')
s=s.replace('bool assign(int v,int x){', 'bool assign(int v,int x){\n  if(v>=m+n && v<m+2*n && x>=dBase && x<=dBase+n*(k-1))return false;')
s=s.replace('dfs(q,n+m);','for(int i=0;i<k;i++)if(dBase+n*i>q || !assign(m+2*n+i,dBase+n*i))return;\n dfs(q,n+m+k);')
s=s.replace('z.run();z.output();return 0;', 'if(argc>8)z.dBase=stoi(argv[8]);\n z.run();z.output();return 0;')
(p/'solvers/periodic_AP_D_exact.cpp').write_text(s,encoding='utf-8')
