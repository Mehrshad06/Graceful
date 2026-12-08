from pathlib import Path
import subprocess,json
from general_t2 import verify
ROOT=Path(__file__).resolve().parent
rows=[]
for n,k in [(4,3),(4,5),(8,3),(8,5),(12,3),(16,3),(3,2),(3,3),(5,2),(5,3),(7,2),(7,3),(9,3)]:
    row=json.loads(subprocess.check_output([str(ROOT/'solvers/AP_D_cover.exe'),str(n),str(k),'2'],text=True))
    if row['status']=='FOUND':
        L=[[(k+3)*n],list(range(n)),row['C'],row['D']]
        assert verify(1,k,[n],sum(L,[]));row['labels']=L
    rows.append(row);print(row,flush=True)
(ROOT/'results'/'AP_D_scan.json').write_text(json.dumps(rows,indent=2),encoding='utf-8')
