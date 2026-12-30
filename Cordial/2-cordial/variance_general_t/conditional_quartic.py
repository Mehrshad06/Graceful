"""Polynomial conditional-expectation construction; no global optimization oracle."""
from collections import Counter
from fractions import Fraction
from pathlib import Path
import json
import sys

ROOT=Path(__file__).resolve().parent
sys.path.insert(0,str(ROOT.parent/'general_t_attack'))
from search import complement, mask, validate
from verify import recount
from quartic_check import half_target

def expected_phi(rows,selected,undecided,remaining):
    m=undecided.bit_count()
    assert 0<=remaining<=m
    result=Fraction()
    for row in rows:
        a=(row&selected).bit_count()
        degree=(row&undecided).bit_count()
        result+=a*a
        if m:
            result+=Fraction((2*a+1)*remaining*degree,m)
        if m>1:
            result+=Fraction(remaining*(remaining-1)*degree*(degree-1),m*(m-1))
    return result

def construct_average_bounded(rows,r):
    n,t=validate(rows)
    selected=0
    undecided=(1<<n)-1
    remaining=r
    previous=expected_phi(rows,selected,undecided,remaining)
    initial=previous
    for c in range(n):
        bit=1<<c
        other=undecided^bit
        if remaining==0:
            candidate=expected_phi(rows,selected,other,remaining)
        elif remaining==undecided.bit_count():
            selected|=bit
            remaining-=1
            candidate=expected_phi(rows,selected,other,remaining)
        else:
            yes=expected_phi(rows,selected|bit,other,remaining-1)
            no=expected_phi(rows,selected,other,remaining)
            assert previous==Fraction(remaining,undecided.bit_count())*yes+Fraction(undecided.bit_count()-remaining,undecided.bit_count())*no
            if yes<=no:
                selected|=bit
                remaining-=1
                candidate=yes
            else:candidate=no
        assert candidate<=previous
        previous=candidate
        undecided=other
    assert selected.bit_count()==r
    assert sum((row&selected).bit_count()**2 for row in rows)==previous<=initial
    return selected

def main():
    records=json.loads((ROOT/'inputs.json').read_text(encoding='utf-8'))['records']
    samples=[(item['name'],item['rows']) for item in records if item['t']==4]
    previous=json.loads((ROOT.parent/'revised_paper_v3/verification/independent_review.json').read_text(encoding='utf-8'))
    samples.extend(('previous_'+item['name'],[mask(row) for row in item['rows']]) for item in previous['results'])
    counts=Counter()
    certificates=[]
    for name,rows in samples:
        n,t=validate(rows)
        chosen=construct_average_bounded(rows,n//2)
        selected,chosen,swapped=half_target(rows,chosen)
        h=sum((rows[i]&chosen).bit_count() for i in range(n) if selected>>i&1)
        assert h==n
        for m,k in ((2,2),(1,2),(1,1),(2,1)):
            assert recount(complement(rows),selected,chosen,m,k) is not None
            if not (n%2 and m==k==1):
                assert recount(rows,selected,chosen,m,k) is not None
        counts['graphs']+=1
        counts['swaps_used']+=swapped
        counts['complement_witnesses']+=4
        counts['quartic_witnesses']+=3 if n%2 else 4
        certificates.append({'name':name,'n':n,'rows':rows,'S':selected,'T':chosen,'swap_used':swapped,'h':h})
    report={'status':'PASS','counts':dict(counts),'certificates':certificates}
    (ROOT/'conditional_results.json').write_text(json.dumps(report,indent=2),encoding='utf-8')
    print(json.dumps({'status':'PASS','counts':dict(counts)}),flush=True)

if __name__=='__main__':main()
