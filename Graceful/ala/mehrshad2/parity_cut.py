"""Ala always passes the standard odd-edge cut/capacity necessary test.
This constructs only a parity cut, not a graceful labeling.
"""
from pathlib import Path
import json
from general_t2 import build_edges,partitions
ROOT=Path(__file__).resolve().parent

def subset(m,n,k):
    A=list(range(m));B=list(range(m,m+n));C=list(range(m+n,m+2*n));D=list(range(m+2*n,m+2*n+k))
    if (m+k)%2==0:return set((A+D)[:(m+k)//2+1])
    if n%2==0:
        return set(B[:n//2]+D[:k//2]) if k%2==0 else set(C[:n//2]+A[:m//2])
    return set(A[:(m+1)//2]+B[:(n+1)//2]+D[:k//2]) if k%2==0 else set(D[:(k+1)//2]+C[:(n+1)//2]+A[:m//2])

if __name__=='__main__':
    checks=0
    for n in range(3,15):
        for parts in partitions(n):
            for m in range(1,9):
                for k in range(1,9):
                    S=subset(m,n,k);q=n*(m+k+2);O=(q+1)//2;V=m+2*n+k
                    assert sum((u in S)!=(v in S) for u,v in build_edges(m,k,parts))==O
                    assert len(S)<=O and V-len(S)<=q//2+1
                    checks+=1
    out=dict(checks=checks,all_passed=True,theorem='Every admissible Ala(m,G,k),t=2 passes the odd-edge cut and parity-capacity necessary test. This is not a graceful labeling or a sufficiency theorem.',proof='documents/proofs/PROOFS_parity_necessary_test.md')
    (ROOT/'results'/'parity_cut_validation.json').write_text(json.dumps(out,indent=2),encoding='utf-8');print(json.dumps(out,indent=2))
