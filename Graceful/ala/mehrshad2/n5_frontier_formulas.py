"""Proved n=5 coverage: both cores min(m,k)<=8.
Additional infinite periodic families are tried as well. Uncovered is UNKNOWN.
"""
import json
from pathlib import Path
from general_t2 import verify
from proved_periodic_formulas import construct as periodic,UnprovedCase
from fixed_outer_formulas import construct as fixed
ROOT=Path(__file__).resolve().parent
def construct(m,k,parts):
    if tuple(parts) not in [(5,),(2,3)]:raise ValueError('an n=5 core is required')
    for build in [periodic,fixed]:
        try:return build(m,k,parts)
        except UnprovedCase:pass
    raise UnprovedCase('Outside the proved n=5 formulas; not a graph-negative verdict.')
def main():
    checks=0;coverage=[]
    for parts,bound in [([5],8),([2,3],8)]:
        for small in range(1,bound+1):
            for large in list(range(1,121))+[1000]:
                for m,k in [(small,large),(large,small)]:
                    assert verify(m,k,parts,sum(construct(m,k,parts),[]));checks+=1
        coverage.append(dict(parts=parts,theorem='All positive m,k with min(m,k)<=%d'%bound,proof='finite seed identities plus all-m extension and component-wise reversal'))
    result=dict(checks=checks,failures=0,proved_ranges=coverage,scope='Exact sufficient formulas; no claim that uncovered graphs are nongraceful.')
    (ROOT/'results'/'n5_frontier_validation.json').write_text(json.dumps(result,indent=2),encoding='utf-8');print(result)
if __name__=='__main__':main()
