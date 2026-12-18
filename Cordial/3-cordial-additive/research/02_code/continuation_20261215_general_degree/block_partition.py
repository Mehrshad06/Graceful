"""Three equal unions of components, optionally in the bipartite complement."""
from finish_core import complete
from exact_ala import validate,verify

def partition_components(adj):
    n,t=validate(adj,1,1)
    if n%3:return None
    back=[[]for _ in range(n)]
    for b,row in enumerate(adj):
        for c in row:back[c].append(b)
    unseen=set(range(n));parts=[]
    while unseen:
        start=min(unseen);bs={start};cs=set();stack=[(0,start)]
        while stack:
            side,v=stack.pop()
            for u in (adj[v]if side==0 else back[v]):
                target=cs if side==0 else bs
                if u not in target:target.add(u);stack.append((1-side,u))
        unseen-=bs
        assert len(bs)==len(cs)
        parts.append((sorted(bs),sorted(cs)))
    q=n//3
    # A state stores the first two group sizes; third is determined by total.
    states={(0,0):None};history=[];total=0
    for bs,cs in parts:
        size=len(bs);new={}
        for a,b in states:
            amounts=(a,b,total-a-b)
            for color in range(3):
                if amounts[color]+size<=q:
                    key=(a+size*(color==0),b+size*(color==1))
                    if key not in new:new[key]=((a,b),color)
        history.append(new);states=new;total+=size
        if not states:return None
    if (q,q)not in states:return None
    groups=[([],[])for _ in range(3)];key=(q,q)
    for i in range(len(parts)-1,-1,-1):
        key,color=history[i][key]
        groups[color][0].extend(parts[i][0]);groups[color][1].extend(parts[i][1])
    return groups

def construct(adj,m,k,complement=False):
    n,t=validate(adj,m,k)
    if complement and t==n:return {'status':'UNKNOWN','reason':'empty complement handled by dense constructor'}
    working=[[j for j in range(n)if j not in set(row)]for row in adj]if complement else adj
    groups=partition_components(working)
    if groups is None:return {'status':'UNKNOWN','reason':'no equal three-way component partition'}
    B=[None]*n;C=[None]*n
    for color,(bs,cs)in enumerate(groups):
        for b in bs:B[b]=color
        for j,c in enumerate(cs):C[c]=(j+color)%3
    w=complete(n,t,B,C,m,k)
    return {'status':'YES','witness':w,'verification':verify(adj,w),'metadata':{'method':'THREE_EQUAL_COMPONENT_GROUPS','complement':complement,'groups':groups}}
