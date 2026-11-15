"""Intermediate slopes and every eventual crossing geometry for n=8."""
import json,itertools,time
from collections import Counter
from affine_lift_milp import solve,ROOT
def main():
 seeds=json.loads((ROOT/'results'/'finite_one_outer_catalog.json').read_text());out=[]
 for parts in [[2,2,2,2],[2,2,4]]:
  c=next(c for c in seeds if c['parts']==parts);L=[[32],c['B'],c['C'],[c['D']]];found=False
  for s in [8,4,2,1,3,5,6,7]:
   stats=Counter();hits=[];started=time.monotonic()
   for geometry in itertools.product([0,1,2],repeat=8):
    r=solve(parts,L,[(c['D'],1)],s,seconds=.15,fix_A=True,fix_B=True,geometry=geometry);stats[r['status']]+=1
    if r['status']=='CERTIFIED_AFFINE_LIFT':
     r.update(geometry=geometry,seed_layers=L,step=s);hits.append(r);print('HIT',parts,s,r['proof'],flush=True)
     if r['proof']['all_residues']:found=True;break
   out.append(dict(parts=parts,step=s,seed_layers=L,counts=dict(stats),hits=hits,seconds=time.monotonic()-started))
   (ROOT/'results'/'n8_affine_crossing_discovery.json').write_text(json.dumps(out,indent=2))
   print(parts,s,dict(stats),'seconds',time.monotonic()-started,flush=True)
   if found:break
if __name__=='__main__':main()
