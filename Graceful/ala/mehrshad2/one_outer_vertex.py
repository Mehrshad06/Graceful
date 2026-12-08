"""Explicit connected n=0 mod4 construction, k=1, arbitrary m>=1."""
from pathlib import Path
import json
from general_t2 import verify
from audit_t2 import reverse
ROOT=Path(__file__).resolve().parent

def construct(m,n):
    if m<1 or n<4 or n%4: raise ValueError('m>=1, n positive multiple of four')
    r=n//2;p=r//2;x=7*r//2;y=11*r//2+1
    C=[x+p+r-1-j if p<=j<p+r else y+p-1-j if j<p else y+p-1+n-j for j in range(n)]
    return [[(4+j)*n for j in range(m)],list(range(n)),C,[9*r//2]]

if __name__=='__main__':
    checks=0;examples=[]
    for n in range(4,405,4):
        for m in [1,2,3,5,17,42]:
            L=construct(m,n)
            assert verify(m,1,[n],sum(L,[]));checks+=1
            assert verify(1,m,[n],sum(reverse(L),[]));checks+=1
            if n<=12 and m in [1,3]:examples.append(dict(m=m,n=n,k=1,labels=L))
    out=dict(checks=checks,failures=0,scope='Every connected core C_(2n), n=0 mod4, k=1 and arbitrary m; layer reversal gives m=1 and arbitrary k.',proof='documents/proofs/PROOFS_one_outer_vertex.md')
    (ROOT/'results'/'one_outer_vertex_validation.json').write_text(json.dumps(out,indent=2),encoding='utf-8')
    (ROOT/'results'/'one_outer_vertex_examples.json').write_text(json.dumps(examples,indent=2),encoding='utf-8')
    print(json.dumps(out,indent=2))
