"""Complete explicit n=4, t=2 family, all positive m,k."""
from pathlib import Path
import json
from general_t2 import verify
ROOT=Path(__file__).resolve().parent

def construct(m,k,parts):
    if m<1 or k<1:raise ValueError('positive outer parameters required')
    parts=tuple(parts)
    if parts==(4,):B=[0,1,2,3];C=[4*k+8,4,4*k+3,4*k+9]
    elif parts==(2,2):B=[0,2,1,3];C=[4*k+7,4,4*k+4,4*k+9]
    else:raise ValueError('the two possible n=4 cores are (4) and (2,2)')
    return [[4*(k+3+j) for j in range(m)],B,C,[5+4*l for l in range(k)]]

if __name__=='__main__':
    checks=0;examples=[]
    for parts in [(4,),(2,2)]:
        for m in range(1,61):
            for k in range(1,81):
                L=construct(m,k,parts);assert verify(m,k,parts,sum(L,[]));checks+=1
                if m in [1,3] and k in [1,3]:examples.append(dict(m=m,n=4,k=k,parts=parts,labels=L))
    result=dict(checks=checks,failures=0,theorem='Every simple 2-regular bipartite core with n=4 and every positive m,k is graceful, with explicit formulas.',proof='documents/proofs/PROOFS_n4_all_cores.md')
    (ROOT/'results'/'n4_all_cores_validation.json').write_text(json.dumps(result,indent=2),encoding='utf-8')
    (ROOT/'results'/'n4_all_cores_examples.json').write_text(json.dumps(examples,indent=2),encoding='utf-8')
    print(json.dumps(result,indent=2))
