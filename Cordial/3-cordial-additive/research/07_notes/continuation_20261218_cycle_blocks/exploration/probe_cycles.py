"""Finite diagnostics of the cycle lemma, not a universal graph proof."""
import itertools,json
from pathlib import Path

def attainable(signs):
    W=sum(signs)
    if W%3:return None
    found=set()
    for z in itertools.product(range(3),repeat=len(signs)):
        counts=[sum(s for s,c in zip(signs,z)if c==i)for i in range(3)]
        if counts==[W//3]*3:found.add(sum((-1)**i*c for i,c in enumerate(z))%3)
    return sorted(found)

if __name__=='__main__':
    out=[]
    for L in [4,6,8]:
        for negative in range(L+1):
            if(L-2*negative)%3:continue
            for cells in itertools.combinations(range(L),negative):
                s=[-1 if i in cells else 1 for i in range(L)];a=attainable(s)
                if a!=[0,1,2]:out.append({'signs':s,'attainable_alternating_sum':a})
    Path(__file__).with_name('cycle_probe.json').write_text(json.dumps(out,indent=2));print(json.dumps({'nonuniversal_sign_patterns':len(out),'examples':out[:4]}))
