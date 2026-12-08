"""A formula for Circ_6(3) and its connected odd covers."""

import json
from pathlib import Path

BETA = [2, 4, 3, 5, 1, 0]
GAMMA = [0, 1, 5, 2, 4, 3]
CORE = [(i, (i+j)%6) for i in range(6) for j in range(3)]


def construct(m, k, copies=1):
    if min(m, k, copies) < 1 or copies % 2 == 0:
        raise ValueError('Require positive outer sizes and a positive odd cover degree')
    if m % 3 or k % 2:
        if k % 3 or m % 2:
            raise ValueError('Require one outer size divisible by 3 and the other even')
        (a, b, c, d), edges = construct(k, m, copies)
        return [d, c, b, a], [(j, i) for i, j in edges]
    x = 6*k+12
    a = [6*(k+3+3*(p+1))-e for p in range(m//3) for e in range(3)]
    b = [3*i for i in BETA]
    c = [x+2*i for i in GAMMA]
    d = [x-1-e-12*l for l in range(k//2) for e in range(2)]
    h = copies//2
    psi = [i//2 if i%2 == 0 else (i+copies)//2 for i in range(copies)]
    layers = [[copies*label for label in a],
              [copies*label+p for label in b for p in psi],
              [copies*label+i-h for label in c for i in range(copies)],
              [copies*label+h for label in d]]
    edges = [(i*copies+v, j*copies+(v+int((i,j)==(0,0)))%copies)
             for i, j in CORE for v in range(copies)]
    return layers, edges


def verify(m, k, copies):
    (a, b, c, d), edges = construct(m, k, copies)
    n = 6*copies
    q = n*(m+k+3)
    labels = a+b+c+d
    assert list(map(len,(a,b,c,d))) == [m,n,n,k]
    assert len(labels) == len(set(labels)) and min(labels) == 0 and max(labels) == q
    assert len(set(edges)) == 3*n
    neighbors = [set() for _ in range(2*n)]
    for i, j in edges:
        neighbors[i].add(n+j)
        neighbors[n+j].add(i)
    assert all(len(adj) == 3 for adj in neighbors)
    seen = {0}
    pending = [0]
    while pending:
        for w in neighbors[pending.pop()]-seen:
            seen.add(w)
            pending.append(w)
    assert len(seen) == 2*n
    weights = [abs(x-y) for x in a for y in b]
    weights += [abs(b[i]-c[j]) for i,j in edges]
    weights += [abs(x-y) for x in c for y in d]
    assert sorted(weights) == list(range(1,q+1))


if __name__ == '__main__':
    counts = 0
    for u in (1, 2, 3, 7, 11):
        for v in (1, 2, 4, 12, 31):
            for s in (1, 3, 5, 9, 21, 101):
                verify(3*u,2*v,s)
                verify(2*v,3*u,s)
                counts += 2
    result = dict(checks=counts, failures=0, example=dict(m=3,k=2,n=6,t=3,labels=construct(3,2)[0]))
    (Path(__file__).parent/'results'/'circulant_6_3_even_outer_validation.json').write_text(
        json.dumps(result, indent=2), encoding='utf-8')
    print(result)
