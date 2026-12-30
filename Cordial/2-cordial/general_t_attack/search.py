"""Deterministic no-gap stress tests; every negative is exhaustively certified."""
from itertools import combinations
from pathlib import Path
from collections import Counter
import json
import random
import time

ROOT = Path(__file__).resolve().parent
RNG = random.Random(2026123001)

def mask(items):
    return sum(1 << i for i in items)

def validate(rows):
    n = len(rows)
    t = rows[0].bit_count()
    assert all(0 <= row < 1 << n and row.bit_count() == t for row in rows)
    assert all(sum(row >> j & 1 for row in rows) == t for j in range(n))
    return n, t

def gap(rows, selection):
    support = sorted({(row & selection).bit_count() for row in rows})
    return max((b-a for a,b in zip(support,support[1:])), default=0)

def find(rows, r):
    n = len(rows)
    # Random trials accelerate positive cases; negatives always enumerate all subsets.
    for _ in range(128):
        selection = mask(RNG.sample(range(n),r))
        if gap(rows, selection) <= 1:
            return selection, False
    best = None
    for choice in combinations(range(n),r):
        selection = mask(choice)
        if gap(rows, selection) <= 1:
            return selection, True
        candidate = (gap(rows,selection),selection)
        if best is None or candidate < best:
            best = candidate
    return None, best

def complement(rows):
    full = (1 << len(rows))-1
    return [full ^ row for row in rows]

def circulant(n, offsets):
    return [mask((i+j)%n for j in offsets) for i in range(n)]

def switched(n,t):
    rows = [set((i+j)%n for j in range(t)) for i in range(n)]
    for _ in range(40*n*t):
        a,b = RNG.sample(range(n),2)
        c,d = RNG.choice(tuple(sorted(rows[a]))),RNG.choice(tuple(sorted(rows[b])))
        if c != d and d not in rows[a] and c not in rows[b]:
            rows[a].remove(c); rows[a].add(d)
            rows[b].remove(d); rows[b].add(c)
    return [mask(row) for row in rows]

def union(blocks):
    result=[]
    shift=0
    for block in blocks:
        result.extend(row << shift for row in block)
        shift += len(block)
    return result

def projective(q):
    vectors=[v for v in __import__('itertools').product(range(q),repeat=3)
             if any(v) and next(x for x in v if x) == 1]
    # q is prime in the tested planes; normalize first nonzero coordinate.
    rows=[mask(j for j,w in enumerate(vectors) if sum(a*b for a,b in zip(v,w))%q==0)
          for v in vectors]
    assert len(rows)==q*q+q+1
    assert all((rows[i]&rows[j]).bit_count()==1 for i in range(len(rows)) for j in range(i))
    return rows

def hypercube(d):
    left=[x for x in range(1<<d) if x.bit_count()%2==0]
    right=[x for x in range(1<<d) if x.bit_count()%2==1]
    index={x:i for i,x in enumerate(right)}
    return [mask(index[x^(1<<j)] for j in range(d)) for x in left]

def fixtures():
    for q in (2,3):
        rows=projective(q)
        yield f'PG(2,{q})', rows
        yield f'complement_PG(2,{q})', complement(rows)
    rows=circulant(11,[1,3,4,5,9])
    assert all((rows[i]&rows[j]).bit_count()==2 for i in range(11) for j in range(i))
    yield 'BIBD(11,5,2)',rows
    yield 'BIBD(11,6,3)',complement(rows)
    rows=[mask(j-1 for j in range(1,16) if (i&j).bit_count()%2==0) for i in range(1,16)]
    assert all((rows[i]&rows[j]).bit_count()==3 for i in range(15) for j in range(i))
    yield 'BIBD(15,7,3)',rows
    yield 'BIBD(15,8,4)',complement(rows)
    for d in range(2,7):
        yield f'Q_{d}',hypercube(d)
    for n in range(7,17):
        for t in range(1,n//2+1):
            for a in range(t,n-t+1):
                # Both blocks have the same degree; varying degrees would break regularity.
                rows=union([circulant(a,range(t)),circulant(n-a,range(t))])
                yield f'disconnected_{n}_{t}_{a}',rows
            if n%t==0:
                yield f'complete_union_{n}_{t}',union([circulant(t,range(t))]*(n//t))
    # Blow up both sides of cycles or arbitrary regular bipartite base graphs.
    for base_n in range(3,9):
        for scale in (2,3):
            if base_n*scale>20: continue
            for degree in (2,3):
                base=circulant(base_n,range(degree))
                rows=[]
                for row in base:
                    expanded=mask(j*scale+k for j in range(base_n) if row>>j&1 for k in range(scale))
                    rows.extend([expanded]*scale)
                yield f'blowup_{base_n}_{degree}_{scale}',rows

def main():
    started=time.time()
    records=[]
    failures=[]
    def test(name, rows):
        n,t=validate(rows)
        record={'name':name,'n':n,'t':t,'rows':rows,'tests':[]}
        for r in sorted({n//2,n//2-1}):
            selected,detail=find(rows,r)
            if selected is None:
                fail={'name':name,'n':n,'t':t,'r':r,'rows':rows,'best_gap':detail[0],
                      'best_T':detail[1],'exhaustive':True}
                failures.append(fail)
                print('COUNTEREXAMPLE',json.dumps(fail),flush=True)
            else:
                assert gap(complement(rows),selected)<=1
            record['tests'].append({'r':r,'T':selected})
        records.append(record)
    for name,rows in fixtures():
        test(name,rows)
    print('fixtures',len(records),'failures',len(failures),flush=True)
    for n in range(8,21):
        for t in range(4,n-3):
            for rep in range(40):
                test(f'random_{n}_{t}_{rep}',switched(n,t))
        print('random n',n,'graphs',len(records),'failures',len(failures),flush=True)
    output={'seed':2026123001,'graphs':len(records),'failures':failures,'records':records,
            'seconds':time.time()-started,'status':'COUNTEREXAMPLE' if failures else 'NO_COUNTEREXAMPLE_IN_TESTS'}
    (ROOT/'stress_results.json').write_text(json.dumps(output,indent=2),encoding='utf-8')
    print(json.dumps({k:v for k,v in output.items() if k not in ('records','failures')}),flush=True)

if __name__=='__main__':
    main()
