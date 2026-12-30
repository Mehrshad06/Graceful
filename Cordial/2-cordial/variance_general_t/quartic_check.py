"""Independent checks of the short quartic potential proof and zero-block lemma."""
from collections import Counter
from pathlib import Path
import json
import sys

ROOT=Path(__file__).resolve().parent
sys.path.insert(0,str(ROOT.parent/'general_t_attack'))
from search import complement, mask, validate
from verify import recount, recover, spectrum

def half_target(rows,T):
    n,t=validate(rows)
    assert t==4 and T.bit_count()==n//2
    counts=[(row&T).bit_count() for row in rows]
    freq=Counter(counts)
    even=n%2==0
    assert freq[2]>=3*(freq[0]+freq[4])+(4 if even else 3)
    original=T
    if not even and not(freq[1]+freq[3]):
        zero_row=next(row for row,count in zip(rows,counts) if count==0)
        incoming=next(j for j in range(n) if zero_row>>j&1)
        if freq[2]<9:
            assert n in (7,9) and freq[0]==1 and freq[4]==0
            candidates=[j for j in range(n) if T>>j&1]
            def overlap(j):
                return sum((row>>j&1) and (row>>incoming&1) for row in rows)
            outgoing=max(candidates,key=overlap)
            assert overlap(outgoing)>=2
        else:
            outgoing=next(j for j in range(n) if T>>j&1)
        T=T^(1<<incoming)^(1<<outgoing)
        counts=[(row&T).bit_count() for row in rows]
        assert counts.count(2)>=2
        assert any(value%2 for value in counts)
    p=(n+1)//2
    S=recover(counts,p,n)
    assert S is not None
    return S,T,original!=T

def abstract_check():
    checked=Counter()
    # Counts determine every multiset in the lemma. Bitset DP avoids witness assumptions.
    for n in range(4,41):
        for a in range(n+1):
            for e in range(n-a+1):
                for b in range(n-a-e+1):
                    d=2*a+b-2*e-(0 if n%2==0 else 2)
                    c=n-a-b-d-e
                    if min(c,d)<0:continue
                    if c<3*(a+e)+(4 if n%2==0 else 3):continue
                    if n%2 and b+d==0:continue
                    values=[0]*a+[1]*b+[2]*c+[3]*d+[4]*e
                    p=(n+1)//2
                    # The target can be checked at one p; the proof establishes a wider interval.
                    states=[1]+[0]*p
                    for i,value in enumerate(values):
                        for size in range(min(p,i+1),0,-1):
                            states[size]|=states[size-1]<<value
                    assert states[p]>>n&1
                    checked['variance_admissible_target_vectors']+=1
    # Directly verify the weaker zero-block lemma at every requested cardinality.
    for a in range(7):
        for b in range(7):
            for d in range(7):
                for e in range(7):
                    total=-2*a-b+d+2*e
                    if total not in (0,-2):continue
                    for c in (2,3,7):
                        values=[0]*a+[1]*b+[2]*c+[3]*d+[4]*e
                        n=len(values)
                        states=spectrum(values)
                        if total==0:
                            assert all(2*p in states[p] for p in range(n+1))
                        elif b+d:
                            assert all(2*p-1 in states[p] for p in range(2,n-1))
                        checked['zero_block_vectors']+=1
    return checked

def main():
    checked=abstract_check()
    inputs=json.loads((ROOT/'inputs.json').read_text(encoding='utf-8'))['records']
    results={int(row['id']):row for row in __import__('csv').DictReader((ROOT/'global_minima.csv').open())}
    certificates=[]
    for item in inputs:
        if item['t']!=4:continue
        line=results[item['id']]
        # Check both the first minimizer and a failing one when present.
        choices={int(line['first_T'])}
        if int(line['bad_minimizers']):choices.add(int(line['first_bad']))
        for T in choices:
            S,new_T,swapped=half_target(item['rows'],T)
            n=item['n']
            h=sum((row&new_T).bit_count() for i,row in enumerate(item['rows']) if S>>i&1)
            assert h==n
            witnesses=[]
            for m,k in ((2,2),(1,2),(1,1),(2,1)):
                witness=recount(complement(item['rows']),S,new_T,m,k)
                assert witness is not None
                witnesses.append(witness)
            checked['quartic_minimizers_checked']+=1
            checked['swaps_used']+=swapped
            checked['complement_witnesses']+=4
            certificates.append({'id':item['id'],'n':n,'T_initial':T,'T_final':new_T,
                                 'S':S,'swapped':swapped,'complement_witnesses':witnesses})
    report={'status':'PASS','counts':dict(checked),'certificates':certificates}
    (ROOT/'quartic_results.json').write_text(json.dumps(report,indent=2),encoding='utf-8')
    print(json.dumps({'status':'PASS','counts':dict(checked)}),flush=True)

if __name__=='__main__':main()
