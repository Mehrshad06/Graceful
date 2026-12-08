from pathlib import Path
import subprocess,json
from general_t2 import partitions
from replication import core_pair_check
root=Path(__file__).resolve().parent;rows=[]
for n in range(4,15,2):
 for p in partitions(n):
  ans=json.loads(subprocess.run([str(root/'solvers/pair_search.exe'),','.join(map(str,p)),'0.15','1'],capture_output=True,text=True,check=True,timeout=3).stdout)
  if ans['status']=='FOUND':assert core_pair_check(ans['beta'],ans['gamma'],p)
  ans.update(n=n,parts=p,scope='gamma fixed to identity; 0.15s');rows.append(ans)
 print(n,sum(x['status']=='FOUND' for x in rows if x['n']==n),'/',sum(x['n']==n for x in rows),flush=True)
(root/'results'/'fixed_gamma_pairs.json').write_text(json.dumps(rows,indent=2),encoding='utf-8')
print('failed',[(x['parts'],x['last_timed_out']) for x in rows if x['status']!='FOUND'])
