"""Construct the finite residual sets and the 21 small witnesses."""
from solve5 import *
from extend import extensions,remove
from deeper import signature,nextlevel
from compressed import weights
from small import small

def levels():
    six = sorted(residual())
    signatures = {signature(r,6) for r in six}
    seven = [y for r in six for y in extensions(r,6)
             if all(signature(remove(y,j),6) in signatures for j in range(6))]
    eight = nextlevel(seven,7)
    nine = nextlevel(eight,8)
    print('Residual representatives',list(map(len,[six,seven,eight,nine])))
    assert not nine
    return six,seven,eight

def compressed_inputs():
    for a,rows in small():
        yield tuple(sum(1<<j for j in row) for row in rows),a
    for k,patterns in enumerate(levels(),6):
        for r in patterns:
            for a in weights(r,k):
                yield r,a

def expand(r,a):
    return [[i for j,w in enumerate(a) if x>>j&1 for i in range(sum(a[:j]),sum(a[:j+1]))] for x in r]

def complement(g):
    return [sorted(set(range(len(g)))-set(row)) for row in g]

def witness(g):
    n,t = validate(g,1,1)
    b = [i for i,c in enumerate(canonical(n)) for _ in range(c)]
    c = b.copy()
    rng = Random(47)
    goal = tuple(n*t//3+(n*t%3)*(i==0) for i in range(3))
    for _ in range(10000):
        rng.shuffle(b)
        rng.shuffle(c)
        if contribution([histogram([c[j]for j in row]) for row in g],b)==goal:
            return b,c
    raise ValueError(g)

if __name__=='__main__':
    data = []
    for r,a in compressed_inputs():
        g = expand(r,a)
        data.append(dict(rows=r,weights=a,labels=[witness(g),witness(complement(g))]))
    print(len(data))
    Path('small.json').write_text(json.dumps(data),encoding='utf8')
