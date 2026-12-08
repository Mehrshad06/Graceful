from pathlib import Path
p=Path(__file__).resolve().parent
s=(p/'solvers/t2_exact.cpp').read_text()
s=s.replace('void run(){start=chrono::steady_clock::now();dfs(q,0);}',
'''void run(){start=chrono::steady_clock::now();
 if(m!=1)throw runtime_error("m must be one");
 if(!assign(0,q))return;
 for(int i=0;i<n;i++)if(!assign(m+i,i))return;
 dfs(q,n+1);
}''')
(p/'solvers/fixed_B_exact.cpp').write_text(s,encoding='utf-8')
