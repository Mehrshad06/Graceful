from certificates import *
from itertools import combinations_with_replacement
if not __debug__:
    raise RuntimeError('Run with assertions enabled')

def bounds():
    H=[h for h in product(range(6),repeat=3) if sum(h)==5]
    stats=[]
    for w,a in [((0,),2),((0,),-1),((1,2),1),((0,1,2),0)]:
        goal=[(5*len(w)-a)//3+a*(i==0) for i in range(3)]
        stats.append(max(min(norm([x-y for x,y in zip(goal,contribution(T,p))])
                             for p in permutations(w))
                         for T in combinations_with_replacement(H,len(w))))
    assert stats==[26,24,26,50]
    print('Step bounds',stats,'errors',[sum(moment(x)==i for x in ERRORS) for i in range(3)])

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
    g=[set((i+j)%n for j in range(5)) for i in range(n)]
    for _ in range(12*n):
        i,j=rng.sample(range(n),2)
        x,y=rng.choice(sorted(g[i])),rng.choice(sorted(g[j]))
        if x not in g[j] and y not in g[i]:
            g[i]^={x,y}
            g[j]^={x,y}
    return shuffled(g)

if __name__=='__main__':
    bounds()
    records=json.loads((CERT/'small.json').read_text())
    assert [(tuple(p['rows']),tuple(p['weights'])) for p in records]==list(compressed_inputs())
    for rec in records:
        g=expand(rec['rows'],rec['weights'])
        for h,pair in zip((g,complement(g)),rec['labels']):
            check(h,pair)
            f=shuffled(h)
            check(f,middle(f))
    print('Compressed witnesses and permutations',len(records),walks)
    for n in range(5,11):
        g=random_graph(n)
        for h in ([g,complement(g)] if n>5 else [g]):
            for m,k in product(range(1,4),repeat=2):
                verify(h,solve(h,m,k)['witness'])
                walks+=1
    for n in [*range(11,41),101,302,609,610]:
        g=random_graph(n)
        for h in (g,complement(g)):
            check(h,middle(h))
            verify(h,solve(h,7,11)['witness'])
            walks+=1
    print('PASS total full walks',walks)

