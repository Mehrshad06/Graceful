"""Proved conditional t=4 construction from a supplied canonical B coloring.

Every C-profile must be 211 or 220. Let H be the number of 220 profiles,
n=3q+s. The sufficient condition is g=q-s-H >= H mod3.
This is not claimed to hold for every 4-regular bipartite graph.
"""
from collections import Counter
from core_completion import canonical
def construct_core(adjacency,B):
    n=len(adjacency)
    if n<4 or len(B)!=n or any(x not in [0,1,2]for x in B):raise ValueError('valid quartic input required')
    if tuple(B.count(i)for i in range(3))!=canonical(n):return None,{'status':'PREMISE_NOT_MET','reason':'B is not canonical'}
    h=[[0]*3 for _ in range(n)]
    for i,row in enumerate(adjacency):
        if len(row)!=4 or len(set(row))!=4 or any(not 0<=j<n for j in row):raise ValueError('simple degree-four rows required')
        for j in row:h[j][B[i]]+=1
    if any(sum(v)!=4 for v in h):raise ValueError('column degree')
    AA=[[]for _ in range(3)];ZZ=[[]for _ in range(3)]
    for j,v in enumerate(h):
        if sorted(v)==[1,1,2]:AA[v.index(2)].append(j)
        elif sorted(v)==[0,2,2]:ZZ[v.index(0)].append(j)
        else:return None,{'status':'PREMISE_NOT_MET','reason':'a neighborhood has three or four of one color','profile':v}
    q,s=divmod(n,3);H=sum(map(len,ZZ));g=q-s-H;r=H%3
    if g<r:return None,{'status':'PREMISE_NOT_MET','reason':'insufficient buffer triples','H':H,'g':g,'required':r}
    C=[None]*n
    # Fixed residue skeletons: 0 vertices, four A_0, or four A_1 and four A_2.
    if s==1:
        ids=[AA[0].pop()for _ in range(4)]
        for j,c in zip(ids,[0,0,1,2]):C[j]=c
    elif s==2:
        for i,colors in [(1,[0,1,2,2]),(2,[0,1,1,2])]:
            for c in colors:C[AA[i].pop()]=c
    blocks=[]
    for i in range(3):
        while ZZ[i]:blocks.append((i,AA[i].pop(),AA[i].pop(),ZZ[i].pop()))
    triangles=[[AA[i].pop()for i in range(3)]for _ in range(g)]
    assert all(not v for v in AA)
    # One neutral block + one A012 triple: six vertices, 2 of each C-color,
    # eight edges of each label. Consume r such buffers, r in {0,1,2}.
    for _ in range(r):
        i,a,b,z=blocks.pop();tri=triangles.pop();C[a]=1;C[b]=2;C[z]=0
        for j,vertex in enumerate(tri):C[vertex]=(i-j)%3
    assert len(blocks)%3==0
    per=len(blocks)//3
    for index,(_,a,b,z)in enumerate(blocks):C[a]=C[b]=C[z]=index//per
    for tri in triangles:
        for i,j in enumerate(tri):C[j]=i
    assert all(c is not None for c in C)
    assert tuple(C.count(i)for i in range(3))==canonical(n)
    E=[0,0,0]
    for i,row in enumerate(adjacency):
        for j in row:E[(B[i]+C[j])%3]+=1
    K,rem=divmod(4*n,3);assert E==[K+rem,K,K]
    return {'n':n,'t':4,'B':B[:],'C':C}, {'status':'PREMISE_MET_AND_CONSTRUCTED','H':H,'g':g,'buffers_used':r,'profiles':h}

def balanced_colorings(n):
    """All distinct canonical B strings, lexicographic; used only as an optional search."""
    seq=[c for c,k in enumerate(canonical(n)) for _ in range(k)]
    while True:
        yield seq[:]
        i=n-2
        while i>=0 and seq[i]>=seq[i+1]:i-=1
        if i<0:return
        j=n-1
        while seq[j]<=seq[i]:j-=1
        seq[i],seq[j]=seq[j],seq[i];seq[i+1:]=reversed(seq[i+1:])
def search(adjacency,budget):
    tried=0
    for B in balanced_colorings(len(adjacency)):
        if budget is not None and tried>=budget:return None,{'status':'UNKNOWN_BUDGET','colorings_tried':tried}
        tried+=1;w,meta=construct_core(adjacency,B)
        if w is not None:meta['colorings_tried']=tried;return w,meta
    return None,{'status':'NO_COLORING_SATISFIES_THIS_PREMISE','colorings_tried':tried,'not_a_negative_graph':True}
