"""Lift k=2,3 seeds by growing subsets of D; intermediate slopes allowed."""
import itertools,json,time
from collections import Counter
from affine_lift_milp import solve,ROOT
def main():
 cs=json.loads((ROOT/'results'/'small_outer_catalog.json').read_text());rows=[]
 for parts in [[2,2,2,2],[2,2,4]]:
  for k in [2,3]:
   c=next(c for c in cs if c['parts']==parts and c['k']==k);L=[[c['A0']],c['B'],c['C'],c['D']];counts=Counter();hits=[]
   for count in range(1,k+1):
    for ds in itertools.combinations(c['D'],count):
     for step in range(1,8*count+1):
      r=solve(parts,L,[(d,1) for d in ds],step,seconds=.25,fix_A=True,fix_B=True);counts[r['status']]+=1
      if r['status']=='CERTIFIED_AFFINE_LIFT':
       r.update(parts=parts,seed_k=k,stream_specs=[(d,1) for d in ds],step=step);hits.append(r);print('HIT',parts,k,count,step,r['proof'],flush=True)
   rows.append(dict(parts=parts,seed_k=k,seed_layers=L,counts=dict(counts),hits=hits))
   (ROOT/'results'/'n8_seed_stream_lift_discovery.json').write_text(json.dumps(rows,indent=2));print('DONE',parts,k,dict(counts),flush=True)
if __name__=='__main__':main()
