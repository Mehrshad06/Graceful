"""Explicit sufficient constructions for every degree residue modulo three.

Supplied B labels are premises, not a universally guaranteed coloring.
"""
from core_completion import canonical
from finish_core import complete
from exact_ala import validate,verify

def profile_core(adj,B):
    n,t=validate(adj,1,1)
    if len(B)!=n or any(x not in (0,1,2)for x in B):raise ValueError('B labels')
    if tuple(B.count(i)for i in range(3))!=canonical(n):return None,{'status':'PREMISE_NOT_MET','reason':'noncanonical B'}
    profiles=[[0]*3 for _ in range(n)]
    for b,row in enumerate(adj):
        for c in row:profiles[c][B[b]]+=1
    h,d=divmod(t,3)
    if d==0:
        if any(v!=[h]*3 for v in profiles):return None,{'status':'PREMISE_NOT_MET','reason':'nonuniform neighborhood'}
        C=[i for i,k in enumerate(canonical(n))for _ in range(k)]
        return {'n':n,'t':t,'B':B[:],'C':C},{'status':'CONSTRUCTED','method':'UNIFORM_NEIGHBORHOODS'}
    P=[[]for _ in range(3)];Q=[[]for _ in range(3)]
    p=[[h+d*int(j==i)for j in range(3)]for i in range(3)]
    q=[[h+1-(3-d)*int(j==i)for j in range(3)]for i in range(3)]
    for c,v in enumerate(profiles):
        if v in p:P[p.index(v)].append(c)
        elif v in q:Q[q.index(v)].append(c)
        else:return None,{'status':'PREMISE_NOT_MET','reason':'unsupported neighborhood profile','profile':v}
    nn,s=divmod(n,3);H=sum(map(len,Q if d==1 else P))
    loss=(h*s)if d==1 else(0 if s==0 else 2*h+1 if s==1 else h)
    g=nn-loss-H;r=H%3
    if g<r:return None,{'status':'PREMISE_NOT_MET','reason':'insufficient buffers','H':H,'g':g,'required':r}
    C=[None]*n
    def assign(pool,counts):
        for color,count in enumerate(counts):
            for _ in range(count):C[pool.pop()]=color
    if d==1:
        if s==1:assign(P[0],[h+1,h,h])
        if s==2:assign(P[1],[h,h,h+1]);assign(P[2],[h,h+1,h])
        blocks=[]
        for i in range(3):
            while Q[i]:blocks.append((i,P[i].pop(),P[i].pop(),Q[i].pop()))
        triples=[[P[i].pop()for i in range(3)]for _ in range(g)]
        assert not any(P)
        for _ in range(r):
            i,a,b,z=blocks.pop();tri=triples.pop();C[a]=1;C[b]=2;C[z]=0
            for j,v in enumerate(tri):C[v]=(i-j)%3
    else:
        if s==1:assign(Q[1],[h+1,h+1,h]);assign(Q[2],[h+1,h,h+1])
        if s==2:assign(Q[0],[h,h+1,h+1])
        blocks=[]
        for i in range(3):
            while P[i]:blocks.append((i,P[i].pop(),Q[i].pop(),Q[i].pop()))
        triples=[[Q[i].pop()for i in range(3)]for _ in range(g)]
        assert not any(Q)
        for _ in range(r):
            i,p,a,b=blocks.pop();tri=triples.pop();C[p]=0;C[a]=1;C[b]=2
            for j,v in enumerate(tri):C[v]=(i-j)%3
    assert len(blocks)%3==0
    size=len(blocks)//3
    for index,(_,a,b,c)in enumerate(blocks):C[a]=C[b]=C[c]=index//size
    for tri in triples:
        for j,v in enumerate(tri):C[v]=j
    assert None not in C and tuple(C.count(i)for i in range(3))==canonical(n)
    E=[0]*3
    for b,row in enumerate(adj):
        for c in row:E[(B[b]+C[c])%3]+=1
    K,rem=divmod(n*t,3);assert E==[K+rem,K,K]
    return {'n':n,'t':t,'B':B[:],'C':C},{'status':'CONSTRUCTED','method':'PROFILE_RESIDUE_'+str(d),'h':h,'H':H,'g':g,'buffers':r}

def construct(adj,B,m,k):
    core,meta=profile_core(adj,B)
    if core is None:return {'status':'UNKNOWN','metadata':meta}
    n,t=core['n'],core['t'];w=complete(n,t,core['B'],core['C'],m,k)
    return {'status':'YES','witness':w,'metadata':meta,'verification':verify(adj,w)}
