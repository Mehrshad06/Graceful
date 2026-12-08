from pathlib import Path
import json,subprocess
from general_t2 import verify
root=Path(__file__).resolve().parent;rows=[]
for n in range(3,31):
 a=json.loads(subprocess.run([str(root/'solvers/gear_seed.exe'),str(n),'0.2'],capture_output=True,text=True,check=True,timeout=3).stdout)
 if a['status']=='FOUND':
  assert verify(1,1,[n],[n]+a['B']+list(range(n))+[4*n]);a['independently_verified']=True
 rows.append(a);print(n,a['status'],a['B'],flush=True)
(root/'results'/'gear_seed_fixed_C_order.json').write_text(json.dumps(rows,indent=2),encoding='utf-8')
