"""All-parameter residue-strip certificate for several D progressions.
k=E+J*t, period=J*n. Vertex slopes are zero or period in t.
"""
from collections import Counter

def certify(cert):
    parts=cert['parts'];n=sum(parts);m=cert['m0'];g=cert['B_step'];order=cert['B_order'];C=cert['C_affine'];prefix=cert.get('D_affine',[[0,d] for d in cert.get('D_fixed',[])]);offsets=cert['D_offsets'];E=len(prefix);J=len(offsets);p=J*n;Q=n*(m+E+2)
    if m<1 or g<1 or J<1 or sorted(order)!=list(range(n)) or len(C)!=n or any(d<0 for d in offsets):return None
    if len(set(d%p for d in offsets))!=J:return None
    A=cert.get('A_affine',[[p,Q-a] for a in range(m)])
    if len(A)!=m or any(s not in [0,p] for s,c in A+C+prefix):return None
    starts=[d-c if slope==0 else p+c-d for slope,c in C for d in offsets]
    if min(starts)<1 or len({(a-1)%p for a in starts})!=p:return None
    low=[];high=[]
    for a in starts:
        residue=(a-1)%p+1;u=(a-residue)//p;h=(Q-residue)//p+1
        if not 0<=u<=h:return None
        low.extend(residue+p*j for j in range(u));high.extend(residue+p*j for j in range(u,h))
    B=[g*i for i in order];fixed=[];affine=[];off=0;tmin=max(0,(1-E+J-1)//J)
    for size in parts:
        if size<2:return None
        for i in range(size):
            for j in [i,(i+1)%size]:
                slope,c=C[off+j];b=B[off+i]
                (affine if slope else fixed).append(c-b if slope else abs(c-b))
                if slope:tmin=max(tmin,(b-c)//p+1)
        off+=size
    for slope,c in C:
        for ds,d in prefix:
            if slope==ds:fixed.append(abs(c-d))
            else:
                constant=c-d if slope>ds else d-c
                affine.append(constant);tmin=max(tmin,(-constant)//p+1)
    for slope,c in A:
        for b in B:
            (affine if slope else fixed).append(c-b if slope else abs(c-b))
            if slope:tmin=max(tmin,(b-c)//p+1)
    if Counter(fixed)!=Counter(low) or Counter(affine)!=Counter(high):return None
    finite=[tuple(x) for x in A]+[(0,b) for b in B]+[tuple(x) for x in C]+[tuple(x) for x in prefix]
    for i,(a,c) in enumerate(finite):
        if a==0:
            if c<0:return None
            tmin=max(tmin,-((Q-c)//p))
        else:
            if c>Q:return None
            tmin=max(tmin,-(c//p))
        for b,d in finite[:i]:
            if a==b:
                if c==d:return None
            elif (d-c)%(a-b)==0:tmin=max(tmin,(d-c)//(a-b)+1)
        for delta in offsets:
            if a==0 and c>=delta and (c-delta)%p==0:return None
            if a==p and (c-delta)%p==0 and (c-delta)//p<=-1:return None
    if any(d-p>Q for d in offsets):return None
    return dict(t_min=tmin,k_min=E+J*tmin,k_residue=E%J,k_step=J,n=n,period=p,finite_residue_identity=True,affine_vertex_collisions_checked=True)

def construct(cert,m,k):
    proof=certify(cert)
    if proof is None:raise ValueError('not certified')
    E=len(cert.get('D_affine',cert.get('D_fixed',[])));J=len(cert['D_offsets']);p=proof['period'];n=proof['n'];m0=cert['m0'];g=cert['B_step']
    if (k-E)%J or (k-E)//J<proof['t_min'] or m<m0 or (m-m0)%g:raise ValueError('outside certified range')
    t=(k-E)//J;Q=n*(m0+E+2);q0=p*t+Q
    A=[a*t+c for a,c in cert.get('A_affine',[[p,Q-j] for j in range(m0)])]
    A.extend(q0+v*g*n-e for v in range(1,(m-m0)//g+1) for e in range(g))
    prefix=[a*t+c for a,c in cert.get('D_affine',[[0,d] for d in cert.get('D_fixed',[])])]
    return [A,[g*i for i in cert['B_order']],[a*t+c for a,c in cert['C_affine']],prefix+[d+p*l for d in cert['D_offsets'] for l in range(t)]]
