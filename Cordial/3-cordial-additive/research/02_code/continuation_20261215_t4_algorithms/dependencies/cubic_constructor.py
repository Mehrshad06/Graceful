"""Construct a strong additive-Z3 witness for a finite SIMPLE cubic bipartite core.

No search over vertex labels. Steps: perfect matching; balanced proper coloring
of the resulting cycle multigraph; cancellation of six directed root types.
"""
from collections import Counter
import argparse,json
from pathlib import Path

ROOTS=((1,-1,0),(0,1,-1),(-1,0,1))
def canonical(n):
    q,r=divmod(n,3)
    return (q,q,q) if r==0 else (q+1,q,q) if r==1 else (q,q+1,q+1)
def counts(xs):return tuple(xs.count(i) for i in range(3))
def rotate(v,c):return tuple(v[(i-c)%3] for i in range(3))
def root_type(profile):
    v=tuple(x-1 for x in profile)
    if v==(0,0,0):return None
    for sign in [1,-1]:
        for i,p in enumerate(ROOTS):
            if v==tuple(sign*x for x in p):return sign,i
    raise ValueError('monochromatic neighborhood; cycle coloring is required')

def assign_roots(types,check=True):
    """Balanced rotations whose root sum vanishes. Returns None only for
    n=3q, exactly one zero, and K opposite pairs all in one root direction.
    Such an exceptional list cannot arise from the matching/cycle construction.
    """
    n=len(types);P=[[]for _ in range(3)];N=[[]for _ in range(3)];zeros=[]
    for j,t in enumerate(types):
        if t is None:zeros.append(j)
        elif t[0]==1:P[t[1]].append(j)
        else:N[t[1]].append(j)
    total=tuple(sum(0 if t is None else t[0]*ROOTS[t[1]][r] for t in types) for r in range(3))
    expect=tuple(3*canonical(n)[r]-n for r in range(3))
    if total!=expect:raise ValueError('root sum is incompatible with canonical B counts')
    C=[None]*n;pairs=[];triangles=[]
    for i in range(3):
        while P[i] and N[i]:pairs.append((i,P[i].pop(),N[i].pop()))
    # The remainder has one sign in each direction. Extract oriented triangles.
    while all(P):triangles.append((1,[P[i].pop()for i in range(3)]))
    while all(N):triangles.append((-1,[N[i].pop()for i in range(3)]))
    skeleton=[(1,i,j) for i in range(3) for j in P[i]]+ [(-1,i,j)for i in range(3)for j in N[i]]
    shape=Counter((sg,i) for sg,i,_ in skeleton)
    s=n%3;case='ordinary'
    def set_skeleton(colors):
        if len(colors)!=len(skeleton):raise AssertionError('skeleton length')
        for (_,_,j),c in zip(skeleton,colors):C[j]=c
    if not skeleton:
        if s!=0:raise AssertionError('missing residue skeleton')
    elif shape==Counter({(1,0):1,(-1,2):1}):
        if s!=1:raise AssertionError('wrong residue')
        set_skeleton([0,1])
    elif shape==Counter({(-1,0):1,(1,2):1}):
        if s!=2:raise AssertionError('wrong residue')
        # Stored order is positive before negative: +p2 gets 1, -p0 gets 0.
        set_skeleton([1,0])
    elif shape in [Counter({(1,0):2,(1,1):1}),Counter({(-1,0):2,(-1,1):1})]:
        set_skeleton([0,2,0])
    elif shape in [Counter({(-1,1):1,(-1,2):2}),Counter({(1,1):1,(1,2):2})]:
        set_skeleton([0,0,1])
    else:raise AssertionError(('unclassified skeleton',shape))
    if s==0 and len(zeros)==1:
        if triangles:
            case='one_zero_pair_triangle';i,pos,neg=pairs.pop();sg,tri=triangles.pop()
            C[pos]=0 if sg==1 else 1;C[neg]=1 if sg==1 else 0
            for offset,color in [(0,2),(1,0),(2,2)]:C[tri[(i+offset)%3]]=color
            C[zeros.pop()]=1
        elif len({i for i,_,_ in pairs})>=2:
            case='one_zero_two_directions'
            first=pairs.pop();other=next(k for k,pair in enumerate(pairs) if pair[0]!=first[0]);second=pairs.pop(other)
            i,pos,neg=first;j,pos2,neg2=second;d=(j-i)%3
            C[pos]=C[pos2]=0;C[neg]=d;C[neg2]=(-d)%3;C[zeros.pop()]=0
        else:return None,{'case':'excluded_single_direction','n':n}
    for _,tri in triangles:
        for i,j in enumerate(tri):C[j]=i
    used=tuple(C.count(i) for i in range(3));K=len(pairs);Z=len(zeros)
    target=None;remaining=None
    for shift in range(3):
        candidate=rotate(canonical(n),shift)
        left=tuple(candidate[i]-used[i] for i in range(3))
        if min(left)>=0 and sum(x//2 for x in left)>=K:
            target=candidate;remaining=list(left);break
    if target is None:raise AssertionError(('packing failed',n,s,case,used,K,Z))
    pair_index=0
    for color in range(3):
        take=min(K-pair_index,remaining[color]//2)
        for _ in range(take):
            _,pos,neg=pairs[pair_index];pair_index+=1;C[pos]=C[neg]=color
        remaining[color]-=2*take
    if pair_index!=K:raise AssertionError('pair capacity')
    for color in range(3):
        for _ in range(remaining[color]):C[zeros.pop()]=color
    if zeros or any(c is None for c in C):raise AssertionError('unassigned columns')
    # Rotate all C labels to the canonical balanced count vector.
    for phase in range(3):
        if rotate(counts(C),phase)==canonical(n):C=[(c+phase)%3 for c in C];break
    if check:
        assert counts(C)==canonical(n)
        out=[0,0,0]
        for t,c in zip(types,C):
            if t is not None:
                for r,x in enumerate(rotate(ROOTS[t[1]],c)):out[r]+=t[0]*x
        assert out==[0,0,0],(types,C,out)
    return C,{'case':case,'skeleton':dict((str(k),v)for k,v in shape.items())}

def construct(adjacency,check=True):
    """adjacency[i] lists the three C-neighbors of B_i; indices are 0-based."""
    n=len(adjacency)
    if n<3:raise ValueError('a simple cubic core needs n>=3')
    col=[[]for _ in range(n)]
    for i,row in enumerate(adjacency):
        if len(row)!=3 or len(set(row))!=3 or any(not isinstance(j,int) or not 0<=j<n for j in row):raise ValueError('simple cubic rows required')
        for j in row:col[j].append(i)
    if any(len(row)!=3 for row in col):raise ValueError('column degree must be three')
    # Breadth-first augmenting paths avoid recursion limits on large inputs.
    matching=[-1]*n;matched_B=[-1]*n
    for start in range(n):
        queue=[start];seen_B={start};pre_C={};end=None
        for b in queue:
            for c in adjacency[b]:
                if c in pre_C:continue
                pre_C[c]=b
                if matching[c]<0:end=c;break
                nxt=matching[c]
                if nxt not in seen_B:seen_B.add(nxt);queue.append(nxt)
            if end is not None:break
        if end is None:raise AssertionError('Hall matching failed in a regular bipartite graph')
        while end!=-1:
            b=pre_C[end];previous=matched_B[b];matched_B[b]=end;matching[end]=b;end=previous
    F=[[]for _ in range(n)]
    for c in range(n):
        a,b=[v for v in col[c] if v!=matching[c]]
        F[a].append((b,c));F[b].append((a,c))
    assert all(len(row)==2 for row in F)
    B=[-1]*n;cycles=[];offset=0
    for start in range(n):
        if B[start]>=0:continue
        vertices=[];at=start;previous_edge=-1
        while True:
            vertices.append(at)
            nxt,edge=next((v,e)for v,e in F[at] if e!=previous_edge)
            previous_edge=edge;at=nxt
            if at==start:break
        length=len(vertices);base=[i%3 for i in range(length)]
        if length%3==1:base[-1]=1
        desired=counts([(offset+i)%3 for i in range(length)])
        for shift in range(3):
            if rotate(counts(base),shift)==desired:break
        else:raise AssertionError('cycle counts cannot be aligned')
        for v,x in zip(vertices,base):B[v]=(x+shift)%3
        cycles.append(vertices);offset+=length
    if n%3==2:B=[(x+1)%3 for x in B]
    assert counts(B)==canonical(n)
    profiles=[tuple(sum(B[i]==x for i in col[c]) for x in range(3)) for c in range(n)]
    types=[root_type(v)for v in profiles]
    C,log=assign_roots(types,check=check)
    if C is None:raise AssertionError('excluded vector obstruction contradicts the perfect omitted matching')
    if check:
        edge=[0,0,0]
        for i,row in enumerate(adjacency):
            for j in row:edge[(B[i]+C[j])%3]+=1
        assert edge==[n,n,n]
    return {'n':n,'t':3,'B':B,'C':C,'matching_C_to_B':matching,'cycles_B':cycles,'root_case':log['case']}

if __name__=='__main__':
    p=argparse.ArgumentParser(__doc__);p.add_argument('input');p.add_argument('output')
    a=p.parse_args();item=json.loads(Path(a.input).read_text(encoding='utf8'))
    if 'adjacency' in item:adj=item['adjacency']
    else:adj=[[j for j,x in enumerate(row)if x=='1']for row in item['rows']]
    Path(a.output).write_text(json.dumps(construct(adj),indent=2),encoding='utf8')
