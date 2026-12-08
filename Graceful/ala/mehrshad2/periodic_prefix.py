"""Finite all-k certificates for an exceptional D prefix plus an AP.
The C slopes are zero or n. A finite numerical scan is not a certificate.
"""
from collections import Counter

def certify(cert):
    parts=cert['parts'];n=sum(parts);m=cert['m0'];g=cert['B_step'];order=cert['B_order'];delta=cert['D_start'];C=cert['C_affine'];prefix=cert.get('D_affine',[[0,d] for d in cert.get('D_fixed',[])]);E=len(prefix)
    if m<1 or g<1 or sorted(order)!=list(range(n)) or len(C)!=n or delta<0:return None
    if any(s not in [0,n] for s,c in C+prefix):return None
    starts=[delta-c if slope==0 else n*(E+1)+c-delta for slope,c in C]
    if min(starts)<1 or len({(a-1)%n for a in starts})!=n:return None
    low=[];high=[]
    for a in starts:
        residue=(a-1)%n+1;t=(a-residue)//n
        if not 0<=t<=m+E+2:return None
        low.extend(residue+n*j for j in range(t));high.extend(residue+n*j for j in range(t-E,m+2))
    B=[g*i for i in order];fixed=[];affine=[];off=0;kmin=max(1,E)
    for size in parts:
        if size<2:return None
        for i in range(size):
            for j in [i,(i+1)%size]:
                slope,c=C[off+j];b=B[off+i]
                (affine if slope else fixed).append(c-b if slope else abs(c-b))
                if slope:kmin=max(kmin,(b-c)//n+1)
        off+=size
    for slope,c in C:
        for ds,d in prefix:
            if slope==ds:fixed.append(abs(c-d))
            else:
                constant=c-d if slope>ds else d-c
                affine.append(constant);kmin=max(kmin,(-constant)//n+1)
    A=cert.get('A_affine',[[n,n*(m+2)-a] for a in range(m)])
    if len(A)!=m or any(s not in [0,n] for s,c in A):return None
    for slope,c in A:
        for b in B:
            (affine if slope else fixed).append(c-b if slope else abs(c-b))
            if slope:kmin=max(kmin,(b-c)//n+1)
    if Counter(fixed)!=Counter(low) or Counter(affine)!=Counter(high):return None
    finite=[tuple(x) for x in A]+[(0,b) for b in B]+[tuple(x) for x in C]+[tuple(x) for x in prefix]
    # Check every possible affine collision, not just sampled parameter values.
    for i,(a,c) in enumerate(finite):
        if a==0:
            if c<0:return None
            kmin=max(kmin,-((n*(m+2)-c)//n))
        else:
            if c>n*(m+2):return None
            kmin=max(kmin,-(c//n))
        for b,d in finite[:i]:
            if a==b:
                if c==d:return None
            elif (d-c)%(a-b)==0:kmin=max(kmin,(d-c)//(a-b)+1)
        if a==0:
            if c>=delta and (c-delta)%n==0:return None
        elif (c-delta)%n==0 and (c-delta)//n<=-E-1:return None
    if delta-n*(E+1)>n*(m+2):return None
    return dict(k_min=kmin,n=n,exception_count=E,finite_residue_identity=True,affine_vertex_collisions_checked=True)

def construct(cert,m,k):
    proof=certify(cert)
    if proof is None or k<proof['k_min']:raise ValueError('outside certified parameter range')
    m0=cert['m0'];g=cert['B_step'];n=proof['n'];E=proof['exception_count']
    if m<m0 or (m-m0)%g:raise ValueError('outer m residue not certified')
    q0=n*(k+m0+2);A=[a*k+c for a,c in cert.get('A_affine',[[n,n*(m0+2)-j] for j in range(m0)])]
    A.extend(q0+t*g*n-e for t in range(1,(m-m0)//g+1) for e in range(g))
    prefix=[a*k+c for a,c in cert.get('D_affine',[[0,d] for d in cert.get('D_fixed',[])])]
    return [A,[g*i for i in cert['B_order']],[a*k+c for a,c in cert['C_affine']],prefix+[cert['D_start']+n*l for l in range(k-E)]]
