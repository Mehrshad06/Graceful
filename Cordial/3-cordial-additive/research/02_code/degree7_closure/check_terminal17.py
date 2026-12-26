"""Independent arithmetic and full outer-edge counts for every terminal table."""
from pathlib import Path
from itertools import product
import json
HERE=Path(__file__).resolve().parent
ROOT=HERE.parents[1] if HERE.parent.name=='02_code'else None
CERT=ROOT/'03_certificates/degree7_closure'if ROOT else HERE
def counts(v):return [v.count(i)for i in range(3)]
def balanced(v):return max(v)-min(v)<=1
def run():
    data=json.loads((CERT/'terminal17.json').read_text())
    patterns=json.loads((CERT/'negative17.json').read_text())
    assert len(patterns)==10
    assert {(tuple(v['rows']),v['actual_degree'],v['m'],v['k'])for v in data}=={(tuple(r),t,m,k)for r in patterns for t,m,k in product((7,10),range(1,4),range(1,4))}
    total=0
    for v in data:
        R=v['rows'];B=v['B'];assert len(R)==len(B)==17 and counts(B)==[5,6,6]
        h=[counts([B[i]for i,x in enumerate(R)if x>>j&1])for j in range(6)]
        cl=(sum(p[1]-p[2]for p in h))%3
        needed={(i,j,-i-j)for i,j in product(range(-7,8),repeat=2)if i*i+j*j+(i+j)**2<=72 and (i+2*j)%3==cl}
        # For sum-zero vectors, j-(-i-j)=i+2j.
        assert {tuple(x['error'])for x in v['records']}==needed
        for x in v['records']:
            z=x['reserve_word'];C=[]
            for _ in range(6):C.append(z%3);z//=3
            assert z==0
            A=[i for i,n in enumerate(x['A'])for _ in range(n)]
            D=[i for i,n in enumerate(x['D'])for _ in range(n)]
            assert len(A)==v['m']and len(D)==v['k']
            free=[0]*3+[1]*4+[2]*4
            V=counts(A+B+C+free+D)
            f=[27,25,25]if v['actual_degree']==7 else[25,26,26]
            working=[f[i]-x['error'][i]for i in range(3)]
            for j,p in enumerate(h):
                for c,n in enumerate(p):working[(c+C[j])%3]+=n
            if v['actual_degree']==10:
                cross=[0]*3
                for b in B:
                    for c in free+C:cross[(b+c)%3]+=1
                E=[a-b for a,b in zip(cross,working)]
            else:E=working
            for a in A:
                for b in B:E[(a+b)%3]+=1
            for d in D:
                for c in free+C:E[(c+d)%3]+=1
            assert balanced(V)and balanced(E)and sum(E)==17*(v['actual_degree']+v['m']+v['k'])
            total+=1
    return dict(status='PASS',patterns=10,terminal_tables=len(data),terminal_error_states=total,
                direct_and_complement=True,errors=0)
if __name__=='__main__':print(json.dumps(run(),indent=2))

