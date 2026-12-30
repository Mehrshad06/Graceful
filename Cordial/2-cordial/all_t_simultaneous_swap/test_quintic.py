"""Directly verify the bounded quintic theorem, its complement and small orders."""
from collections import Counter
from pathlib import Path
import json
from small_quintic import finite_lemma,quintic_target
from stress import random_regular, RNG
from local_search import mask
from verify_math import hcount
from verify import recount

ROOT=Path(__file__).resolve().parent

def main():
    finite=finite_lemma()
    RNG.seed(2026123105)
    inputs=json.loads((ROOT/'inputs.json').read_text(encoding='utf-8'))['records']
    samples=[(x['name'],x['rows']) for x in inputs if x['n'] in (10,11) and x['t']==5]
    for n in (10,11):
        for rep in range(1000):samples.append((f'fresh_{n}_{rep}',random_regular(n,5)))
    counts=Counter();certificates=[]
    for name,rows in samples:
        n=len(rows)
        S,T,swapped=quintic_target(rows)
        assert hcount(rows,S,T)==(10 if n==10 else 14)
        counts['graphs']+=1;counts['swaps']+=swapped
        comp=[((1<<n)-1)^row for row in rows]
        reflected=None
        if n==10:
            transpose=[mask(i for i,row in enumerate(rows) if row>>j&1) for j in range(n)]
            transS,transT,_=quintic_target(transpose)
            reflected=(transT,transS)
        for m,k in ((2,2),(1,2),(1,1),(2,1)):
            if n==10 and m==k==1:
                counts['quintic_obstructions']+=1
                counts['complement_obstructions']+=1
                continue
            actualS,actualT=reflected if n==10 and (m,k)==(2,1) else (S,T)
            assert recount(rows,actualS,actualT,m,k) is not None
            counts['quintic_witnesses']+=1
            # At n=11 flip B in H before complementing the edges, giving row S on G.
            compS=actualS if n==10 else ((1<<n)-1)^S
            assert recount(comp,compS,actualT,m,k) is not None
            counts['complement_witnesses']+=1
        certificates.append({'name':name,'n':n,'rows':rows,'S':S,'T':T,'swap_used':swapped})
    # Force the exceptional histogram on the explicit symmetric design.
    from stress import circulant
    design=circulant(11,[1,3,4,5,9]);T=mask([0,1,2,6,9])
    values=[(row&T).bit_count() for row in design]
    assert sorted(values)==[2]*10+[5]
    forcedS,forcedT,forced_swap=quintic_target(design,initial=T)
    assert forced_swap and hcount(design,forcedS,forcedT)==14
    # A non-minimizing average-bounded bad set: the guaranteed repair can decrease phi.
    block_rows=[mask(range(5))]
    left=[{0,1}]*4+[{2,3}]*2+[{2,4}]*2+[{3,4}]*2
    for i,neighbors in enumerate(left):
        right={5,6,7} if i<5 else {8,9,10}
        block_rows.append(mask(neighbors|right))
    assert all(row.bit_count()==5 for row in block_rows)
    assert all(sum(row>>j&1 for row in block_rows)==5 for j in range(11))
    blockS,blockT,block_swap=quintic_target(block_rows,initial=mask(range(5)))
    assert block_swap and hcount(block_rows,blockS,blockT)==14
    assert sum((row&blockT).bit_count()**2 for row in block_rows)<65
    special=values.index(5)
    all_pairs=[]
    for c in range(11):
        if not T>>c&1:continue
        for d in range(11):
            if T>>d&1:continue
            intersection=sum((row>>c&1) and (row>>d&1) for row in design)
            assert intersection==2
            nextT=T^(1<<c)^(1<<d)
            counts0=[(row&nextT).bit_count() for row in design]
            twos=[i for i,value in enumerate(counts0) if value==2]
            S=(1<<special)|mask(twos[:5])
            assert hcount(design,S,nextT)==14
            all_pairs.append({'out':c,'in':d,'S':S,'T':nextT})
    output={'status':'PASS','counts':dict(counts),'histogram_lemma':finite,'forced_algorithm_branch':True,
            'forced_design_repairs':all_pairs,
            'forced_decreasing_phi_repair':{'rows':block_rows,'S':blockS,'T':blockT},
            'certificates':certificates}
    (ROOT/'quintic_results.json').write_text(json.dumps(output,indent=2),encoding='utf-8')
    print(json.dumps({'status':'PASS','counts':dict(counts)}),flush=True)

if __name__=='__main__':main()
