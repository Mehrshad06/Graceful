from pathlib import Path
import subprocess,json
from general_t2 import verify
ROOT=Path(__file__).resolve().parent
rows=[]
for k in range(1,21):
    r=json.loads(subprocess.check_output([str(ROOT/'solvers/fixed_B_exact.exe'),'1',str(k),'3','1.5'],text=True))
    if r['status']=='FOUND':assert verify(1,k,[3],r['labels'])
    rows.append(r);print(r,flush=True)
(ROOT/'results'/'n3_fixed_B_exact.json').write_text(json.dumps(rows,indent=2),encoding='utf-8')
