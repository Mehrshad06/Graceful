"""Construct a balanced no-gap set from a finite, explicit Venn table."""
from itertools import permutations
from pathlib import Path
import json
from search import gap, mask, validate

TABLE=json.loads(Path(__file__).with_name('triple_types.json').read_text(encoding='utf-8'))['canonical_witnesses']
TABLE={tuple(item['cells']):item for item in TABLE}

def canonical_cells(rows, indices):
    n=len(rows)
    for order in permutations(indices):
        cells=[[] for _ in range(7)]
        for column in range(n):
            membership=sum(1<<j for j,i in enumerate(order) if rows[i]>>column&1)
            if membership: cells[membership-1].append(column)
        counts=tuple(map(len,cells))
        if counts in TABLE:
            return cells,TABLE[counts]
    raise AssertionError('The complete triple table must contain this case')

def construct(rows):
    n,t=validate(rows)
    assert t==4
    distinct=list(dict.fromkeys(rows))
    pair=next(((a,b) for i,a in enumerate(distinct) for b in distinct[i+1:]
               if (a&~b).bit_count()>=2),None)
    r=n//2
    if pair is None:
        # All pairwise intersection counts differ by at most one for every T.
        return (1<<r)-1,'pairwise_distance_at_most_one'
    a,b=pair
    if len(distinct)==2:
        # Regularity forces two disjoint K_4,4 components and n=8.
        assert n==8 and a&b==0
        chosen=mask([j for j in range(n) if a>>j&1][:2]+[j for j in range(n) if b>>j&1][:2])
        return chosen,'two_complete_components'
    c=next(row for row in distinct if row not in (a,b))
    indices=[rows.index(x) for x in (a,b,c)]
    cells,item=canonical_cells(rows,indices)
    exceptional_n10=n==10 and tuple(item['cells'])==(3,3,0,3,0,0,1)
    if exceptional_n10:
        common=a&b&c
        assert common.bit_count()==1
        # The common column has degree four, so six rows avoid it.
        c=next(row for row in rows if row&common==0)
        indices=[rows.index(x) for x in (a,b,c)]
        cells,item=canonical_cells(rows,indices)
        assert tuple(item['cells'])!=(3,3,0,3,0,0,1)
    selected=[column for cell,size in zip(cells,item['selected']) for column in cell[:size]]
    occupied=set(column for cell in cells for column in cell)
    outside=[column for column in range(n) if column not in occupied]
    extra=r-len(selected)
    assert 0<=extra<=len(outside)
    chosen=mask(selected+outside[:extra])
    assert chosen.bit_count()==r and gap(rows,chosen)<=1
    return chosen,'exceptional_n10_repaired' if exceptional_n10 else 'venn_table'

def independently_check_table():
    # This enumeration fixes actual sets, rather than solving Venn-count equations.
    from itertools import combinations
    observed=set()
    all_types=set()
    for overlap in range(5):
        a=set(range(4))
        b=set(range(overlap))|set(range(4,8-overlap))
        for c0 in combinations(range(12),4):
            c=set(c0)
            sets=[a,b,c]
            variants=[]
            for order in permutations(range(3)):
                counts=[0]*7
                for column in a|b|c:
                    code=sum(1<<j for j,i in enumerate(order) if column in sets[i])
                    counts[code-1]+=1
                variants.append(tuple(counts))
            all_types.add(tuple(variants[0]))
            if len({frozenset(s) for s in sets})<3: continue
            if max(len(x-y) for x in sets for y in sets)<2: continue
            key=min(variants)
            observed.add(key)
            assert key in TABLE
    assert len(all_types)==81
    assert observed==set(TABLE) and len(observed)==23
    for key,item in TABLE.items():
        selected=item['selected']
        assert all(0<=x<=cap for x,cap in zip(selected,key))
        counts=[sum(selected[code-1] for code in range(1,8) if code>>j&1) for j in range(3)]
        assert sorted(counts)==[1,2,3]
        if key==(3,3,0,3,0,0,1):
            assert sum(selected)==4
        else:
            assert sum(selected)==sum(key)//2
    return {'ordered_venn_types':len(all_types),'relevant_canonical_types':len(observed)}
