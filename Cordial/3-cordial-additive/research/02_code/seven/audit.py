"""Check the two exceptions, tail bounds and the degree-seven correction lemma."""
from solve7 import *
from itertools import combinations_with_replacement as multiset
from collections import Counter
if not __debug__:raise RuntimeError('Enable assertions')

def exceptional():
    rows = ((15,)*6+(17,18,36,40)+(48,)*5,SPECIAL)
    for i,r in enumerate(rows):
        cols = [set(j for j,x in enumerate(r) if x>>k&1)for k in range(6)]
        costs = [sum(len(x&y) for y in cols)-7 for x in cols]
        candidates=[]
        for p in combinations(range(15),7):
            x=set(p)
            if x in cols or all(sum(len(x&h) for h in cols if h!=c)>=cost for c,cost in zip(cols,costs)):
                candidates.append(x)
        print('Possible extra columns',len(candidates))
        if i==0:
            assert max(len(x&set(range(6,10)))for x in candidates)<=2
            assert sum(7-r[j].bit_count()for j in range(6,10))>2*9
        else:
            assert all(x==cols[5] or not x&cols[5] for x in candidates)

def lemma():
    H=[p for p in product(range(8),repeat=3)if sum(p)==7]
    for c in (5,7):
        L=[p for p in H if max(p)<=c]
        print('Triple bound',c,max(triple(t)[0]for t in multiset(L,3)))
        for s,a in [(1,1),(2,2),(2,-1)]:
            w=(0,) if s==1 else (1,2)
            bound=max(min(norm([x-(7*s-a)//3-a*(i==0) for i,x in enumerate(contribution(t,p))])
                       for p in permutations(w))for t in multiset(L,s))
            assert bound<=(50 if c==5 else 72)
            print('Tail',c,s,a,bound)
    assert max(triple(t)[0]for t in multiset([h for h in H if max(h)<7],3))<=72
    def bad(t):
        return triple(tuple(sorted(t)))[1]>72
    def walk(S,A):
        yield S
        for i,x in enumerate(A):
            yield from walk(S+[x],[y for y in A[i+1:] if all(bad((x,y,h)) for h in S)])
    z=(0,0,7)
    support=list(walk([z],[x for x in H if x!=z]))
    print('Distinct supports',Counter(map(len,support)))
    cases=[]
    for c in support:
        if any(all(h[i] in (0,7) for h in c) for i in range(3)):continue
        if max(triple(tuple(sorted(t)))[0]for t in multiset(c,3))<=72:continue
        assert len(c)==3
        assert all(any(not bad((x,x,y)) for y in c if x!=y)for x in c[1:])
        cases.append(c)
    assert len(cases)==4
    print('Exceptions requiring singleton types',cases)
if __name__=='__main__':
    exceptional()
    lemma()
    print('PASS')
