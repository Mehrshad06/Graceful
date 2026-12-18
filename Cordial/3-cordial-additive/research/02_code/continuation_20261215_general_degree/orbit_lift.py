"""Order-three automorphism lifting, valid independently of degree.

The fixed induced Ala subgraph must have a verified labeling. Small fixed parts
(equal sizes <=2) are handled by a finite base table, including degree zero.
"""
import json
from pathlib import Path
from exact_ala import validate,verify

def cycles(p,n):
    if sorted(p)!=list(range(n)):raise ValueError('not a permutation')
    if any(p[p[p[i]]]!=i for i in range(n)):raise ValueError('permutation cubed is not identity')
    seen=set();fixed=[];triples=[]
    for i in range(n):
        if i in seen:continue
        if p[i]==i:fixed.append(i);seen.add(i)
        else:
            triple=[i,p[i],p[p[i]]];assert len(set(triple))==3;triples.append(triple);seen.update(triple)
    return fixed,triples

def fixed_verify(adj,w,m,k,nb,nc):
    V=[0]*3;E=[0]*3
    for key,size in [('A',m),('B',nb),('C',nc),('D',k)]:
        if len(w[key])!=size or any(c not in(0,1,2)for c in w[key]):raise ValueError('fixed label sizes')
        for c in w[key]:V[c]+=1
    for a in w['A']:
        for b in w['B']:E[(a+b)%3]+=1
    for b,row in enumerate(adj):
        for c in row:E[(w['B'][b]+w['C'][c])%3]+=1
    for c in w['C']:
        for d in w['D']:E[(c+d)%3]+=1
    if max(V)-min(V)>1 or max(E)-min(E)>1:raise ValueError('fixed witness is not cordial')
    return {'V':V,'E':E}

def small_fixed(adj,m,k,n):
    if n>2 or len(adj)!=n:raise ValueError('small fixed side size')
    if n==0:return {'A':[i%3 for i in range(m)],'B':[],'C':[],'D':[(m+i)%3 for i in range(k)]}
    degrees=[len(r)for r in adj];d=degrees[0]if n else 0
    if degrees!=[d]*n or any(sum(j in row for row in adj)!=d for j in range(n)):return None
    table=json.loads(Path(__file__).with_name('small_fixed_tails.json').read_text())
    mb=(m-1)%3+1;kb=(k-1)%3+1
    row=next(x for x in table if (x['n'],x['t'],x['m'],x['k'])==(n,d,mb,kb))
    w={key:row[key][:]for key in ['A','B','C','D']}
    if n==2 and d==1:
        paired=w['C'][:]
        for b in range(n):w['C'][adj[b][0]]=paired[b]
    w['A']=[i%3 for i in range(m-mb)]+w['A'];w['D']=[i%3 for i in range(k-kb)]+w['D']
    fixed_verify(adj,w,m,k,n,n)
    return w

def construct(adj,pB,pC,m,k,fixed_witness=None):
    n,t=validate(adj,m,k);fb,tb=cycles(pB,n);fc,tc=cycles(pC,n)
    sets=[set(row)for row in adj]
    if any({pC[j]for j in adj[i]}!=sets[pB[i]] for i in range(n)):raise ValueError('permutations do not preserve edges')
    index={c:i for i,c in enumerate(fc)};small=[[index[c]for c in adj[b]if c in index]for b in fb]
    fixed=fixed_witness
    if fixed is None and len(fb)==len(fc)<=2:fixed=small_fixed(small,m,k,len(fb))
    if fixed is None:return {'status':'UNKNOWN','reason':'fixed subgraph needs a cordial witness','fixed_B':fb,'fixed_C':fc,'fixed_adjacency':small}
    counts=fixed_verify(small,fixed,m,k,len(fb),len(fc));B=[None]*n;C=[None]*n
    for i,b in enumerate(fb):B[b]=fixed['B'][i]
    for i,c in enumerate(fc):C[c]=fixed['C'][i]
    for labels,triples in [(B,tb),(C,tc)]:
        for triple in triples:
            for j,v in enumerate(triple):labels[v]=j
    w={'m':m,'n':n,'k':k,'t':t,'A':fixed['A'][:],'B':B,'C':C,'D':fixed['D'][:]}
    return {'status':'YES','witness':w,'verification':verify(adj,w),'metadata':{'method':'ORDER_THREE_ORBIT_LIFT','fixed_B':fb,'fixed_C':fc,'fixed_counts':counts,'B_orbits':tb,'C_orbits':tc}}
