"""Independent checks of the new quartic construction and n-4 witnesses."""
from collections import Counter
from itertools import combinations
from pathlib import Path
import json
from search import complement, circulant, gap, mask, switched, union, validate
from verify import recount, recover
from quartic_construct import construct, independently_check_table

ROOT=Path(__file__).resolve().parent

def small_all(n):
    options=[mask(c) for c in combinations(range(n),4)]
    def visit(rows,degrees):
        if len(rows)==n:
            yield rows
            return
        left=n-len(rows)-1
        for row in options:
            nxt=[d+(row>>j&1) for j,d in enumerate(degrees)]
            if all(x<=4<=x+left for x in nxt):
                yield from visit(rows+[row],nxt)
    yield from visit([],[0]*n)

def exceptional():
    rows=[mask([0,1,2,3]),mask([0,4,5,6]),mask([0,7,8,9])]
    remaining=[4-sum(row>>j&1 for row in rows) for j in range(10)]
    for _ in range(7):
        cols=sorted(range(10),key=lambda j:(-remaining[j],j))[:4]
        assert all(remaining[j]>0 for j in cols)
        rows.append(mask(cols))
        for j in cols: remaining[j]-=1
    assert not any(remaining)
    return rows

def main():
    table=independently_check_table()
    samples=[]
    for n in (4,5):
        samples.extend((f'all_labeled_{n}_{i}',rows) for i,rows in enumerate(small_all(n)))
    previous=json.loads((ROOT.parent/'revised_paper_v3/verification/independent_review.json').read_text(encoding='utf-8'))
    for item in previous['results']:
        samples.append(('previous_'+item['name'],[mask(row) for row in item['rows']]))
    for n in list(range(4,21))+[24,31,32,48,64,100]:
        for rep in range(32): samples.append((f'random_{n}_{rep}',switched(n,4)))
        for split in range(4,n-3):
            if split>8 and split<n-8: continue
            samples.append((f'disconnected_{n}_{split}',union([circulant(split,range(4)),circulant(n-split,range(4))])))
    samples.append(('explicit_exceptional_n10',exceptional()))
    records=[]
    counts=Counter()
    for name,rows in samples:
        n,t=validate(rows)
        assert t==4
        chosen,branch=construct(rows)
        assert chosen.bit_count()==n//2 and gap(rows,chosen)<=1
        p=(n+1)//2
        selected=recover([(row&chosen).bit_count() for row in rows],p,n)
        assert selected is not None
        assert sum((rows[i]&chosen).bit_count() for i in range(n) if selected>>i&1)==n
        assert 8*(p+n//2)-4*n-4*n==0
        actual=complement(rows)
        witnesses=[]
        for m,k in ((2,2),(1,2),(1,1),(2,1)):
            witness=recount(actual,selected,chosen,m,k)
            assert witness is not None
            witnesses.append(witness)
            counts['complement_witnesses']+=1
        counts[branch]+=1
        records.append({'name':name,'n':n,'rows':rows,'branch':branch,'T':chosen,'S':selected,
                        'H_edge_count':n,'complement_witnesses':witnesses})
    assert counts['exceptional_n10_repaired']>0
    report={'status':'PASS','table_check':table,'graphs':len(records),'counts':dict(counts),'records':records}
    (ROOT/'quartic_results.json').write_text(json.dumps(report,indent=2),encoding='utf-8')
    print(json.dumps({k:v for k,v in report.items() if k!='records'}))

if __name__=='__main__': main()
