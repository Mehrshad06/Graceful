"""Explicit all-q cores of degrees 4,5,n-5,n-4 at n=3q+2, q>=1."""
from orbit_lift import construct
import argparse,json
from pathlib import Path

def family(q,tier=4,complement=False):
    if not isinstance(q,int)or q<1 or tier not in(4,5):raise ValueError('q>=1; tier 4 or 5')
    n=3*q+2;adj=[set()for _ in range(n)]
    if complement and n==tier:raise ValueError('the complement has degree zero, outside the stated Ala domain')
    free=lambda group,color:2+3*group+color%3
    for i in (0,1):adj[i].update(free(0,c)for c in range(3))
    for c in range(3):adj[free(0,c)].update([0,1,free(0,c)])
    for group in range(1,q):
        for c in range(3):adj[free(group,c)].update(free(group,z)for z in range(3))
    for match in range(tier-3):
        adj[0].add(match);adj[1].add(1-match)
        for group in range(q):
            for c in range(3):adj[free(group,c)].add(free((group+1)%q,c+match+(q==1)))
    assert all(len(row)==tier for row in adj)
    if complement:adj=[set(range(n))-row for row in adj]
    p=[0,1]+[free(group,c+1)for group in range(q)for c in range(3)]
    return {'n':n,'t':n-tier if complement else tier,'adjacency':[sorted(row)for row in adj],'permutation_B':p,'permutation_C':p}

def validate_family():
    walks=0;samples=[]
    for q in range(1,41):
        for tier in [4,5]:
            for complement in [False,True]:
                if complement and 3*q+2==tier:continue
                inp=family(q,tier,complement)
                for m,k in [(1,1),(1,2),(1,3),(2,1),(2,2),(2,3),(3,1),(3,2),(3,3),(4,7)]:
                    result=construct(inp['adjacency'],inp['permutation_B'],inp['permutation_C'],m,k);assert result['status']=='YES';walks+=1
                if q==3:samples.append({'input':inp,'output':result})
    here=Path(__file__).parent;(here/'symmetric_family_validation.json').write_text(json.dumps({'status':'PASS','q_max':40,'outer_walks':walks},indent=2));(here/'symmetric_n11_samples.json').write_text(json.dumps(samples,indent=2));print('PASS symmetric family walks='+str(walks))

if __name__=='__main__':
    p=argparse.ArgumentParser(__doc__);p.add_argument('--test',action='store_true');p.add_argument('--q',type=int,default=3);p.add_argument('--tier',type=int,choices=[4,5],default=4);p.add_argument('--complement',action='store_true');p.add_argument('--output');a=p.parse_args()
    if a.test:validate_family()
    elif a.output:Path(a.output).write_text(json.dumps(family(a.q,a.tier,a.complement),indent=2))
    else:p.error('--test or --output required')
