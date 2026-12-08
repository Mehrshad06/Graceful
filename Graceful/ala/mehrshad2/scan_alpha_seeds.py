from pathlib import Path
import subprocess,json
from general_t2 import verify
root=Path(__file__).resolve().parent;rows=[]
for p in [[2,2],[4],[3,3],[3]]:
 n=sum(p);q=4*n
 for t in range(n,3*n):
  a=json.loads(subprocess.run([str(root/'solvers/alpha_exact.exe'),'1','1',','.join(map(str,p)),'0.5',str(t)],capture_output=True,text=True,check=True,timeout=3).stdout)
  a['threshold']=t
  if a['status']=='FOUND':assert verify(1,1,p,a['labels']);a['verified']=True
  rows.append(a)
  if a['status']=='FOUND':print(p,t,a['labels'],flush=True);break
 else:print(p,'no alpha seed found (inspect statuses)',flush=True)
(root/'results'/'alpha_seed_scan.json').write_text(json.dumps(rows,indent=2),encoding='utf-8')
