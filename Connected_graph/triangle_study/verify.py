"""Independent state enumeration along the recorded construction."""
import json
from functools import cache
from itertools import product
from pathlib import Path
ROOT=Path(__file__).resolve().parent

def signature(v,e):
    return v[0]-v[2],v[1]-v[2],e[0]-e[2],e[1]-e[2]

def expand(a,b):
    offset=-min(a,b,0)
    return [a+offset,b+offset,offset]

def combine(left,right,operation):
    lv,le=expand(*left[:2]),expand(*left[2:])
    rv,re=expand(*right[:2]),expand(*right[2:])
    shifts=product(range(3),repeat=2) if operation==2 else ((0,t) for t in range(3)) if operation==1 else [(0,0)]
    for a,b in shifts:
        v=[0]*3
        e=[0]*3
        for i in range(3):
            v[(i+a)%3]+=lv[i]
            v[(i+b)%3]+=rv[i]
            e[(i+2*a)%3]+=le[i]
            e[(i+2*b)%3]+=re[i]
        if operation==0:
            v[0]-=1
        elif operation==1:
            e[b]+=1
        else:
            v[0]+=1
            e[a]+=1
            e[b]+=1
            e[(a+b)%3]+=1
        yield signature(v,e)

def bounded(s,limit):
    return max(expand(*s[:2]))-min(expand(*s[:2]))<=limit and max(expand(*s[2:]))-min(expand(*s[2:]))<=limit

def run(data,limit):
    @cache
    def states(i):
        operation,left,right=data['expressions'][i]
        if operation<0:
            return frozenset([(1,0,0,0)])
        output=set()
        for a in states(left):
            for b in states(right):
                output.update(s for s in combine(a,b,operation) if bounded(s,limit))
        return frozenset(output)
    result=states(data['final'])
    return dict(limit=limit,states=len(result),balanced=sum(bounded(s,1) for s in result))

if __name__=='__main__':
    data=json.loads((ROOT/'failure.json').read_text())
    results=[]
    for limit in (2,3,4):
        results.append(run(data,limit))
        print(results[-1],flush=True)
        if results[-1]['balanced']:
            break
    graph=json.loads((ROOT/'failure_graph.json').read_text())
    witness=json.loads((ROOT/'witness.json').read_text())
    f=witness['labels']
    vc=[f.count(i) for i in range(3)]
    ec=[sum((f[u]+f[v])%3==i for u,v in graph['edges']) for i in range(3)]
    if len(f)!=graph['n'] or set(f)-{0,1,2} or max(vc)-min(vc)>1 or max(ec)-min(ec)>1:
        raise ValueError('Invalid witness')
    (ROOT/'validation.json').write_text(json.dumps(dict(results=results,vertices=graph['n'],edges=len(graph['edges']),vertex_counts=vc,edge_counts=ec),indent=2),encoding='utf8')
