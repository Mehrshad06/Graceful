"""Parity formulas: C_(2n) core, every n>=3, k=1 and arbitrary m."""
from pathlib import Path
import json
from general_t2 import verify
from audit_t2 import reverse
ROOT=Path(__file__).resolve().parent

def construct(m,n):
    if m<1 or n<3:raise ValueError('m>=1,n>=3')
    r=n//2
    if n%2:
        C=[3*r+2]+[3*r+1-j for j in range(1,r)]+[5*r+2]+[8*r+4-j for j in range(r+1,n)]
        D=[6*r+3]
    else:
        C=[6*r]+[3*r-1-j for j in range(1,r)]+[4*r-1]+[8*r-j for j in range(r+1,n)]
        D=[3*r-1]
    return [[(4+j)*n for j in range(m)],list(range(n)),C,D]

if __name__=='__main__':
    checks=0;examples=[]
    for n in range(3,501):
        for m in [1,2,3,7,23]:
            L=construct(m,n)
            assert verify(m,1,[n],sum(L,[]));checks+=1
            assert verify(1,m,[n],sum(reverse(L),[]));checks+=1
            if n<=10 and m in [1,3]:examples.append(dict(m=m,n=n,k=1,labels=L))
    result=dict(checks=checks,failures=0,theorem='For every n>=3, m>=1, Ala(m,C_(2n),1) is graceful by explicit formulas. Layer reversal gives Ala(1,C_(2n),k) for every k>=1.',proof='documents/proofs/PROOFS_connected_one_outer.md',discovery='Exact symbolic interval identities, not fitted regression; three_segment_symbolic.cpp')
    (ROOT/'results'/'connected_one_outer_validation.json').write_text(json.dumps(result,indent=2),encoding='utf-8')
    (ROOT/'results'/'connected_one_outer_examples.json').write_text(json.dumps(examples,indent=2),encoding='utf-8')
    print(json.dumps(result,indent=2))
