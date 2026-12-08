from pathlib import Path
import subprocess,json
from general_t2 import verify
ROOT=Path(__file__).resolve().parent
rows=[]
for m in [1,2]:
    for k in range(1,16):
        r=json.loads(subprocess.check_output([str(ROOT/'solvers/AP2_B_exact.exe'),str(m),str(k),'3','1'],text=True))
        if r['status']=='FOUND':assert verify(m,k,[3],r['labels'])
        r['restriction']='B=[0,2,4], A_j=q-j';rows.append(r);print(r,flush=True)
(ROOT/'results'/'n3_AP2_B_exact.json').write_text(json.dumps(rows,indent=2),encoding='utf-8')
