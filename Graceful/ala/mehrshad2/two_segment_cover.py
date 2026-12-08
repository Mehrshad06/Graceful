"""Exhaustive interval-order search in a restricted k=1 template.
C_0 is a singleton; C_j decreases by one on each of two index runs.
Not a complete graceful-labeling solver.
"""
from pathlib import Path
from itertools import permutations
import json
from general_t2 import verify
ROOT=Path(__file__).resolve().parent
ORDERS=[p for p in permutations(range(7)) if p.index(5)<p.index(4)]
def search(n):
    out=[]
    for cut in range(1,n-1):
        lens=[2*cut,2*(n-1-cut),cut,n-1-cut,1,1,1]
        for order in ORDERS:
            starts=[0]*7;x=1
            for t in order:starts[t]=x;x+=lens[t]
            c0=starts[4]
            if c0-starts[5]!=n-1:continue
            for d in [c0-starts[6],c0+starts[6]]:
                if not n<=c0<4*n or not n<=d<4*n or c0==d:continue
                C=[c0];good=True
                for t,(a,b) in enumerate([(1,cut),(cut+1,n-1)]):
                    z=starts[t]+2*b
                    lo,hi=z-b,z-a
                    if lo<=d<=hi:good=False;break
                    if min(abs(lo-d),abs(hi-d))!=starts[t+2]:good=False;break
                    C.extend(z-j for j in range(a,b+1))
                if not good:continue
                L=[[4*n],list(range(n)),C,[d]]
                if not verify(1,1,[n],sum(L,[])):continue
                out.append(dict(n=n,cut=cut,order=order,labels=L))
    return out
if __name__=='__main__':
    allrows=[]
    for n in range(3,34,2):
        rows=search(n);allrows.extend(rows)
        print(n,len(rows),rows[:1],flush=True)
    (ROOT/'results'/'two_segment_cover.json').write_text(json.dumps(allrows,indent=2),encoding='utf-8')
