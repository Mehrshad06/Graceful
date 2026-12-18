"""Fixed residue completion table for the concentrated core criterion; all t."""
from functools import lru_cache
def canonical(n):
    q,s=divmod(n,3)
    return (q,q,q)if s==0 else(q+1,q,q)if s==1 else(q,q+1,q+1)
def compositions(n):return [(a,b,n-a-b)for a in range(n+1)for b in range(n-a+1)]
def balanced(v):return max(v)-min(v)<=1
def conv(a,b):return tuple(sum(a[i]*b[(j-i)%3]for i in range(3))for j in range(3))
@lru_cache(None)
def patch(tm,r,s,l):
    eps=0 if s==0 else 1 if s==1 else -1;extra=(tm*s)%3
    for a in compositions(r or 3):
        for d in compositions(l or 3):
            for b in range(3):
                for c in range(3):
                    be=[eps*int(i==b)for i in range(3)];ga=[eps*int(i==c)for i in range(3)]
                    V=[a[i]+d[i]+be[i]+ga[i]for i in range(3)]
                    x,y=conv(a,be),conv(ga,d);E=[x[i]+y[i]+extra*int(i==(b+c)%3)for i in range(3)]
                    if balanced(V)and balanced(E):return a,d,b,c
    raise AssertionError('constant residue table incomplete')
def complete(n,t,B,C,m,k):
    if min(m,k)<1:raise ValueError('positive outer sizes required')
    if tuple(B.count(i)for i in range(3))!=canonical(n)or tuple(C.count(i)for i in range(3))!=canonical(n):raise ValueError('canonical middle counts required')
    a,d,b,c=patch(t%3,m%3,n%3,k%3);mb=m%3 or 3;kb=k%3 or 3
    A=[i%3 for i in range(m-mb)]+[i for i in range(3)for _ in range(a[i])]
    D=[i%3 for i in range(k-kb)]+[i for i in range(3)for _ in range(d[i])]
    return {'m':m,'n':n,'k':k,'t':t,'A':A,'B':[(x+b)%3 for x in B],'C':[(x+c)%3 for x in C],'D':D}
