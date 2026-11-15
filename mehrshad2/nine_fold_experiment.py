from pathlib import Path
from collections import Counter
import json,time
from lift_permutations import admissible,comp,inv,shape
from permutation_lifts import integer_partitions,representative
root=Path(__file__).resolve().parent;A=admissible(9);P={comp(inv(b),a):(a,b) for a in A for b in A};rows=[]
for part in integer_partitions(9):
 rho=representative(part);answer=None
 for p,(a3,b0) in P.items():
  q=comp(inv(p),rho)
  if q in P:
   a1,b2=P[q];answer={'pi0_B0':b0,'pi1_B0':a1,'pi0_B1':b2,'pi1_last_B':a3};assert comp(comp(inv(b0),a3),comp(inv(b2),a1))==rho;break
 rows.append({'partition':part,'found':answer is not None,'permutations':answer})
result={'s':9,'admissible_count':len(A),'pair_products':len(P),'partition_types':len(rows),'found':sum(x['found'] for x in rows),'rows':rows,'note':'This is a finite s=9 result, not a proof for general odd s.'}
(root/'results'/'nine_fold_catalogue_experiment.json').write_text(json.dumps(result,indent=2),encoding='utf-8');print(json.dumps({k:v for k,v in result.items() if k!='rows'},indent=2))
