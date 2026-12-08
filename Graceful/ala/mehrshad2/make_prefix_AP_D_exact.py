from pathlib import Path
p=Path(__file__).resolve().parent;s=(p/'solvers/periodic_AP_D_exact.cpp').read_text()
s=s.replace('int dBase=0;', 'vector<int> dFixed; int dBase=0;')
s=s.replace('x<=dBase+n*(k-1)', 'x<=dBase+n*(k-(int)dFixed.size()-1)')
s=s.replace('for(int i=0;i<k;i++)if(dBase+n*i>q || !assign(m+2*n+i,dBase+n*i))return;',
'''if((int)dFixed.size()>k)return;
 for(int i=0;i<(int)dFixed.size();i++)if(dFixed[i]<0 || dFixed[i]>q || !assign(m+2*n+i,dFixed[i]))return;
 for(int i=0;i<k-(int)dFixed.size();i++)if(dBase+n*i>q || !assign(m+2*n+(int)dFixed.size()+i,dBase+n*i))return;''')
s=s.replace('z.run();z.output();return 0;', 'if(argc>9){istringstream ds(argv[9]);while(getline(ds,s,\',\'))z.dFixed.push_back(stoi(s));}\n z.run();z.output();return 0;')
(p/'solvers/prefix_AP_D_exact.cpp').write_text(s,encoding='utf-8')
