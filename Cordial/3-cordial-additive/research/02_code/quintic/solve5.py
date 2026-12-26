"""Construct additive 3-cordial labels for degree 5 and its bipartite complement."""
from pathlib import Path
from itertools import permutations, combinations, product
from functools import lru_cache
from random import Random
import sys, json

HERE = Path(__file__).resolve().parent
CERT = HERE if (HERE / 'hard.txt').exists() else HERE.parents[1] / '03_certificates' / HERE.name
sys.path.insert(0, str(HERE.parent / 'continuation_20261216_unrestricted_outer'))
from exact_ala import validate, verify, decide
from finish_core import complete
from core_completion import canonical

WORDS = sorted(set(permutations((0,0,1,1,2,2))))
def norm(e):
    return sum(v*v for v in e)

def moment(x):
    return (x[1]-x[2]) % 3

ERRORS = [(i,j,-i-j) for i,j in product(range(-7,8),repeat=2)
          if norm((i,j,-i-j)) <= 50]

def contribution(profiles, word):
    return tuple(sum(h[(i-x)%3] for h,x in zip(profiles,word)) for i in range(3))

def histogram(values):
    return tuple(values.count(i) for i in range(3))

@lru_cache(None)
def covers(profiles):
    m = sum(map(moment,profiles)) % 3
    possible = {contribution(profiles,w) for w in WORDS}
    return all(tuple(x+10 for x in e) in possible for e in ERRORS if moment(e)==m)

@lru_cache(None)
def residual():
    return {tuple(map(int,s.split())) for s in (CERT/'hard.txt').read_text().splitlines()}

def ordered(cols,J):
    def score(p):
        return tuple(len(cols[p[i]] & cols[p[j]]) for j in range(6) for i in range(j))
    p = max(permutations(J),key=score)
    rows = sorted((sum(1<<j for j,c in enumerate(p) if i in cols[c]),i)
                  for i in set.union(*(cols[c] for c in p)))
    return p,tuple(x for x,i in rows),[i for x,i in rows]

def balanced_words(n):
    cap = canonical(n)
    for zero in combinations(range(n),cap[0]):
        rest = sorted(set(range(n))-set(zero))
        for one in combinations(rest,cap[1]):
            yield [0 if i in zero else 1 if i in one else 2 for i in range(n)]

def choose(cols):
    reps = list({tuple(sorted(h)):j for j,h in enumerate(cols)}.values())
    for J in combinations(reps[:9],6):
        p,r,I = ordered(cols,J)
        if r in residual():
            continue
        n = max(11,len(I))
        local = [[i for i,x in enumerate(r) if x>>j&1] for j in range(6)]
        def trials():
            rng = Random(5)
            b = [v for v,c in enumerate(canonical(n)) for _ in range(c)]
            for _ in range(150):
                rng.shuffle(b)
                yield b
            yield from balanced_words(n)
        for b in trials():
            H = tuple(sorted(histogram([b[i] for i in col]) for col in local))
            if covers(H):
                B = [None]*len(cols)
                for i,x in zip(I,b):
                    B[i] = x
                cap = canonical(len(B))
                sigma = next(q for q in permutations(range(3)) if all(B.count(i)<=cap[q[i]] for i in range(3)))
                B = [sigma[x] if x is not None else None for x in B]
                free = iter([i for i,c in enumerate(canonical(len(B))) for _ in range(c-B.count(i))])
                return p,[next(free) if v is None else v for v in B]
        raise RuntimeError('Local certificate inconsistent')
    return None

def small_pair(cols,comp):
    groups = {}
    for j,h in enumerate(cols):
        groups.setdefault(tuple(sorted(h)),[]).append(j)
    groups = list(groups.values())
    for entry in json.loads((CERT/'small.json').read_text()):
        weights = entry['weights']
        if sorted(map(len,groups))!=sorted(weights):
            continue
        for order in permutations(groups):
            if list(map(len,order))!=weights:
                continue
            rows = sorted((sum(1<<j for j,g in enumerate(order) if i in cols[g[0]]),i)
                          for i in range(len(cols)))
            if [x for x,i in rows]!=entry['rows']:
                continue
            b,c = entry['labels'][int(comp)]
            B,C = [None]*len(cols),[None]*len(cols)
            for (_,i),x in zip(rows,b):
                B[i] = x
            for j,x in zip([j for g in order for j in g],c):
                C[j] = x
            return B,C
    raise RuntimeError('Missing compressed input')

def middle(adj):
    n,t = validate(adj,1,1)
    comp = t!=5
    cols = [set() for _ in adj]
    for i,row in enumerate(adj):
        for j in row:
            cols[j].add(i)
    if comp:
        cols = [set(range(n))-h for h in cols]
    selected = choose(cols)
    if selected is None:
        return small_pair(cols,comp)
    J,B = selected
    H = [histogram([B[i] for i in h]) for h in cols]
    C = [None]*n
    s = n%3
    a = int(bool(s))-n*t%3 if comp else n*t%3
    rest = [j for j in range(n) if j not in J]
    E = [(5*s-a)//3+a*(i==0) for i in range(3)]
    def step(ids,labels):
        profiles = [H[i] for i in ids]
        def diff(w):
            return [x-y for x,y in zip(E,contribution(profiles,w))]
        w = min(permutations(labels),key=lambda w:norm(diff(w)))
        for j,x in zip(ids,w):
            C[j] = x
        E[:] = diff(w)
        assert norm(E)<=50
    step(rest[:s],[(),(0,),(1,2)][s])
    for j in range(s,len(rest),3):
        E = [x+5 for x in E]
        step(rest[j:j+3],(0,1,2))
    w = next(w for w in WORDS if contribution([H[i] for i in J],w)==tuple(x+10 for x in E))
    for j,x in zip(J,w):
        C[j] = x
    return B,C

def tiny(adj):
    n,t = validate(adj,1,1)
    target = tuple(n*t//3+(n*t%3)*(i==0) for i in range(3))
    words = list(balanced_words(n))
    for c in words:
        H = [histogram([c[j] for j in row]) for row in adj]
        for b in words:
            if contribution(H,b)==target:
                return b,c

def solve(adj,m,k):
    n,t = validate(adj,m,k)
    if 5 not in (t,n-t):
        return {'status':'UNKNOWN','reason':'outside chapter 22'}
    pair = middle(adj) if n>=11 else tiny(adj)
    if pair:
        w = complete(n,t,*pair,m,k)
    else:
        seed = decide(adj,1+(m-1)%3,1+(k-1)%3)
        w = seed['witness']
        for key,size in [('A',m),('D',k)]:
            w[key] += [0,1,2]*((size-1)//3)
        w.update(m=m,k=k)
    return dict(status='YES',witness=w,verification=verify(adj,w))

if __name__=='__main__':
    src,m,k,out = sys.argv[1:]
    adj = json.loads(Path(src).read_text(encoding='utf-8-sig'))['adjacency']
    Path(out).write_text(json.dumps(solve(adj,int(m),int(k)),indent=2),encoding='utf8')


