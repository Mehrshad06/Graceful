"""Reserve the AB interval, which is independent of the B permutation.
For m0=g=2 this allows core/CD propagation before fixing the B order.
"""
from pathlib import Path
p=Path(__file__).resolve().parent;s=(p/'solvers/variable_B_prefix_batch.cpp').read_text()
s=s.replace('bool assign(int v,int x){','bool isAB(int v,int w){return (v<m && w>=m && w<m+n)||(w<m && v>=m && v<m+n);}\n bool assign(int v,int x){')
s=s.replace('for(int w:adj[v])if(lab[w]>=0){int d=abs(x-lab[w]);','for(int w:adj[v])if(lab[w]>=0 && !isAB(v,w)){int d=abs(x-lab[w]);')
s=s.replace('for(int w:adj[v])if(lab[w]>=0)--used[abs(x-lab[w])];','for(int w:adj[v])if(lab[w]>=0 && !isAB(v,w))--used[abs(x-lab[w])];')
s=s.replace('void run(){start=chrono::steady_clock::now();','void run(){start=chrono::steady_clock::now();\n if(m!=2 || gStep!=2)throw runtime_error("packed AB requires m=2, B step 2");\n for(int d=q-2*n+1;d<=q;d++)used[d]=1;')
(p/'solvers/packed_AB_prefix_batch.cpp').write_text(s,encoding='utf-8')
