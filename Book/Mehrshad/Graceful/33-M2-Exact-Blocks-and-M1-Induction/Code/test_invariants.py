"""Independent arithmetic checks of block identities and the conditional lemma."""
import json
from itertools import combinations
from pathlib import Path
from independent_verifier import verify
root=Path(__file__).resolve().parents[1]
for n in [15,17,19,25,101]:
    for C,D in [(list(range(0,3*n,3)),[7*n,7*n-1,7*n-2]),(list(range(n)),[7*n,6*n,5*n])]:
        assert sorted(abs(c-d) for c in C for d in D)==list(range(4*n+1,7*n+1))
    assert sorted(abs(a-b) for a in [7*n,7*n-1] for b in range(0,2*n,2))==list(range(5*n+1,7*n+1))
    assert sum(range(1,4*n+1))%2==0
    assert n%2==1
# The requested single-swap example fails a necessary even-difference count.
E=sorted(set(range(1,16))-{11}|{16})
B=[36+x for x in E];T=set(range(1,46))-set(E)
assert 2*sum(x%2==0 for x in B)==16 and sum(x%2==0 for x in T)==14
# Verify the three-square insertion from its complete, frozen section32 witness.
raw=json.loads((root/'Verification/source-r5-m1-k2.json').read_text())
assert verify(raw,5,3)['status']=='PASS'
n=len(raw['B']);assert raw['A']==[2*n+1] and min(raw['B'])>max(raw['A']+raw['C'])
newB=[5*n+18,2*n+3,2*n+15,2*n+13,2*n+14,2*n+16]
newC=list(range(2*n,2*n+12,2))
edges=[[n+i,n+j] for X,Y in [([0,1],[0,1]),([2,3],[2,4]),([4,5],[3,5])] for i in X for j in Y]
out=dict(A=raw['A'],B=[x+15 for x in raw['B']]+newB,C=raw['C']+newC,D=[5*n+30,5*n+29],core_edges=raw['core_edges']+edges)
assert verify(out,8,3)['status']=='PASS'
print('PASS exact blocks, quasi parity obstruction and conditional three-square insertion')
