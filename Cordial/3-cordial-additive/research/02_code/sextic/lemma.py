"""Exact finite checks for the one-triple correction and residual cases."""
from solve6 import *
from itertools import combinations_with_replacement as multiset
from collections import Counter
if not __debug__: raise RuntimeError('Assertions must be enabled')

def classify():
    H = [h for h in product(range(7),repeat=3) if sum(h)==6]
    for p in (4,5,6):
        A = [h for h in H if max(h)<=p]
        print('Bound',p,max(triple(T)[0] for T in multiset(A,3)))
    for s,w in [(1,(0,)),(2,(1,2))]:
        print('Tail',s,max(min(norm([x-2*s for x in contribution(T,v)])
                   for v in permutations(w)) for T in multiset(H,s)))
    def no_fix(T):
        return triple(tuple(sorted(T)))[1]>50
    def walk(S,A):
        yield S
        for i,x in enumerate(A):
            yield from walk(S+[x],[y for y in A[i+1:] if all(no_fix((x,y,h)) for h in S)])
    z=(0,0,6)
    support=list(walk([z],[h for h in H if h!=z]))
    maximal=[c for c in support if not any(set(c)<set(d) for d in support)]
    print('Maximal supports',Counter(map(len,maximal)))
    assert all(triple(T)[0]<=50 or z in T or (6,0,0) in T or (0,6,0) in T for T in multiset(H,3))
    for c in maximal:
        if len(c)==2:
            assert not no_fix((z,z,c[1])) and not no_fix((z,c[1],c[1]))
        elif len(c)==3:
            assert max(triple(T)[0] for T in multiset(c,3))<=50
        else:
            assert len(c)==4 and sum(max(h)==6 for h in c)==3
            assert any(all(h[i] in (0,6) for h in c)for i in range(3))
    return maximal

def slack(r,n):
    c=[set(i for i,x in enumerate(r) if x>>j&1)for j in range(6)]
    l=[sum(len(v&w)for w in c)-6 for v in c]
    d=[min(6-r[i].bit_count()for i in v) for v in c]
    return min(150-sum(l)-(n-7)*l[i]+sum(d[j]*max(0,l[i]-6-l[j]+len(c[i]&c[j]))
               for j in range(6) if i!=j) for i in range(6))

def residual():
    rows = [tuple(map(int,line.split())) for line in (CERT/'replay.txt').read_text(encoding='utf-8-sig').splitlines()[1:] if line.strip()]
    assert len(rows)==18 and CROSS in rows and SPECIAL in rows
    stats=Counter()
    for r in rows:
        if r==CROSS:
            a,b=list(search(r,18))
            assert all(0<sum(i==x and j==y for i,j in zip(a,b))<6 for x,y in product(range(3),repeat=2))
            assert any(line.startswith('19 ') and tuple(map(int,line.split()[3:]))==r for line in (CERT/'repair.txt').read_text().splitlines())
            continue
        assert slack(r,16)<0
        for n in range(len(r),16):
            if slack(r,n)<0:continue
            if r==SPECIAL:
                assert n==13 and slack(r,n)==0
                continue
            colors=next(search(r,n))
            assert all(colors.count(i)<=canonical(n)[i]for i in range(3))
            stats[n]+=1
    print('Residual local tests by n',stats)
if __name__=='__main__':
    classify()
    residual()
    print('PASS')

