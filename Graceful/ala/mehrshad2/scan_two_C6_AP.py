from pathlib import Path
from itertools import combinations
import subprocess,json,time
from general_t2 import verify
ROOT=Path(__file__).resolve().parent
orders=[]
for pair in combinations(range(1,6),2):
    first=[0]+list(pair);orders.append(first+[i for i in range(6) if i not in first])
rows=[]
for g,m in [(1,1),(2,1),(2,2),(3,1),(3,2),(3,3)]:
    for k in range(1,9):
        trials=[];best=None
        for order in orders:
            row=json.loads(subprocess.check_output([str(ROOT/'solvers/fixed_AP_B_exact.exe'),str(m),str(k),'3,3','0.2','1',str(g),','.join(map(str,order))],text=True))
            row['step']=g;row['B_order']=order;trials.append(row)
            if row['status']=='FOUND':
                assert verify(m,k,[3,3],row['labels']);best=row;break
        result=dict(m=m,k=k,step=g,status=best['status'] if best else 'NO_WITNESS_IN_BOUNDED_TEMPLATES',witness=best,trials=trials)
        rows.append(result);print({key:val for key,val in (best or result).items() if key not in ['trials','witness']},flush=True)
        (ROOT/'results'/'two_C6_AP_seed_scan.json').write_text(json.dumps(rows,indent=2),encoding='utf-8')
