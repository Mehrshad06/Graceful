from certificates import *
from itertools import combinations_with_replacement
if not __debug__:
    raise RuntimeError('Run with assertions enabled')

walks=0
def check(g,pair):
    global walks
    n,t=validate(g,1,1)
    B,C=pair
    assert histogram(B)==histogram(C)==canonical(n)
    edges=[0]*3
    for i,row in enumerate(g):
        for j in row:
            edges[(B[i]+C[j])%3]+=1
    assert edges==[n*t//3+(i==0)*(n*t%3) for i in range(3)]
    for m,k in product(range(1,4),repeat=2):
        verify(g,complete(n,t,B,C,m,k))
        walks+=1

rng=Random(987)
def shuffled(g):
    p=list(range(len(g)))
    rng.shuffle(p)
    h=[sorted(p[i] for i in row) for row in g]
    rng.shuffle(h)
    return h

def random_graph(n):
    g=[set((i+j)%n for j in range(6)) for i in range(n)]
    for _ in range(12*n):
        i,j=rng.sample(range(n),2)
        x,y=rng.choice(sorted(g[i])),rng.choice(sorted(g[j]))
        if x not in g[j] and y not in g[i]:
            g[i]^={x,y}
            g[j]^={x,y}
    return shuffled(g)

if __name__=='__main__':

    records=json.loads((CERT/'small.json').read_text())
    assert [(tuple(p['rows']),tuple(p['weights'])) for p in records]==list(compressed_inputs())
    for rec in records:
        g=expand(rec['rows'],rec['weights'])
        for h,pair in zip((g,complement(g)),rec['labels']):
            check(h,pair)
            f=shuffled(h)
            check(f,middle(f))
    print('Compressed witnesses and permutations',len(records),walks)
    for n in range(6,12):
        g=random_graph(n)
        for h in ([g,complement(g)] if n>6 else [g]):
            for m,k in product(range(1,4),repeat=2):
                verify(h,solve(h,m,k)['witness'])
                walks+=1
    for n in [*range(12,41),101,302,1085,1086]:
        g=random_graph(n)
        for h in (g,complement(g)):
            check(h,middle(h))
            verify(h,solve(h,7,11)['witness'])
            walks+=1
    print('PASS total full walks',walks)

