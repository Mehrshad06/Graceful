"""Independent finite arithmetic tests for the K7,7 interface."""
from pathlib import Path
from itertools import product
import json
W=Path(__file__).resolve().parent
if W.parent.name=='02_code': W=W.parents[1]/'03_certificates/degree7_closure'
def comp(n):return [(i,j,n-i-j)for i in range(n+1)for j in range(n-i+1)]
def conv(a,b):return [sum(a[j]*b[(i-j)%3]for j in range(3))for i in range(3)]
def plus(*v):return [sum(x)for x in zip(*v)]
def balanced(v):return max(v)-min(v)<=1
def can(n):
    q,s=divmod(n,3)
    return [q,q,q]if s==0 else[q+1,q,q]if s==1 else[q,q+1,q+1]
def rotate(v,b):return [v[(i-b)%3]for i in range(3)]
def complete_counts(n,kernel):
    middle=can(n);out=[]
    for m,k in product(range(1,4),repeat=2):
        solution=None
        for A in comp(m):
            for D in comp(k):
                for b,c in product(range(3),repeat=2):
                    B,C=rotate(middle,b),rotate(middle,c)
                    V=plus(A,B,C,D)
                    E=plus(conv(A,B),rotate(kernel,(b+c)%3),conv(C,D))
                    if balanced(V)and balanced(E):
                        solution=dict(m=m,k=k,A=A,D=D,b=b,c=c,vertices=V,edges=E);break
                if solution:break
            if solution:break
        assert solution
        out.append(solution)
    return out
def run():
    obstructions=json.loads((W/'actual_extension_obstructions.json').read_text())
    trials=0
    for v in obstructions:
        n,m,k=v['n'],v['m'],v['k'];w=v['witness']
        assert [len(w[z])for z in 'ABCD']==[m,n,n,k]
        V=[0]*3;E=[0]*3
        for z in 'ABCD':
            for c in w[z]:V[c]+=1
        for a in w['A']:
            for b in w['B']:E[(a+b)%3]+=1
        for i,row in enumerate(v['adjacency']):
            for j in row:E[(w['B'][i]+w['C'][j])%3]+=1
        for c in w['C']:
            for d in w['D']:E[(c+d)%3]+=1
        assert balanced(V)and balanced(E)
        A=[w['A'].count(i)for i in range(3)]
        D=[w['D'].count(i)for i in range(3)]
        for B in comp(7):
            for C in comp(7):
                trials+=1
                assert not(balanced(plus(V,B,C))and balanced(plus(E,conv(A,B),conv(B,C),conv(C,D))))
    arithmetic=[]
    for r in (10,11,12):
        q,s=divmod(r,3);old=can(r)
        # P and M mean concentrated and opposite balanced edge modes, respectively.
        if s==0:
            shift=(0,0);B=C=[3,2,2];mode='P';kernel=[7*r//3]*3
        elif s==1:
            shift=(1,2);B=[2,2,3];C=[2,3,2];mode='P';kernel=[7*r//3+1,7*r//3,7*r//3]
        else:
            shift=(0,0);B=C=[3,2,2];mode='M_REQUIRED';kernel=[7*r//3,7*r//3+1,7*r//3+1]
        beta=plus(rotate(old,shift[0]),B);gamma=plus(rotate(old,shift[1]),C)
        e=plus(rotate(kernel,sum(shift)%3),conv(B,C))
        N=r+7
        assert beta==gamma==can(N)
        assert e==[7*N//3+(7*N%3)*(i==0)for i in range(3)]
        seeds=complete_counts(N,e)
        arithmetic.append(dict(r_residue=s,required_mode=mode,kernel_after=e,outer_bases=seeds))
    out=dict(status='PASS',unrestricted_fixed_label_extension=False,
             actual_counterexamples=len(obstructions),exhaustive_block_pairs=trials,
             conditional_residue_interfaces=3,conditional_outer_checks=27,
             missing_interface='Opposite balanced core mode for r=2 mod 3; cannot infer it from mere Ala cordiality.',
             errors=0)
    assert json.loads(json.dumps(arithmetic))==json.loads((W/'component_interfaces.json').read_text())
    return out
if __name__=='__main__':print(json.dumps(run(),indent=2))

