"""Finite Venn-type exploration for the quartic no-gap approach."""
from itertools import product, permutations
from pathlib import Path
import json

def main():
    types=[]
    bad=[]
    targets=set(permutations((1,2,3)))
    for abc,ab,ac,bc in product(range(5),repeat=4):
        a=4-abc-ab-ac
        b=4-abc-ab-bc
        c=4-abc-ac-bc
        if min(a,b,c)<0: continue
        cells=[a,b,ab,c,ac,bc,abc]
        # Masks 1,2,4 are the three rows; cell index is its nonempty Venn mask.
        differences=[a+ac,b+bc,a+ab,c+bc,b+ab,c+ac]
        distinct=min(differences)>0
        feasible=[]
        for selected in product(*(range(v+1) for v in cells)):
            counts=tuple(sum(selected[j-1] for j in range(1,8) if j>>i&1) for i in range(3))
            if counts in targets:
                feasible.append({'selected':selected,'size':sum(selected)})
        record={'cells':cells,'union':sum(cells),'distinct':distinct,
                'max_pair_difference':max(differences),
                'selected_sizes':sorted({x['size'] for x in feasible})}
        types.append(record)
        if distinct and max(differences)>=2 and not feasible:
            bad.append(record)
    canonical={}
    for record in types:
        if not record['distinct'] or record['max_pair_difference']<2: continue
        reps=[]
        for perm in permutations(range(3)):
            cells=[0]*7
            for j in range(1,8):
                renamed=sum(1<<perm[i] for i in range(3) if j>>i&1)
                cells[renamed-1]=record['cells'][j-1]
            reps.append(tuple(cells))
        cells=min(reps)
        if cells in canonical: continue
        desired=sum(cells)//2
        if cells==(3,3,0,3,0,0,1): desired=4
        for selected in product(*(range(v+1) for v in cells)):
            counts=tuple(sum(selected[j-1] for j in range(1,8) if j>>i&1) for i in range(3))
            if counts in targets and sum(selected)==desired:
                canonical[cells]={'cells':cells,'selected':selected,'counts':counts,
                                  'union':sum(cells),'selected_size':desired}
                break
        assert cells in canonical
    assert len(canonical)==23
    result={'types':types,'exceptions':bad,'canonical_witnesses':[canonical[k] for k in sorted(canonical)]}
    Path(__file__).with_name('triple_types.json').write_text(json.dumps(result,indent=2),encoding='utf-8')
    print('types',len(types),'exceptions',len(bad))
    print(json.dumps(bad))

if __name__=='__main__': main()
