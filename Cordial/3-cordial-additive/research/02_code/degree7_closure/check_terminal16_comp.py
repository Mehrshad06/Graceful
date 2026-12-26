from pathlib import Path
from itertools import product
import json
HERE=Path(__file__).resolve().parent
ROOT=HERE.parents[1] if HERE.parent.name=='02_code'else None
CERT=ROOT/'03_certificates/degree7_closure'if ROOT else HERE
def counts(v):return [v.count(i)for i in range(3)]
def bal(v):return max(v)-min(v)<=1
def run():
    data=json.loads((CERT/'terminal16_comp.json').read_text())
    assert sorted((v['m'],v['k'])for v in data)==list(product(range(1,4),repeat=2))
    total=0
    for v in data:
        B=v['B'];R=v['rows'];assert counts(B)==[6,5,5]
        h=[counts([B[i]for i,x in enumerate(R)if x>>j&1])for j in range(6)]
        cl=sum(p[1]-p[2]for p in h)%3
        needed={(i,j,-i-j)for i,j in product(range(-7,8),repeat=2)if i*i+j*j+(i+j)**2<=72 and (i+2*j)%3==cl}
        assert {tuple(x['error'])for x in v['records']}==needed
        for row in v['records']:
            z=row['reserve_word'];C=[]
            for _ in range(6):C.append(z%3);z//=3
            free=[0]*4+[1]*3+[2]*3
            A=[i for i,n in enumerate(row['A'])for _ in range(n)]
            D=[i for i,n in enumerate(row['D'])for _ in range(n)]
            assert len(A)==v['m']and len(D)==v['k']
            working=[24-row['error'][0],23-row['error'][1],23-row['error'][2]]
            for j,p in enumerate(h):
                for c,n in enumerate(p):working[(c+C[j])%3]+=n
            cross=[0]*3
            for b in B:
                for c in free+C:cross[(b+c)%3]+=1
            E=[a-b for a,b in zip(cross,working)]
            for a in A:
                for b in B:E[(a+b)%3]+=1
            for d in D:
                for c in free+C:E[(c+d)%3]+=1
            assert bal(counts(B+free+C+A+D))and bal(E)
            assert sum(E)==16*(9+v['m']+v['k']);total+=1
    return dict(status='PASS',terminal_outer_bases=9,error_states=total,actual_degree=9,errors=0)
if __name__=='__main__':print(json.dumps(run(),indent=2))

