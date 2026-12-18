"""Recreate all 54 finite fixed-subgraph base witnesses by independent enumeration."""
import itertools,json
from pathlib import Path
from orbit_lift import fixed_verify

def enumerate_table():
    rows=[]
    for n in range(3):
        for t in range(n+1):
            adj=[[j for j in range(n)if t==n or(t==1 and j==i)]for i in range(n)]
            for m,k in itertools.product(range(1,4),repeat=2):
                N=m+2*n+k;found=None
                for tail in itertools.product(range(3),repeat=N-1):
                    x=(0,)+tail
                    V=[x.count(c)for c in range(3)]
                    if max(V)-min(V)>1:continue
                    w={'A':list(x[:m]),'B':list(x[m:m+n]),'C':list(x[m+n:m+2*n]),'D':list(x[m+2*n:])}
                    try:counts=fixed_verify(adj,w,m,k,n,n)
                    except ValueError:continue
                    found={'n':n,'t':t,'m':m,'k':k,**w,**counts};break
                assert found is not None,(n,t,m,k)
                rows.append(found)
    assert len(rows)==54
    return rows
if __name__=='__main__':
    Path(__file__).with_name('small_fixed_tails.json').write_text(json.dumps(enumerate_table(),indent=2));print('PASS 54 fixed base witnesses generated')
