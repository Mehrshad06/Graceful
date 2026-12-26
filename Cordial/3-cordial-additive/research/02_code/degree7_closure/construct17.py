"""Parameter-17 construction for both degrees 7 and 10, all positive outer sizes."""
from pathlib import Path
from itertools import permutations
from functools import lru_cache
import json,sys
from construct import select,contribution,norm,histogram,WORDS,covers,canonical,verify
HERE=Path(__file__).resolve().parent
CERT=HERE if (HERE/'terminal17.json').exists()else HERE.parents[1]/'03_certificates/degree7_closure'
@lru_cache(None)
def recipes():
    d=json.loads((CERT/'terminal17.json').read_text(encoding='utf8'))
    return {(tuple(v['rows']),v['actual_degree'],v['m'],v['k']):v for v in d}
@lru_cache(None)
def negative():
    return {tuple(r)for r in json.loads((CERT/'negative17.json').read_text())}
def coloring(r):
    B=[0]*17;left=[5,6,6]
    cols=[[i for i,x in enumerate(r)if x>>j&1]for j in range(6)]
    def dfs(i):
        if i==17:
            return covers(tuple(sorted(histogram([B[k]for k in row])for row in cols)),72)
        for c in range(B[i-1]if i and r[i]==r[i-1]else 0,3):
            if left[c]:
                B[i]=c;left[c]-=1
                if dfs(i+1):return True
                left[c]+=1
        return False
    if not dfs(0):raise RuntimeError('Independent local certificate violated')
    return B
def solve(g,m,k,frame=None):
    n=len(g);t=len(g[0])
    assert n==17 and t in (7,10) and min(m,k)>=1
    assert all(len(row)==len(set(row))==t for row in g)
    assert all(sum(j in row for row in g)==t for j in range(17))
    work=[set(range(17))-set(row)if t==10 else set(row)for row in g]
    cols=[{i for i,row in enumerate(work)if j in row}for j in range(17)]
    if frame is None:
        J,r,I=select(cols)
    else:
        J=tuple(frame)
        rows=sorted((sum(1<<j for j,c in enumerate(J)if i in cols[c]),i)for i in range(17))
        r=tuple(x for x,i in rows);I=[i for x,i in rows]
    absent=sorted(set(range(17))-set(I))
    I=absent+I;r=(0,)*len(absent)+tuple(r)
    mb=1+(m-1)%3;kb=1+(k-1)%3
    rec=recipes().get((r,t,mb,kb))
    local=rec['B']if rec else coloring(r)
    B=[0]*17
    for i,c in zip(I,local):B[i]=c
    H=[histogram([B[i]for i,row in enumerate(work)if j in row])for j in range(17)]
    free=[j for j in range(17)if j not in J];C=[None]*17
    E=[6,4,4]if t==7 else[4,5,5]
    def step(ids,labels):
        def err(w):return [x-y for x,y in zip(E,contribution([H[i]for i in ids],w))]
        w=min(permutations(labels),key=lambda w:norm(err(w)))
        E[:]=err(w)
        assert norm(E)<=72
        for i,c in zip(ids,w):C[i]=c
    step(free[:2],(1,2))
    for i in range(2,11,3):
        E=[x+7 for x in E];step(free[i:i+3],(0,1,2))
    if rec:
        v=next(v for v in rec['records']if v['error']==E)
        z=v['reserve_word']
        for i in J:C[i]=z%3;z//=3
        A=[i for i,n in enumerate(v['A'])for _ in range(n)]+[0,1,2]*((m-1)//3)
        D=[i for i,n in enumerate(v['D'])for _ in range(n)]+[0,1,2]*((k-1)//3)
        w=dict(m=m,n=17,t=t,k=k,A=A,B=B,C=C,D=D)
        method='TERMINAL_AWARE_17'
    else:
        v=next(v for v in WORDS if contribution([H[i]for i in J],v)==tuple(x+14 for x in E))
        for i,c in zip(J,v):C[i]=c
        sys.path.insert(0,str(HERE.parent/'continuation_20261216_unrestricted_outer'))
        from core_completion import complete
        w=complete(17,t,B,C,m,k);method='UNIFORM_72_17'
    return dict(status='YES',method=method,witness=w,verification=verify(g,w))
if __name__=='__main__':
    a,m,k,out=sys.argv[1:]
    g=json.loads(Path(a).read_text(encoding='utf-8-sig'))['adjacency']
    Path(out).write_text(json.dumps(solve(g,int(m),int(k)),indent=2),encoding='utf8')

