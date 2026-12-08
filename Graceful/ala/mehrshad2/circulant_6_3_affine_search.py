"""Try exact affine lifts of verified degree-three seeds."""

import itertools,json
from pathlib import Path
from affine_lift_milp import solve

ROOT=Path(__file__).parent


def main():
    seeds=[[[36],[2,0,1,5,3,4],[8,16,28,30,14,24],[31,6]],
           [[48],[3,2,0,1,4,5],[39,35,31,27,41,43],[44,45,20,19]],
           [[36,35],[0,2,4,6,8,10],[3,11,16,24,25,14],[1]]]
    rows=[]
    seed=[[48,47],[0,2,4,6,8,10],[12,24,30,37,21,11],[1,3,5]]
    for spec,step in [([(1,3)],2), ([(1,2)],2), ([(3,2)],2), ([(1,2)],4)]:
        result=solve([6],seed,spec,step,seconds=1,circulant_degree=3)
        if result['status']=='CERTIFIED_AFFINE_LIFT':
            print('FOUND',result,flush=True)
            rows.append(dict(spec=spec,step=step,seed=seed,**result))
    for seed in seeds:
        d=sorted(seed[3]);covered=set()
        for count in range(1,len(d)+1):
            if count in covered:continue
            for starts in itertools.combinations(d,count):
                for step in range(1,6*count+1):
                    result=solve([6],seed,[(v,1) for v in starts],step,seconds=.4,circulant_degree=3)
                    if result['status']=='CERTIFIED_AFFINE_LIFT':
                        print('FOUND',result,flush=True)
                        rows.append(dict(starts=starts,step=step,seed=seed,**result));covered.add(count)
                        break
                if count in covered:break
        (ROOT/'results'/'circulant_6_3_affine_discovery.json').write_text(json.dumps(rows,indent=2),encoding='utf-8')
        print('DONE',len(seed[0]),len(d),covered,flush=True)


if __name__=='__main__':main()
