"""Construct additive 3-cordial labels for degree 7 and its bipartite complement."""
from pathlib import Path
from itertools import permutations, combinations, product
from functools import lru_cache
from random import Random
import sys, json

HERE = Path(__file__).resolve().parent
CERT = HERE if (HERE / 'small.json').exists() else HERE.parents[1] / '03_certificates' / 'degree7_closure'
sys.path.insert(0, str(HERE.parent / 'continuation_20261216_unrestricted_outer'))
from exact_ala import validate, verify, decide
from finish_core import complete
from core_completion import canonical

WORDS = sorted(set(permutations((0,0,1,1,2,2))))
def norm(e):
    return sum(v*v for v in e)

def moment(x):
    return (x[1]-x[2]) % 3

ERRORS = [(i,j,-i-j) for i,j in product(range(-9,10),repeat=2)
          if norm((i,j,-i-j)) <= 98]

def contribution(profiles, word):
    return tuple(sum(h[(i-x)%3] for h,x in zip(profiles,word)) for i in range(3))

def histogram(values):
    return tuple(values.count(i) for i in range(3))

@lru_cache(None)
def covers(profiles,limit):
    m = sum(map(moment,profiles)) % 3
    possible = {contribution(profiles,w) for w in WORDS}
    return all(tuple(x+14 for x in e) in possible for e in ERRORS if moment(e)==m and norm(e)<=limit)

def balanced_words(n):
    cap = canonical(n)
    for zero in combinations(range(n),cap[0]):
        rest = sorted(set(range(n))-set(zero))
        for one in combinations(rest,cap[1]):
            yield [0 if i in zero else 1 if i in one else 2 for i in range(n)]

@lru_cache(None)
def compressed_table():
    return {(tuple(r['weights']),tuple(r['rows'])):r['labels']
            for r in json.loads((CERT/'small.json').read_text())}

def small_pair(cols,comp):
    groups = {}
    for j,h in enumerate(cols):
        groups.setdefault(tuple(sorted(h)),[]).append(j)
    groups = list(groups.values())
    for order in permutations(groups):
        weights = tuple(map(len,order))
        if weights!=tuple(sorted(weights)):
            continue
        rows = sorted((sum(1<<j for j,g in enumerate(order) if i in cols[g[0]]),i)
                      for i in range(len(cols)))
        key = (weights,tuple(x for x,i in rows))
        if key not in compressed_table():
            continue
        b,c = compressed_table()[key][int(comp)]
        B,C = [None]*len(cols),[None]*len(cols)
        for (_,i),x in zip(rows,b):
            B[i] = x
        for j,x in zip([j for g in order for j in g],c):
            C[j] = x
        return B,C
    raise RuntimeError('Missing compressed input')

def improve(cols,reps):
    # Stop at a local minimum of the sum of pair intersections.
    J = list(reps[:6])
    while True:
        changed = False
        for i,c in enumerate(J):
            def cost(d):
                return sum(len(cols[d] & cols[h]) for h in J if h!=c)
            better = next((j for j in reps if j not in J and cost(j)<cost(c)),None)
            if better is not None:
                J[i] = better
                changed = True
                break
        if not changed:
            return J

def select(cols):
    reps = list({tuple(sorted(v)):j for j,v in enumerate(cols)}.values())
    if len(reps)<6:
        return None
    J = improve(cols,reps)
    def key(p):
        return tuple(len(cols[p[i]] & cols[p[j]]) for j in range(6) for i in range(j))
    J = max(permutations(J),key=key)
    masks = sorted((sum(1<<j for j,c in enumerate(J) if i in cols[c]),i)
                   for i in set.union(*(cols[c] for c in J)))
    return J,tuple(x for x,i in masks),[i for x,i in masks]

def remap(b,n):
    cap = canonical(n)
    sigma = next(p for p in permutations(range(3)) if all(b.count(i)<=cap[p[i]] for i in range(3)))
    return [sigma[i] for i in b]

SPECIAL = (15,23,27,29,30,31,31,31)+(32,)*7

@lru_cache(None)
def repairs():
    out = {}
    for j in range(96):
        for line in (CERT/'threshold'/f'{j}.txt').read_text().splitlines():
            m,a,b,*r = line.split()
            out.setdefault(tuple(map(int,r)),[]).append((int(m),a,b))
    return out

def search(r,n):
    local = [[i for i,x in enumerate(r) if x>>j&1] for j in range(6)]
    if n>=27 and r in repairs():
        for m,a,b in repairs()[r]:
            if b=='-' and n>=m:
                yield remap(list(map(int,a)),n)
                return
            if b!='-' and n==m:
                for w in (a,b):
                    yield remap(list(map(int,w)),n)
                return
        raise RuntimeError('Missing repair')
    def trials():
        rng=Random(175)
        u=len(r)
        b=[i%3 for i in range(u)]
        for _ in range(1200):
            rng.shuffle(b)
            yield b
        yield from balanced_words(u)
    for b in trials():
        T = tuple(sorted(histogram([b[i] for i in g]) for g in local))
        if n>=27 and any(sum(h[i] for h in T)%7==0 for i in range(3)):
            continue
        if covers(T,50 if n<=15 else 72):
            yield remap(b,n)
            return

@lru_cache(None)
def triple(T):
    V = {tuple(x-7 for x in contribution(T,p)) for p in permutations((0,1,2))}
    worst = max(min(norm([x-y for x,y in zip(e,v)]) for v in V) for e in ERRORS)
    return min(map(norm,V)),worst

def arrange(H,rest,s):
    # Only needed when the local certificate has radius squared 72.
    groups = {}
    for j in rest:
        groups.setdefault(H[j],[]).append(j)
    from itertools import combinations_with_replacement
    for T in combinations_with_replacement(sorted(groups),3):
        if all(T.count(h)<=len(groups[h]) for h in T) and triple(T)[1]<=72:
            last = [groups[h].pop() for h in T]
            return [j for j in rest if j not in last]+last
    if all(triple(tuple(sorted(H[i] for i in rest[j:j+3])))[0]<=72 for j in range(s,len(rest),3)):
        return rest
    return None

def middle(adj):
    n,t = validate(adj,1,1)
    comp = t!=7
    cols = [set() for _ in adj]
    for i,row in enumerate(adj):
        for j in row:
            cols[j].add(i)
    if comp:
        cols = [set(range(n))-h for h in cols]
    selected = select(cols)
    if selected is None:
        return small_pair(cols,comp)
    J,r,I = selected
    if n==27 and tuple(r)==tuple(data_special()['rows']):
        return zero_pair_middle(adj,J,I,comp)
    if r==SPECIAL and n==15:
        return small_pair(cols,comp)
    s = n%3
    for b in search(r,n):
        B = [None]*n
        for i,x in zip(I+sorted(set(range(n))-set(I)),b):
            B[i] = x
        free = iter([i for i,c in enumerate(canonical(n)) for _ in range(c-B.count(i))])
        B = [next(free) if v is None else v for v in B]
        H = [histogram([B[i] for i in h]) for h in cols]
        rest = [j for j in range(n) if j not in J]
        if n>=27:
            rest = arrange(H,rest,s)
        if rest is not None:
            break
    else:
        raise RuntimeError('Inconsistent local certificate')
    C = [None]*n
    a = int(s!=0)-n*t%3 if comp else s
    E = [(7*s-a)//3+a*(i==0) for i in range(3)]
    def step(ids,labels):
        profiles = [H[i] for i in ids]
        def diff(w):
            return [x-y for x,y in zip(E,contribution(profiles,w))]
        word = min(permutations(labels),key=lambda w:norm(diff(w)))
        for j,x in zip(ids,word):
            C[j] = x
        E[:] = diff(word)
        assert norm(E)<=98
    step(rest[:s],[(),(0,),(1,2)][s])
    for j in range(s,len(rest),3):
        E = [x+7 for x in E]
        step(rest[j:j+3],(0,1,2))
    w = next(w for w in WORDS if contribution([H[i] for i in J],w)==tuple(x+14 for x in E))
    for j,x in zip(J,w):
        C[j] = x
    return B,C



@lru_cache(None)
def data_special():
    return json.loads((CERT/'special27.json').read_text(encoding='utf8'))

def pairings(v):
    if not v:
        yield []
    else:
        for j in range(1,len(v)):
            for p in pairings(v[1:j]+v[j+1:]):
                yield [(v[0],v[j])]+p

def zero_pair_middle(adj,J,I,comp):
    n=27
    working=[set(range(n))-set(r)if comp else set(r)for r in adj]
    zero=sorted(set(range(n))-set(I))
    assert len(zero)==6
    pairs=next(p for p in pairings(zero)if all(working[a]!=working[b]for a,b in p))
    B=[None]*n
    for i,c in zip(I,data_special()['B_local']):B[i]=c
    for c,p in enumerate(pairs):
        for i in p:B[i]=c
    assert [B.count(i)for i in range(3)]==[9,9,9]
    h=[histogram([B[i]for i,row in enumerate(working)if j in row])for j in range(n)]
    rest=[j for j in range(n)if j not in J]
    assert all(sum(j in working[i]for i in zero)==2 for j in rest)
    rest=arrange(h,rest,0)
    assert rest is not None
    C=[None]*n;E=[0]*3
    for start in range(0,len(rest),3):
        ids=rest[start:start+3];E=[v+7 for v in E]
        def error(w):return [x-y for x,y in zip(E,contribution([h[i]for i in ids],w))]
        w=min(permutations((0,1,2)),key=lambda w:norm(error(w)))
        E=error(w)
        for i,c in zip(ids,w):C[i]=c
    assert norm(E)<=72
    w=next(w for w in WORDS if contribution([h[i]for i in J],w)==tuple(14+x for x in E))
    for i,c in zip(J,w):C[i]=c
    return B,C


def solve(adj,m,k):
    n,t = validate(adj,m,k)
    if n<27 or 7 not in (t,n-t):
        raise ValueError('Outside the independently certified n>=27 domain')
    w=complete(n,t,*middle(adj),m,k)
    return dict(status='YES',witness=w,verification=verify(adj,w))

if __name__=='__main__':
    src,m,k,out = sys.argv[1:]
    adj = json.loads(Path(src).read_text(encoding='utf-8-sig'))['adjacency']
    Path(out).write_text(json.dumps(solve(adj,int(m),int(k)),indent=2),encoding='utf8')


