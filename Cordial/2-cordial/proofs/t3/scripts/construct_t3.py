"""Construct cordial labels for Ala(2,G,2), for every simple cubic bipartite core.

Standard library only. Core rows are n-bit adjacency masks (B rows, C columns).
The proof is in ../proof_fa.md and ../proof_en.md. This program implements the
proved neighbor-count method; it never changes an edge of the supplied core.
Run without arguments for deterministic validation, or use construct(rows).
"""
from collections import Counter
from itertools import combinations
from pathlib import Path
import json
import random
import re

ROOT=Path(__file__).resolve().parents[1]

def validate_core(rows):
    n=len(rows)
    if n<3 or any(not isinstance(row,int) or row<0 or row>=1<<n or row.bit_count()!=3 for row in rows):
        raise ValueError('Core must be a simple cubic bipartite graph on n+n vertices, n>=3.')
    if any(sum((row>>j)&1 for row in rows)!=3 for j in range(n)):
        raise ValueError('Every C vertex must also have degree three.')
    return n

def good_C(rows):
    """For n>=4 choose floor(n/2) C vertices giving row counts 1 and 2."""
    n=len(rows); c=n//2
    u=0; v=next(i for i,row in enumerate(rows) if row!=rows[u])
    U={j for j in range(n) if (rows[u]>>j)&1}
    V={j for j in range(n) if (rows[v]>>j)&1}
    common=sorted(U&V)
    if common:
        chosen={common[0],min(V-U)}
    else:
        chosen={min(U),*sorted(V)[:2]}
    outside=sorted(set(range(n))-(U|V))
    needed=c-len(chosen)
    assert 0<=needed<=len(outside)
    chosen.update(outside[:needed])
    mask=sum(1<<j for j in chosen)
    assert mask.bit_count()==c
    assert (rows[u]&mask).bit_count()==1 and (rows[v]&mask).bit_count()==2
    return mask,(u,v)

def decompose(weights,indices,expected_sum):
    """Zero blocks of size 2/4, with residue [] or [-3] or [-1,-1,-1]."""
    pools={v:[] for v in (-3,-1,1,3)}
    for i in indices:
        pools[weights[i]].append(i)
    assert sum(weights[i] for i in indices)==expected_sum
    blocks=[]
    for a,b in [(-1,1),(-3,3)]:
        while pools[a] and pools[b]:
            blocks.append([pools[a].pop(),pools[b].pop()])
    while pools[3] and len(pools[-1])>=3:
        blocks.append([pools[3].pop(),pools[-1].pop(),pools[-1].pop(),pools[-1].pop()])
    while pools[-3] and len(pools[1])>=3:
        blocks.append([pools[-3].pop(),pools[1].pop(),pools[1].pop(),pools[1].pop()])
    residue=[i for pool in pools.values() for i in pool]
    assert all(len(block) in (2,4) and sum(weights[i] for i in block)==0 for block in blocks)
    if expected_sum==0:
        assert not residue
    else:
        assert expected_sum==-3 and sorted(weights[i] for i in residue) in ([-3],[-1,-1,-1])
    return blocks,residue

def take_blocks(blocks,length):
    """Return a union of whole zero blocks of the requested even size, if possible."""
    if length<0 or length%2:
        return None
    pairs=[b for b in blocks if len(b)==2]
    fours=[b for b in blocks if len(b)==4]
    units=length//2
    q=min(len(fours),units//2)
    p=units-2*q
    if p>len(pairs):
        return None
    result=[i for b in pairs[:p]+fours[:q] for i in b]
    assert len(result)==length
    return result

def choose_B(weights):
    """The constructive integer-selection lemma, with the paper's B counts."""
    n=len(weights)
    assert all(v in (-3,-1,1,3) for v in weights)
    minus=weights.index(-1); plus=weights.index(1)
    pair=[minus,plus]
    rest=[i for i in range(n) if i not in pair]
    if n%2==0:
        assert sum(weights)==0
        blocks,residue=decompose(weights,rest,0)
        size=2*(n//4)
        answer=take_blocks(blocks+[pair],size)
        target=0
    else:
        assert sum(weights)==-3
        blocks,residue=decompose(weights,rest,-3)
        size=(n+1)//2
        target=-1 if n%4==1 else -2
        if len(residue)==3:
            k=1 if n%4==1 else 2
            extra=take_blocks(blocks+[pair],size-k)
            assert extra is not None
            answer=residue[:k]+extra
        elif n%4==1:
            extra=take_blocks(blocks,size-1)
            assert extra is not None
            answer=[minus]+extra
        else:
            extra=take_blocks(blocks,size-2)
            if extra is not None:
                answer=[residue[0],plus]+extra
            else:
                assert blocks and all(len(b)==4 for b in blocks)
                borrowed=blocks[0]
                seven=residue+pair+borrowed
                four=next(list(c) for c in combinations(seven,4) if sum(weights[i] for i in c)==-2)
                extra=take_blocks(blocks[1:],size-4)
                assert extra is not None
                answer=four+extra
    assert answer is not None and len(answer)==size and len(set(answer))==size
    assert sum(weights[i] for i in answer)==target
    return sum(1<<i for i in answer)

def construct(rows):
    rows=tuple(rows); n=validate_core(rows)
    if n==3:
        cm,bm,witness_rows=1,3,None
    else:
        cm,witness_rows=good_C(rows)
        weights=[2*(row&cm).bit_count()-3 for row in rows]
        bm=choose_B(weights)
    a,d=1,2 if n%4==2 else 1
    return {'A':[1]*a+[0]*(2-a),
            'B':[(bm>>i)&1 for i in range(n)],
            'C':[(cm>>j)&1 for j in range(n)],
            'D':[1]*d+[0]*(2-d)},witness_rows

def verify_direct(rows,labels):
    """Count every actual edge, independently of the selection-lemma formulas."""
    n=len(rows)
    all_labels=labels['A']+labels['B']+labels['C']+labels['D']
    assert all(x in (0,1) for x in all_labels) and len(all_labels)==2*n+4
    cuts={}
    cuts['AB']=[abs(a-b) for a in labels['A'] for b in labels['B']]
    cuts['BC']=[abs(labels['B'][i]-labels['C'][j]) for i,row in enumerate(rows)
                for j in range(n) if (row>>j)&1]
    cuts['CD']=[abs(c-d) for c in labels['C'] for d in labels['D']]
    counts={k:{'zero':v.count(0),'one':v.count(1)} for k,v in cuts.items()}
    e1=sum(v['one'] for v in counts.values());e0=sum(v['zero'] for v in counts.values())
    assert all_labels.count(0)==all_labels.count(1)==n+2
    assert e0+e1==7*n and abs(e1-e0)<=1
    assert sum(labels['C'])==n//2
    assert sum(labels['B'])==((n+1)//2 if n%2 else 2*(n//4))
    assert counts['AB']['one']==counts['AB']['zero']==n
    assert counts['CD']['one']==counts['CD']['zero']==n
    profiles=Counter()
    for i,row in enumerate(rows):
        opposite=sum(labels['B'][i]!=labels['C'][j] for j in range(n) if (row>>j)&1)
        profiles[f'{3-opposite}_same_{opposite}_opposite']+=1
    return {'n':n,'vertex_zero':n+2,'vertex_one':n+2,'edge_zero':e0,'edge_one':e1,
            'blocks':counts,'B_profiles':dict(profiles),'labels':labels}

def regular_cores(n):
    """Independent labeled adjacency-matrix enumeration for the small checks."""
    options=[sum(1<<j for j in c) for c in combinations(range(n),3)]
    rows=[];degrees=[0]*n
    def visit():
        remaining=n-len(rows)-1
        for mask in options:
            after=[degrees[j]+((mask>>j)&1) for j in range(n)]
            if any(x>3 or x+remaining<3 for x in after):
                continue
            old=degrees[:];degrees[:]=after;rows.append(mask)
            if len(rows)==n:
                yield tuple(rows)
            else:
                yield from visit()
            rows.pop();degrees[:]=old
    yield from visit()

def check_integer_profiles(max_n=100):
    count=0
    for n in range(4,max_n+1):
        c=n//2
        for n0 in range(n+1):
            for n3 in range(n-n0+1):
                n2=3*c-n+n0-2*n3
                n1=n-n0-n2-n3
                if n1<1 or n2<1:
                    continue
                weights=[-3]*n0+[-1]*n1+[1]*n2+[3]*n3
                mask=choose_B(weights)
                assert mask.bit_count()==((n+1)//2 if n%2 else 2*(n//4))
                count+=1
    return count

def random_core(n,rng):
    rows=[sum(1<<((i+j)%n) for j in range(3)) for i in range(n)]
    for _ in range(30*n):
        i,j=rng.sample(range(n),2)
        left=rows[i]&~rows[j];right=rows[j]&~rows[i]
        if not left or not right:
            continue
        a=rng.choice([z for z in range(n) if (left>>z)&1])
        b=rng.choice([z for z in range(n) if (right>>z)&1])
        rows[i]^=(1<<a)|(1<<b);rows[j]^=(1<<a)|(1<<b)
    return tuple(rows)

def run_checks():
    ROOT.joinpath('results').mkdir(exist_ok=True)
    count_profiles=check_integer_profiles()
    print('integer profiles',count_profiles,flush=True)
    exhaustive={}
    for n in range(3,6):
        count=0
        for rows in regular_cores(n):
            labels,_=construct(rows);verify_direct(rows,labels);count+=1
        exhaustive[str(n)]=count
        print('exhaustive n',n,'cores',count,flush=True)
    # Existing core data are inputs only; all witnesses are newly constructed.
    legacy=ROOT.parents[1]/'legacy'/'ala_cordial_with_labelings.txt'
    seen=set()
    if legacy.exists():
        content=legacy.read_text(encoding='utf-8')
        pattern=re.compile(r'Parameters: m=\d+, n=(\d+), k=\d+, t=3\n.*?G adjacency matrix \(rows B, columns C\):\n((?:[01 ]+\n)+)',re.S)
        for match in pattern.finditer(content):
            n=int(match.group(1));matrix=match.group(2).strip().splitlines()
            assert len(matrix)==n
            rows=tuple(sum(int(x)<<j for j,x in enumerate(line.split())) for line in matrix)
            if rows in seen:continue
            seen.add(rows);labels,_=construct(rows);verify_direct(rows,labels)
    print('legacy input cores',len(seen),flush=True)
    rng=random.Random(314159)
    random_count=0
    for n in list(range(3,61))+[100,200]:
        for _ in range(5):
            rows=random_core(n,rng)
            labels,_=construct(rows);verify_direct(rows,labels);random_count+=1
    fano=[(0,1,2),(0,3,4),(0,5,6),(1,3,5),(1,4,6),(2,3,6),(2,4,5)]
    examples={}
    for name,rows in [
        ('K33',(7,7,7)),
        ('two_K33',(7,7,7,56,56,56)),
        ('Heawood_Fano',tuple(sum(1<<j for j in line) for line in fano))]:
        labels,_=construct(rows);examples[name]={'core_rows':rows,**verify_direct(rows,labels)}
    result={'status':'all checks passed','general_t3_proof':'see proof_fa.md and proof_en.md',
            'integer_profiles_n4_to100':count_profiles,
            'all_labeled_cubic_cores':exhaustive,
            'distinct_legacy_input_cores':len(seen),
            'random_core_checks':random_count,
            'random_sampling':'deterministic 2-switch samples, not uniform and not exhaustive',
            'examples':examples,
            'role_of_checks':'Checks validate the implementation; the general result is proved in the accompanying documents.'}
    ROOT.joinpath('results/verification.json').write_text(json.dumps(result,ensure_ascii=False,indent=2),encoding='utf-8')
    print({k:v for k,v in result.items() if k!='examples'})

if __name__=='__main__':
    run_checks()
