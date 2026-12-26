"""Integer-only independent certificate checks. No constructor, SciPy or search modules are imported."""
from pathlib import Path
from itertools import combinations,product
from collections import Counter
import json,math

HERE=Path(__file__).resolve().parent
CERT=HERE if (HERE/'closed_cases.json').exists() else HERE.parents[1]/'03_certificates'/'n16_degree7'
def read(name):return json.loads((CERT/name).read_text(encoding='utf8'))
def columns(r):return [sum(1<<i for i,x in enumerate(r)if (x>>j)&1)for j in range(6)]
def signature(c):
    multiplicity=[sum((p>>i)&1 for p in c)for i in range(16)]
    return tuple(sorted((tuple(sorted((p&q).bit_count()for q in c if q!=p)),
                         tuple(sum(((p>>i)&1) for i in range(16)if multiplicity[i]==k)for k in range(1,7)))
                        for p in c))
def pool(r,sigs):
    c=columns(r)
    S=sum((p&q).bit_count()for p,q in combinations(c,2))
    loads=[sum((p&q).bit_count()for q in c)-7 for p in c]
    out=[]
    for comb in combinations(range(16),7):
        p=sum(1<<i for i in comb)
        if p in c:out.append(p);continue
        a=[(p&q).bit_count()for q in c]
        allow=True
        for j in range(6):
            s=S-loads[j]+sum(a)-a[j]
            if s<S or s==S and signature(c[:j]+[p]+c[j+1:])not in sigs:
                allow=False;break
        if allow:out.append(p)
    return out

def counts(v):return tuple(v.count(i)for i in range(3))
def balanced(v):return max(v)-min(v)<=1
def error_class(e):return (e[1]-e[2])%3
def raw_count(g,B,C):
    assert len(g)==len(B)==len(C)and all(len(r)==len(set(r))==7 for r in g)
    assert all(sum(j in r for r in g)==7 for j in range(len(g)))
    return tuple(sum((B[i]+C[j])%3==k for i,row in enumerate(g)for j in row)for k in range(3))

def partitions(n,small=2):
    if n==0:yield []
    for k in range(small,n+1):
        for rest in partitions(n-k,k):yield [k]+rest

def run():
    cases=read('closed_cases.json');assert len(cases)==27
    sigs={signature(columns(v['rows']))for v in cases}
    counters=Counter()
    for v in cases:
        r=v['rows'];assert len(r)==16
        c=pool(r,sigs);assert len(c)==v['candidate_count']
        if v['status']=='EXCLUDED_EXACT_DUAL':
            w=v['weights']
            actual=sum((7-x.bit_count())*a for x,a in zip(r,w))
            bound=max(sum(w[i]for i in range(16)if p>>i&1)for p in c)
            assert actual==v['required']and bound==v['column_bound']and actual>10*bound
        elif v['status']=='K7_PLUS_NINE':
            block=columns(r)[5];assert block.bit_count()==7
            assert all(p==block or (p&block)==0 for p in c)
        elif v['status']=='TERMINAL_AWARE':assert len(c)==7473
        else:raise AssertionError(v['status'])
        counters[v['status']]+=1
    assert counters==dict(EXCLUDED_EXACT_DUAL=24,K7_PLUS_NINE=2,TERMINAL_AWARE=1)
    cores=read('nine_classes.json')
    assert sorted(v['parts']for v in cores)==sorted(partitions(9))
    for v in cores:
        assert counts(v['B'])==counts(v['C'])==(3,3,3)
        assert raw_count(v['adjacency'],v['B'],v['C'])==(21,21,21)
        missing=[sorted(set(range(9))-set(r))for r in v['adjacency']]
        start=0
        for k in v['parts']:
            for i in range(k):assert missing[start+i]==sorted([start+i,start+(i+1)%k])
            start+=k
    r=next(v['rows']for v in cases if v['status']=='TERMINAL_AWARE')
    terminals=read('terminal.json');assert sorted((v['m'],v['k'])for v in terminals)==list(product(range(1,4),repeat=2))
    states=0
    for v in terminals:
        B=v['B'];assert counts(B)==(6,5,5)
        h=[counts([B[i]for i,x in enumerate(r)if (x>>j)&1])for j in range(6)]
        cl=error_class(tuple(sum(p[i]for p in h)for i in range(3)))
        needed={(i,j,-i-j)for i in range(-7,8)for j in range(-7,8)
                if i*i+j*j+(i+j)**2<=72 and error_class((i,j,-i-j))==cl}
        assert {tuple(x['error'])for x in v['records']}==needed
        m,k=v['m'],v['k']
        for x in v['records']:
            word=x['reserve_word'];C=[]
            for _ in range(6):C.append(word%3);word//=3
            assert word==0 and len(C)==6
            assert sum(x['A'])==m and sum(x['D'])==k
            A=[i for i,n in enumerate(x['A'])for _ in range(n)]
            D=[i for i,n in enumerate(x['D'])for _ in range(n)]
            free=[0]*4+[1]*3+[2]*3
            V=counts(B+free+C+A+D)
            E=[24-x['error'][0],23-x['error'][1],23-x['error'][2]]
            for j,p in enumerate(h):
                for color,n in enumerate(p):E[(color+C[j])%3]+=n
            for a in A:
                for b in B:E[(a+b)%3]+=1
            for d in D:
                for c in free+C:E[(c+d)%3]+=1
            assert balanced(V)and balanced(E)and sum(E)==112+16*(m+k)
            states+=1
    assert states==379
    return dict(status='PASS',classified_patterns=dict(counters),nine_vertex_classes=len(cores),
                terminal_outer_bases=9,terminal_error_states=states,errors=0)

if __name__=='__main__':
    assert __debug__
    print(json.dumps(run(),indent=2))

