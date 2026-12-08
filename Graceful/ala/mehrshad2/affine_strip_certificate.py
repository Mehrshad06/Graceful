"""Exact all-parameter proof for arbitrary affine C labels and D AP streams.

All streams use the same positive step s, but their starts and lengths may
have arbitrary integer slopes. A stream may pass across a C label. Splitting
r modulo s makes every crossing index affine. No sampled parameter decides
acceptance: a finite signed endpoint identity proves every edge difference.
"""
from collections import Counter
from math import ceil

class Rejected(ValueError):pass
def add(a,b):return (a[0]+b[0],a[1]+b[1])
def neg(a):return (-a[0],-a[1])
def sub(a,b):return add(a,neg(b))
def mul(a,t):return (a[0]*t,a[1]*t)
def eventually_nonnegative(a):return a[0]>0 or (a[0]==0 and a[1]>=0)

def core_spec(parts, circulant_degree=None):
    n=sum(parts)
    if circulant_degree is not None:
        if parts not in ([n],(n,)) or type(circulant_degree)!=int or not 1<=circulant_degree<n:
            raise ValueError('circulant core requires one size n and 1 <= degree < n')
        return circulant_degree,[(i,(i+j)%n) for i in range(n) for j in range(circulant_degree)]
    edges=[];off=0
    for size in parts:
        edges.extend((off+i,off+(i+j)%size) for i in range(size) for j in (0,1))
        off+=size
    return 2,edges

def certify_case(cert,rho):
    s=cert['step'];parts=cert['parts'];n=sum(parts);umin=0
    degree,edges=core_spec(parts,cert.get('circulant_degree'))
    def transform(a):return (a[0]*s,a[0]*rho+a[1])
    def ge(a,bound=0):
        nonlocal umin
        slope,const=a
        if slope<0 or (slope==0 and const<bound):raise Rejected('eventual affine inequality fails')
        if slope>0:umin=max(umin,-((const-bound)//slope))
    def avoid(a):
        nonlocal umin
        if a==(0,0):raise Rejected('permanent finite vertex collision')
        if a[0] and (-a[1])%a[0]==0:umin=max(umin,(-a[1])//a[0]+1)
    A,B,C,D=[[transform(x) for x in cert[key]] for key in ['A','B','C','D']]
    if len(B)!=n or len(C)!=n:raise Rejected('core cardinality')
    streams=[];k=(0,len(D))
    for item in cert['streams']:
        st=transform(item['start']);ln=transform(item['length']);k=add(k,ln)
        if ln==(0,0):continue
        ge(ln,1);streams.append((st,ln))
    ge(k,1);q=mul(add(k,(0,len(A)+degree)),n)
    finite=A+B+C+D
    for i,x in enumerate(finite):
        ge(x);ge(sub(q,x))
        for y in finite[:i]:avoid(sub(x,y))
    for st,ln in streams:
        end=add(st,mul(sub(ln,(0,1)),s));ge(st);ge(sub(q,end))
        for x in finite:
            dif=sub(x,st)
            if dif[1]%s:continue
            assert dif[0]%s==0
            index=(dif[0]//s,dif[1]//s)
            if eventually_nonnegative(sub(neg(index),(0,1))):ge(neg(index),1)
            elif eventually_nonnegative(sub(index,ln)):ge(sub(index,ln))
            else:raise Rejected('finite vertex eventually lies in a D stream')
    for j,(st,ln) in enumerate(streams):
        en=add(st,mul(sub(ln,(0,1)),s))
        for t,l in streams[:j]:
            if (st[1]-t[1])%s:continue
            e=add(t,mul(sub(l,(0,1)),s))
            if eventually_nonnegative(sub(sub(st,e),(0,1))):ge(sub(st,e),1)
            elif eventually_nonnegative(sub(sub(t,en),(0,1))):ge(sub(t,en),1)
            else:raise Rejected('D streams eventually overlap')
    boundary=Counter();pieces=0
    def interval(start,length):
        nonlocal pieces
        if length==(0,0):return
        ge(length,1);ge(start,1)
        boundary[start]+=1;boundary[add(start,mul(length,s))]-=1;pieces+=1
    def single(x,y):
        dif=sub(x,y)
        if not eventually_nonnegative(dif):dif=neg(dif)
        ge(dif,1);interval(dif,(0,1))
    for a in A:
        for b in B:single(a,b)
    for i,j in edges:single(B[i],C[j])
    for c in C:
        for d in D:single(c,d)
        for st,ln in streams:
            z=sub(c,st)
            assert z[0]%s==0
            h=(z[0]//s,-((-z[1])//s)) # ceil((C-D_start)/s)
            if eventually_nonnegative(neg(h)):ge(neg(h));h=(0,0)
            elif eventually_nonnegative(sub(h,ln)):ge(sub(h,ln));h=ln
            else:ge(h);ge(sub(ln,h))
            # Left and right absolute differences, each in increasing order.
            interval(sub(z,mul(sub(h,(0,1)),s)),h)
            interval(sub(mul(h,s),z),sub(ln,h))
    # (1-x^s) sum_{e=1}^q x^e = sum_{i=1}^s(x^i-x^(q+i)).
    for i in range(1,s+1):boundary[(0,i)]-=1;boundary[add(q,(0,i))]+=1
    residual={str(key):v for key,v in boundary.items() if v}
    if residual:raise Rejected('signed affine endpoint identity fails: '+str(residual)[:240])
    return dict(parameter_residue=rho,parameter_step=s,u_min=umin,parameter_min=s*umin+rho,pieces=pieces,identity='exact signed affine endpoint cancellation',vertex_collisions='excluded for the entire stated residue class')

def certify(cert):
    if type(cert['step'])!=int or cert['step']<1:raise ValueError('positive integer stream step required')
    parts=cert['parts']
    if not parts or any(type(v)!=int or v<2 for v in parts) or sum(parts)<3:raise ValueError('valid integer core partition required')
    if not cert['A'] or len(cert['B'])!=sum(parts) or len(cert['C'])!=sum(parts):raise ValueError('positive outer size and correct core cardinalities required')
    pairs=[x for key in ['A','B','C','D'] for x in cert[key]]
    pairs.extend(x for stream in cert['streams'] for x in [stream['start'],stream['length']])
    if any(not isinstance(x,(list,tuple)) or len(x)!=2 or any(type(v)!=int for v in x) for x in pairs):raise ValueError('exact integer affine coefficients required')
    cases=[];rejected=[]
    for rho in range(cert['step']):
        try:cases.append(certify_case(cert,rho))
        except Rejected as e:rejected.append(dict(residue=rho,reason=str(e)))
    return dict(cases=cases,rejected=rejected,all_residues=not rejected)

def construct(cert,r):
    if type(r)!=int or r<0:raise ValueError('nonnegative integer parameter required')
    proof=certify(cert)
    if not any(r%case['parameter_step']==case['parameter_residue'] and r>=case['parameter_min'] for case in proof['cases']):raise ValueError('parameter outside proved residue classes or thresholds')
    def val(a):return a[0]*r+a[1]
    L=[[val(x) for x in cert[key]] for key in ['A','B','C','D']]
    for item in cert['streams']:
        st=val(item['start']);ln=val(item['length'])
        if ln<0:raise ValueError('negative progression length')
        L[3].extend(st+cert['step']*i for i in range(ln))
    return L
