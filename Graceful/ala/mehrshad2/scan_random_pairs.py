from pathlib import Path
import subprocess,json
from replication import core_pair_check
root=Path(__file__).resolve().parent;old=json.loads((root/'results'/'fixed_gamma_pairs.json').read_text());rows=[]
for x in old:
 if x['status']=='FOUND':continue
 p=x['parts'];a=json.loads(subprocess.run([str(root/'solvers/pair_search.exe'),','.join(map(str,p)),'0.01','200'],capture_output=True,text=True,check=True,timeout=8).stdout)
 if a['status']=='FOUND':assert core_pair_check(a['beta'],a['gamma'],p)
 a.update(n=sum(p),parts=p,scope='200 gamma trials at most, 0.01 seconds per trial');rows.append(a);print(p,a['status'],a['trials'],flush=True)
(root/'results'/'random_gamma_pairs.json').write_text(json.dumps(rows,indent=2),encoding='utf-8')
