"""Allow eventual C/stream crossings even when absent in the seed."""
import itertools,json,time
from collections import Counter
from affine_lift_milp import solve,ROOT
def main():
    tasks=[([5],[[50,49,40],[0,2,4,6,8],[30,39,28,15,41],[10,43,14,18,22]],[(10,4),(43,1)],4),([5],[[60,59,50],[0,2,4,6,8],[38,49,36,17,51],[10,57,14,53,18,22,26]],[(10,5),(53,2)],4),([2,3],[[36],[0,2,1,3,4],[40,39,27,32,5],[35,12,15,18,21]],[(12,4)],3)]
    out=[]
    for parts,L,specs,s in tasks:
        modes=[]
        for c in L[2]:
            for start,length in specs:
                h=-((-(c-start))//s);seed=0 if h<=0 else 2 if h>=length else 1
                modes.append([seed,1] if seed!=1 else [1,0,2])
        stats=Counter();hits=[];starttime=time.monotonic()
        for geometry in itertools.product(*modes):
            r=solve(parts,L,specs,s,seconds=.4,fix_A=False,fix_B=False,geometry=geometry);stats[r['status']]+=1
            if r['status']=='CERTIFIED_AFFINE_LIFT':
                r.update(geometry=geometry,parts=parts,seed_layers=L,stream_specs=specs);hits.append(r);print('FOUND',parts,geometry,r['proof'],flush=True);break
        out.append(dict(parts=parts,seed_layers=L,step=s,stream_specs=specs,counts=dict(stats),hits=hits,seconds=time.monotonic()-starttime))
        (ROOT/'results'/'affine_geometry_discovery.json').write_text(json.dumps(out,indent=2),encoding='utf-8');print(parts,dict(stats),'seconds',time.monotonic()-starttime,flush=True)
if __name__=='__main__':main()
