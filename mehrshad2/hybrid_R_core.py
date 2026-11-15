"""A second parameter-free core template for n=2r, r odd.
Low C is consecutive; high C has step two. Covers the fixed-R 2C6
exception. Missing core types in a bounded scan are never graph negatives.
"""
from pathlib import Path
from collections import Counter
import json,time
ROOT=Path(__file__).resolve().parent

def data(r):
    if r<1 or r%2==0:raise ValueError('r positive odd')
    h=(r-1)//2;K=(3*r+1)//2;T=(3*r+3)//2;H=3*r+1
    low=list(range(1,T))+[T+2*a+1 for a in range(h)]
    high=[T+2*a for a in range(h)]+list(range(T+r-1,4*r+1))
    assert len(set(low))==len(set(high))==2*r
    return K,H,T,low,high

def scan(r,seconds=3):
    n=2*r;K,H,T,low,high=data(r)
    targets=[(0,d) for d in low]+[(1,d) for d in high]
    opts={(col,d):[(b,col*r+u) for b in range(n) for u in range(r) if (K+u-b if col==0 else H+2*u-b)==d] for col,d in targets}
    degree=[0]*(2*n);chosen=[];hist=Counter();examples={};nodes=0;timed=False;start=time.monotonic()
    def signature():
        adj=[[] for _ in range(2*n)]
        for b,c in chosen:adj[b].append(n+c);adj[n+c].append(b)
        seen=set();parts=[]
        for v in range(2*n):
            if v in seen:continue
            todo=[v];seen.add(v);size=0
            while todo:
                x=todo.pop();size+=1
                for y in adj[x]:
                    if y not in seen:seen.add(y);todo.append(y)
            parts.append(size//2)
        return tuple(sorted(parts))
    def dfs(left):
        nonlocal nodes,timed
        nodes+=1
        if nodes%1024==1 and time.monotonic()-start>seconds:timed=True;return
        if not left:
            assert degree==[2]*(2*n)
            parts=signature();hist[parts]+=1;examples.setdefault(parts,list(chosen));return
        best=None;choices=None
        for key in left:
            available=[(b,c) for b,c in opts[key] if degree[b]<2 and degree[n+c]<2]
            if not available:return
            if choices is None or len(available)<len(choices):best=key;choices=available
        newleft=left-{best}
        for b,c in choices:
            degree[b]+=1;degree[n+c]+=1;chosen.append((b,c));dfs(newleft);chosen.pop();degree[b]-=1;degree[n+c]-=1
            if timed:return
    dfs(set(targets))
    return dict(r=r,n=n,complete=not timed,nodes=nodes,seconds=time.monotonic()-start,partition_counts={'+'.join(map(str,p)):v for p,v in hist.items()},examples={'+'.join(map(str,p)):es for p,es in examples.items()},scope='Fixed hybrid-R template; failures do not imply nongracefulness.')

if __name__=='__main__':
    rows=[]
    for r in [3,5,7]:
        row=scan(r,3);rows.append(row);print({k:v for k,v in row.items() if k!='examples'},flush=True)
        (ROOT/'results'/'hybrid_R_core_scan.json').write_text(json.dumps(rows,indent=2),encoding='utf-8')
