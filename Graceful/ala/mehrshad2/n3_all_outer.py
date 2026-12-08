"""Explicit graceful labels for n=3,t=2, all positive m,k."""
from pathlib import Path
import json
from general_t2 import verify
ROOT=Path(__file__).resolve().parent

def construct(m,k):
    if m<1 or k<1:raise ValueError('m,k must be positive')
    if m%2:
        q0=3*k+9;A=[q0];C=[1,3*k+8,3*k+6];D=[7+3*l for l in range(k)];a=(m-1)//2
    else:
        q0=3*k+12;A=[q0,q0-1];C=[3*k+5,3*k+6,1];D=[3]+[7+3*l for l in range(k-1)];a=(m-2)//2
    A.extend(q0+6*t-e for t in range(1,a+1) for e in [0,1])
    return [A,[0,2,4],C,D]

if __name__=='__main__':
    checks=0;examples=[]
    for m in range(1,91):
        for k in range(1,121):
            L=construct(m,k);assert verify(m,k,[3],sum(L,[]));checks+=1
            if m in [1,2,3,4] and k in [1,3]:examples.append(dict(m=m,n=3,k=k,labels=L))
    result=dict(checks=checks,failures=0,theorem='For n=3 the only simple 2-regular bipartite core is C6. Ala(m,C6,k) is graceful for all positive m,k by explicit parity formulas.',proof='documents/proofs/PROOFS_n3_all_outer.md')
    (ROOT/'results'/'n3_all_outer_validation.json').write_text(json.dumps(result,indent=2),encoding='utf-8')
    (ROOT/'results'/'n3_all_outer_examples.json').write_text(json.dumps(examples,indent=2),encoding='utf-8')
    print(json.dumps(result,indent=2))
