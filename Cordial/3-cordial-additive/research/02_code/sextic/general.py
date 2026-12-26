"""Degree-independent construction using private neighbours, chapter 24."""
from solve6 import validate,verify,canonical,complete,contribution,histogram,norm,permutations
import sys,json
from pathlib import Path

def weights(d):
    a=[]
    r=0
    while r<d:
        w=min(r+1,2*d//3,d-r)
        a.append(w)
        r+=w
    return a

def moves(x,a):
    x=list(x)
    assert sum(x)==0 and max(map(abs,x))<=sum(a)
    digits=[]
    R=sum(a)
    for w in reversed(a):
        R-=w
        z=[0]*3
        if max(map(abs,x))>R:
            z[x.index(max(x))]=1
            z[x.index(min(x))]=-1
        digits.append(z)
        x=[u-w*v for u,v in zip(x,z)]
        assert max(map(abs,x))<=R
    return digits[::-1]

def choose(cols,q):
    J=list(range(q))
    load=[0]*len(cols)
    for j in J:
        for i in cols[j]:load[i]+=1
    while True:
        changed=False
        for ix,j in enumerate(J):
            for i in cols[j]:load[i]-=1
            def cost(k):return sum(load[i] for i in cols[k])
            baseline=cost(j)
            if baseline>len(cols[j])//3:
                J[ix]=next(k for k in range(len(cols)) if k not in J and cost(k)<baseline)
                changed=True
            for i in cols[J[ix]]:load[i]+=1
        if not changed:return J,load

def solve(adj,m,k):
    n,t=validate(adj,m,k)
    d=min(t,n-t)
    if d<7:return {'status':'UNKNOWN','reason':'use earlier chapters'}
    a=weights(d)
    if n<18*d*len(a):return {'status':'UNKNOWN','sufficient_bound':18*d*len(a)}
    comp=t>d
    cols=[[]for _ in adj]
    for i,row in enumerate(adj):
        for j in (sorted(set(range(n))-set(row)) if comp else row):cols[j].append(i)
    J,load=choose(cols,6*len(a))
    B=[0 if v else None for v in load]
    for g,w in enumerate(a):
        for j in J[6*g+3:6*g+6]:
            private=[i for i in cols[j] if load[i]==1]
            assert len(private)>=w
            for i in private[:w]:B[i]=1
    fill=iter([i for i,c in enumerate(canonical(n))for _ in range(c-B.count(i))])
    B=[next(fill) if v is None else v for v in B]
    C=[None]*n
    H=[histogram([B[i] for i in col])for col in cols]
    s=n%3
    extra=int(s!=0)-n*t%3 if comp else n*t%3
    E=[(s*d-extra)//3+extra*(i==0)for i in range(3)]
    R=set(J)
    rest=[i for i in range(n)if i not in R]
    def step(ids,labels):
        def error(word):
            return [x-y for x,y in zip(E,contribution([H[i]for i in ids],word))]
        word=min(permutations(labels),key=lambda v:norm(error(v)))
        E[:]=error(word)
        for i,c in zip(ids,word):C[i]=c
    step(rest[:s],[(),(0,),(1,2)][s])
    for j in range(s,len(rest),3):
        E=[x+d for x in E]
        step(rest[j:j+3],(0,1,2))
    assert sum(E)==0 and (E[1]-E[0])%3==0
    X=[(E[(i+1)%3]-E[i])//3 for i in range(3)]
    digits=moves(X,a)
    for g,z in enumerate(digits):
        word=[i for sign in (-1,1) for i in range(3) for _ in range(1+sign*z[i])]
        for j,c in zip(J[6*g:6*g+6],word):C[j]=c
    assert contribution(H,C)==tuple((n*d-extra)//3+extra*(i==0) for i in range(3))
    w=complete(n,t,B,C,m,k)
    return dict(status='YES',weights=a,correction=X,digits=digits,witness=w,verification=verify(adj,w))

if __name__=='__main__':
    src,m,k,out=sys.argv[1:]
    adj=json.loads(Path(src).read_text(encoding='utf-8-sig'))['adjacency']
    Path(out).write_text(json.dumps(solve(adj,int(m),int(k)),indent=2),encoding='utf8')

