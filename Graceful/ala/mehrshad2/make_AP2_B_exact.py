from pathlib import Path
p=Path(__file__).resolve().parent
s=(p/'solvers/t2_exact.cpp').read_text()
s=s.replace('void run(){start=chrono::steady_clock::now();dfs(q,0);}',
'''void run(){start=chrono::steady_clock::now();
 for(int a=0;a<m;a++)if(!assign(a,q-a))return;
 for(int i=0;i<n;i++)if(!assign(m+i,2*i))return;
 dfs(q,n+m);
}''')
(p/'solvers/AP2_B_exact.cpp').write_text(s,encoding='utf-8')
