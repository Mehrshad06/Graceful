"""A second, connected degree-four core on eight vertices per side."""

import json
from pathlib import Path
from circulant_8_4_outer import construct as circulant_labels

NEIGHBORS = ((0,1,2,3), (0,1,6,7), (2,3,4,5), (0,1,6,7),
             (2,3,4,5), (0,1,6,7), (2,3,4,5), (4,5,6,7))
EDGES = tuple((i,j) for i,row in enumerate(NEIGHBORS) for j in row)


def construct(m,k):
    if min(m,k)<1:raise ValueError('Require positive outer sizes')
    if m%4==0:return circulant_labels(m,k), EDGES
    if k%4==0:
        a,b,c,d=circulant_labels(k,m)
        return [d,c,b,a],tuple((j,i) for i,j in EDGES)
    raise ValueError('An outer size must be divisible by 4')


def verify(m,k):
    (a,b,c,d),edges=construct(m,k)
    q=8*(m+k+4)
    assert len(set(a+b+c+d))==m+k+16 and min(a+b+c+d)==0 and max(a+b+c+d)==q
    assert len(set(edges))==32
    adjacency = [set() for _ in range(16)]
    for i,j in edges:
        adjacency[i].add(j+8)
        adjacency[j+8].add(i)
    assert all(len(row)==4 for row in adjacency)
    reached={0}; pending=[0]
    while pending:
        for node in adjacency[pending.pop()]-reached:
            reached.add(node);pending.append(node)
    assert len(reached)==16
    diffs=[abs(x-y) for x in a for y in b]+[abs(b[i]-c[j]) for i,j in edges]+[abs(x-y) for x in c for y in d]
    assert sorted(diffs)==list(range(1,q+1))


if __name__=='__main__':
    count=0
    for u in (1,2,5,29):
        for v in (1,2,3,5,17,100,1000):
            for m,k in ((4*u,v),(v,4*u)):
                verify(m,k);count+=1
    output=Path(__file__).parent/'results'/'noncirculant_8_4_outer_validation.json'
    output.write_text(json.dumps(dict(checks=count,failures=0,neighbors=NEIGHBORS,example=construct(4,1)[0]),indent=2),encoding='utf-8')
    print(count)
