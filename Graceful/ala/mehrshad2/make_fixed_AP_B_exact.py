from pathlib import Path
p=Path(__file__).resolve().parent;s=(p/'solvers/t2_exact.cpp').read_text()
s=s.replace('int m,n,k,V,q;', 'int gStep=1; vector<int> bOrder; int m,n,k,V,q;')
s=s.replace('void run(){start=chrono::steady_clock::now();dfs(q,0);}',
'''void run(){start=chrono::steady_clock::now();
 if(gStep<1)throw runtime_error("positive B step required");
 if(bOrder.empty()){bOrder.resize(n);iota(bOrder.begin(),bOrder.end(),0);}
 auto sortedOrder=bOrder;sort(sortedOrder.begin(),sortedOrder.end());
 if((int)sortedOrder.size()!=n)throw runtime_error("B order size");
 for(int i=0;i<n;i++)if(sortedOrder[i]!=i)throw runtime_error("B order permutation");
 if(gStep*(n-1)>q)return;
 for(int a=0;a<m;a++)if(!assign(a,q-a))return;
 for(int i=0;i<n;i++)if(!assign(m+i,gStep*bOrder[i]))return;
 dfs(q,n+m);
}''')
s=s.replace('z.run();z.output();return 0;',
'''if(argc>6)z.gStep=stoi(argv[6]);
if(argc>7){istringstream os(argv[7]);while(getline(os,s,','))z.bOrder.push_back(stoi(s));}
z.run();z.output();return 0;''')
(p/'solvers/fixed_AP_B_exact.cpp').write_text(s,encoding='utf-8')
