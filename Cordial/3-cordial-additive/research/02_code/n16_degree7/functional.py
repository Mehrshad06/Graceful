from pathlib import Path
from itertools import product
import json
from collections import Counter
from solve_n16 import solve,verify,terminal

def complete(r):
    adj=[[j for j in range(6)if (x>>j)&1]for x in r]
    left=[7-len(v)for v in adj]
    for j in range(6,16):
        rows=sorted(range(16),key=lambda i:(-left[i],i))[:7]
        assert min(left[i]for i in rows)>0
        for i in rows:adj[i].append(j);left[i]-=1
    assert left==[0]*16
    return adj

def direct(g,w):
    V=[0]*3;E=[0]*3
    for layer in 'ABCD':
        for x in w[layer]:V[x]+=1
    for a in w['A']:
        for b in w['B']:E[(a+b)%3]+=1
    for i,row in enumerate(g):
        for j in row:E[(w['B'][i]+w['C'][j])%3]+=1
    for c in w['C']:
        for d in w['D']:E[(c+d)%3]+=1
    assert max(V)-min(V)<=1 and max(E)-min(E)<=1
    return V,E

if __name__=='__main__':
    cases=json.loads(Path('closed_cases.json').read_text())
    inputs=[('pattern_'+str(j),complete(v['rows']))for j,v in enumerate(cases)]
    for j,v in enumerate(json.loads(Path('nine_classes.json').read_text())):
        inputs.append(('split_'+str(j),[list(range(7))for i in range(7)]+[[x+7 for x in r]for r in v['adjacency']]))
    inputs += [('cyclic_'+str(j),[[((i+x)%16)for x in offsets]for i in range(16)])
               for j,offsets in enumerate(((0,1,2,3,4,5,6),(0,2,4,6,8,10,12),(0,1,4,6,7,11,15)))]
    out=[];counts=Counter()
    for name,g in inputs:
        seeds=[]
        for m,k in product(range(1,4),repeat=2):
            v=solve(g,m,k);direct(g,v['witness']);counts[v['method']]+=1
            seeds.append(v)
        lifts=[]
        for m,k in ((16,19),(52,104)):
            v=solve(g,m,k);direct(g,v['witness']);lifts.append(v)
        out.append(dict(name=name,adjacency=g,seeds=seeds,lifts=lifts))
    # Force the outer-aware construction on its actual local pattern, independently of the selection optimizer.
    r=next(v['rows']for v in cases if v['status']=='TERMINAL_AWARE')
    g=complete(r);seeds=[]
    for m,k in product(range(1,4),repeat=2):
        w=terminal(g,range(6),range(16),m,k);direct(g,w)
        seeds.append(dict(status='YES',method='OUTER_AWARE_TERMINAL',witness=w))
    out.append(dict(name='terminal_forced',adjacency=g,seeds=seeds,lifts=[]))
    Path('functional_certificates.json').write_text(json.dumps(out,indent=2),encoding='utf8')
    print(json.dumps(dict(status='PASS',inputs=len(out),outer_base_walks=sum(len(v['seeds'])for v in out),
                         lifts=sum(len(v['lifts'])for v in out),selected_methods=dict(counts)),indent=2))

