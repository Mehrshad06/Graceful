from pathlib import Path
import subprocess,json
from general_t2 import verify
ROOT=Path(__file__).resolve().parent
rows=[]
for n in range(3,24,2):
    row=json.loads(subprocess.check_output([str(ROOT/'solvers/consecutive_B_cover.exe'),str(n),'2'],text=True))
    if row['status']=='FOUND':
        L=[[4*n],list(range(n)),row['C'],[row['D']]]
        assert verify(1,1,[n],sum(L,[]))
        row['labels']=L;row['arbitrary_m_extension']='A_j=(4+j)n; remaining layers unchanged'
    rows.append(row);print(row,flush=True)
(ROOT/'results'/'consecutive_B_odd_scan.json').write_text(json.dumps(rows,indent=2),encoding='utf-8')
