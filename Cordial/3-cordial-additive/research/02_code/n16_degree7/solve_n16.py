"""Complete n=16,t=7 construction, conditional on the separately replayable local proof."""
from pathlib import Path
from itertools import combinations,permutations
from functools import lru_cache
import json,sys

HERE=Path(__file__).resolve().parent
CERT=HERE if (HERE/'closed_cases.json').exists() else HERE.parents[1]/'03_certificates'/'n16_degree7'
@lru_cache(None)
def data(name):return json.loads((CERT/name).read_text(encoding='utf8'))

def validate(g):
    if len(g)!=16 or any(len(r)!=7 or len(set(r))!=7 or any(type(i)!=int or not 0<=i<16 for i in r)for r in g):
        raise ValueError('Expected a simple 16 by 16 degree-seven input')
    if any(sum(j in r for r in g)!=7 for j in range(16)):raise ValueError('Column degrees')

def verify(g,w):
    validate(g)
    v=[0]*3;e=[0]*3
    for key,size in [('A',w['m']),('B',16),('C',16),('D',w['k'])]:
        if len(w[key])!=size or any(type(c)!=int or c not in (0,1,2)for c in w[key]):raise ValueError('Labels')
        for c in w[key]:v[c]+=1
    for a in w['A']:
        for b in w['B']:e[(a+b)%3]+=1
    for i,row in enumerate(g):
        for j in row:e[(w['B'][i]+w['C'][j])%3]+=1
    for c in w['C']:
        for d in w['D']:e[(c+d)%3]+=1
    assert max(v)-min(v)<=1 and max(e)-min(e)<=1
    return dict(status='PASS',vertices=v,edges=e)

WORDS=sorted(set(permutations((0,0,1,1,2,2))))
ERRORS=[(i,j,-i-j)for i in range(-7,8)for j in range(-7,8)if i*i+j*j+(i+j)**2<=72]
def hist(v):return tuple(v.count(c)for c in range(3))
def norm(e):return sum(x*x for x in e)
def moment(e):return (e[1]-e[2])%3
def contribution(h,w):return tuple(sum(v[(i-c)%3]for v,c in zip(h,w))for i in range(3))
@lru_cache(None)
def covers(h):
    m=sum(map(moment,h))%3
    attainable={tuple(x-14 for x in contribution(h,w))for w in WORDS}
    return all(e in attainable for e in ERRORS if moment(e)==m)

def pattern(cols,J):
    def key(p):return tuple(len(cols[p[i]]&cols[p[j]])for j in range(6)for i in range(j))
    p=max(permutations(J),key=key)
    rows=sorted((sum(1<<j for j,c in enumerate(p)if i in cols[c]),i)for i in range(16))
    return p,tuple(x for x,i in rows),[i for x,i in rows]

def coloring(r):
    b=[0]*16;left=[6,5,5]
    cols=[[i for i,x in enumerate(r)if x>>j&1]for j in range(6)]
    def go(i):
        if i==16:
            h=tuple(sorted(hist([b[j]for j in v])for v in cols))
            return covers(h)
        for c in range(b[i-1]if i and r[i]==r[i-1]else 0,3):
            if not left[c]:continue
            b[i]=c;left[c]-=1
            if go(i+1):return True
            left[c]+=1
        return False
    if not go(0):raise RuntimeError('Local certificate invariant failed')
    return b

def fill_c(g,B,J):
    h=[hist([B[i]for i,row in enumerate(g)if j in row])for j in range(16)]
    free=[j for j in range(16)if j not in J]
    C=[None]*16;E=[3,2,2]
    def step(ids,labels):
        def err(w):return [x-y for x,y in zip(E,contribution([h[j]for j in ids],w))]
        word=min(permutations(labels),key=lambda w:norm(err(w)))
        E[:]=err(word)
        for j,c in zip(ids,word):C[j]=c
        assert norm(E)<=72
    step(free[:1],(0,))
    for j in range(1,10,3):
        E=[x+7 for x in E]
        step(free[j:j+3],(0,1,2))
    return C,E,h

def normal(g,J,I,r,m,k):
    local=coloring(r);B=[0]*16
    for i,c in zip(I,local):B[i]=c
    C,E,h=fill_c(g,B,J)
    word=next(w for w in WORDS if contribution([h[j]for j in J],w)==tuple(x+14 for x in E))
    for j,c in zip(J,word):C[j]=c
    return outer(g,B,C,m,k)

def outer(g,B,C,m,k):
    # Established completion, read-only dependency.
    sys.path.insert(0,str(HERE.parent/'continuation_20261216_unrestricted_outer'))
    from core_completion import complete
    w=complete(16,7,B,C,m,k)
    verify(g,w)
    return w

def k7_component(g):
    cols=[{i for i,row in enumerate(g)if j in row}for j in range(16)]
    for row in g:
        T=set(row)
        S={i for i,r in enumerate(g)if set(r)==T}
        if len(S)==7 and all(cols[j]==S for j in T):return sorted(S),sorted(T)
    return None

def split_middle(g,component):
    S,T=map(set,component);rows=sorted(set(range(16))-S);cs=sorted(set(range(16))-T)
    missing={i:set(cs)-set(g[i])for i in rows}
    back={j:{i for i in rows if j in missing[i]}for j in cs}
    unseen=set(rows);cycles=[]
    while unseen:
        root=min(unseen);b=root;c=min(missing[b]);bs=[];cc=[]
        while True:
            bs.append(b);cc.append(c);unseen.remove(b)
            nxt=next(iter(back[c]-{b}))
            if nxt==root:break
            c=next(iter(missing[nxt]-{c}));b=nxt
        cycles.append((bs,[cc[-1]]+cc[:-1]))
    cycles.sort(key=lambda p:len(p[0]))
    parts=[len(p[0])for p in cycles]
    rec=next(v for v in data('nine_classes.json')if v['parts']==parts)
    B=[0]*16;C=[0]*16
    for x,i in enumerate(sorted(S)):B[i]=x%3
    for x,j in enumerate(sorted(T)):C[j]=x%3
    for i,c in zip([i for p,q in cycles for i in p],rec['B']):B[i]=c
    for j,c in zip([j for p,q in cycles for j in q],rec['C']):C[j]=c
    return B,C

def terminal(g,J,I,m,k):
    mb=1+(m-1)%3;kb=1+(k-1)%3
    rec=next(v for v in data('terminal.json')if (v['m'],v['k'])==(mb,kb))
    B=[0]*16
    for i,c in zip(I,rec['B']):B[i]=c
    C,E,h=fill_c(g,B,J)
    v=next(v for v in rec['records']if v['error']==E)
    word=v['reserve_word']
    for j in J:C[j]=word%3;word//=3
    A=[i for i,n in enumerate(v['A'])for _ in range(n)]+[0,1,2]*((m-1)//3)
    D=[i for i,n in enumerate(v['D'])for _ in range(n)]+[0,1,2]*((k-1)//3)
    return dict(m=m,n=16,t=7,k=k,A=A,B=B,C=C,D=D)

def solve(g,m,k):
    validate(g)
    if type(m)!=int or type(k)!=int or min(m,k)<1:raise ValueError('Positive outer sizes')
    component=k7_component(g)
    if component:
        B,C=split_middle(g,component);w=outer(g,B,C,m,k)
        return dict(status='YES',method='K7_COMPONENT',witness=w,verification=verify(g,w))
    cols=[{i for i,row in enumerate(g)if j in row}for j in range(16)]
    reps=list({tuple(sorted(v)):j for j,v in enumerate(cols)}.values())
    if len(reps)<6:raise RuntimeError('Compressed enumeration theorem violated')
    best=10**9;choices=[]
    for J in combinations(reps,6):
        s=sum(len(cols[i]&cols[j])for i,j in combinations(J,2))
        if s<best:best=s;choices=[J]
        elif s==best:choices.append(J)
    cases={tuple(v['rows']):v['status']for v in data('closed_cases.json')}
    for J in choices:
        J,r,I=pattern(cols,J)
        status=cases.get(r)
        if status=='EXCLUDED_EXACT_DUAL':continue
        if status=='K7_PLUS_NINE':continue
        if status=='TERMINAL_AWARE':
            w=terminal(g,J,I,m,k);method='OUTER_AWARE_TERMINAL'
        else:
            w=normal(g,J,I,r,m,k);method='UNIFORM_72'
        return dict(status='YES',method=method,witness=w,verification=verify(g,w))
    raise RuntimeError('Minimum-tie dual theorem violated')

if __name__=='__main__':
    import argparse
    p=argparse.ArgumentParser(__doc__)
    p.add_argument('input');p.add_argument('m',type=int);p.add_argument('k',type=int);p.add_argument('output')
    a=p.parse_args()
    g=json.loads(Path(a.input).read_text(encoding='utf-8-sig'))['adjacency']
    Path(a.output).write_text(json.dumps(solve(g,a.m,a.k),indent=2),encoding='utf8')

