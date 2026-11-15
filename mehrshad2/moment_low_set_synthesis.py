"""First-moment and permanent-collision constraints guide all-outer seeds."""
import json
import numpy as np
from scipy.optimize import milp,Bounds,LinearConstraint
from symbolic_periodic_milp import solve,ROOT
def low_set(n,variant):
 L=n//4;t=int(n%3!=0);V=(4*L*L-3*L-t)//3
 assert (4*L*L-3*L-t)%3==0
 vals=list(range(2,n+1));N=len(vals);matrix=[np.ones(N),np.array(vals,dtype=float)];lo=[L-t,V];hi=list(lo)
 for v in vals:
  w=n+2-v
  if w not in vals or v>w:continue
  row=np.zeros(N);row[vals.index(v)]=1;row[vals.index(w)]+=1
  matrix.append(row);lo.append(0);hi.append(1)
 if t:
  row=np.zeros(N);row[vals.index(2)]=1;row[vals.index(n)]=1
  matrix.append(row);lo.append(0);hi.append(0)
 baseline=[(8*j+2)//3 for j in range(L)]
 weights=np.array([min(abs(v-b) for b in baseline) for v in vals],dtype=float)
 weights+=np.random.default_rng(1515+variant).random(N)*.2
 r=milp(weights,integrality=np.ones(N),bounds=Bounds(0,1),constraints=LinearConstraint(np.array(matrix),np.array(lo),np.array(hi)),options={'time_limit':.5})
 if r.x is None:return None
 v=([0] if t else [])+[v for v,x in zip(vals,r.x) if x>.5]
 assert len(v)==L and sum(v)==V and all(a+b!=n+2 for a in v for b in v)
 return [n+x for x in v]
def main():
 rows=[]
 for n in [20,24,28,32]:
  for variant in range(2):
   low=low_set(n,variant)
   if low is None:continue
   allowed=[(0,c) for c in low]+[(n,c) for c in range(2,3*n+1)]
   r=solve([n],2*n+1,[[0,n+1]],m0=1,g=1,seconds=3,allowed_C=allowed,low_C_count=n//4);r['guided_low_set']=low;rows.append(r)
   print(n,low,r['status'],[(c['parts'],c['proof']['k_min']) for c in r['incidental_certificates']],flush=True)
   (ROOT/'results'/'moment_low_set_discovery.json').write_text(json.dumps(rows,indent=2))
   if r['status']=='CERTIFIED_PARAMETER_FAMILY':break
if __name__=='__main__':main()
