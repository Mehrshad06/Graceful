"""Complete finite decision procedure for any finite simple regular Ala input.

No unproved structural restriction. An unlimited run terminates with YES or NO
for this ONE input, not an infinite existence theorem. Budget exhaustion UNKNOWN.
"""
import argparse,json
from pathlib import Path

def validate(adj,m,k):
    n=len(adj)
    if n<1 or not isinstance(m,int) or not isinstance(k,int) or min(m,k)<1:raise ValueError('positive sizes')
    t=len(adj[0]);deg=[0]*n
    if not 1<=t<=n:raise ValueError('degree')
    for row in adj:
        if len(row)!=t or len(set(row))!=t or any(not isinstance(j,int) or not 0<=j<n for j in row):raise ValueError('simple regular rows')
        for j in row:deg[j]+=1
    if deg!=[t]*n:raise ValueError('column degree')
    return n,t

def graph(adj,m,k):
    n,t=validate(adj,m,k);N=m+2*n+k;neighbors=[[] for _ in range(N)]
    def edge(x,y):neighbors[x].append(y);neighbors[y].append(x)
    for a in range(m):
        for b in range(n):edge(a,m+b)
    for b,row in enumerate(adj):
        for c in row:edge(m+b,m+n+c)
    for c in range(n):
        for d in range(k):edge(m+n+c,m+2*n+d)
    return neighbors,n,t

def verify(adj,w):
    """Full independent count from labels, not construction identities."""
    m,k=w['m'],w['k'];n,t=validate(adj,m,k);V=[0]*3;E=[0]*3
    for key,size in [('A',m),('B',n),('C',n),('D',k)]:
        if len(w[key])!=size or any(x not in (0,1,2) for x in w[key]):raise ValueError('label vector')
        for x in w[key]:V[x]+=1
    for x in w['A']:
        for y in w['B']:E[(x+y)%3]+=1
    for b,row in enumerate(adj):
        for c in row:E[(w['B'][b]+w['C'][c])%3]+=1
    for x in w['C']:
        for y in w['D']:E[(x+y)%3]+=1
    assert max(V)-min(V)<=1 and max(E)-min(E)<=1
    return {'status':'PASS','vertices':V,'edges':E}

def decide(adj,m,k,budget=None):
    if budget is not None and (not isinstance(budget,int) or budget<0):raise ValueError('nonnegative budget')
    nbr,n,t=graph(adj,m,k);N=len(nbr);M=n*(m+k+t)
    order=sorted(range(N),key=lambda x:(-len(nbr[x]),x))
    rank=[0]*N
    for d,x in enumerate(order):rank[x]=d
    back=[[y for y in nbr[x] if rank[y]<d] for d,x in enumerate(order)]
    assigned_edges=[0]
    for a in back:assigned_edges.append(assigned_edges[-1]+len(a))
    vlow,vhigh=N//3,(N+2)//3;elow,ehigh=M//3,(M+2)//3
    labels=[-1]*N;V=[0]*3;E=[0]*3;next_color=[0]*N;updates=[None]*N
    depth=0;attempts=0
    while depth>=0:
        if depth==N:
            w={'m':m,'n':n,'k':k,'t':t,'A':labels[:m],'B':labels[m:m+n],'C':labels[m+n:m+2*n],'D':labels[m+2*n:]}
            return {'status':'YES','witness':w,'verification':verify(adj,w),'attempts':attempts}
        vertex=order[depth]
        if next_color[depth]>=3:
            next_color[depth]=0;depth-=1
            if depth>=0:
                x=order[depth];c=labels[x];V[c]-=1
                for e in updates[depth]:E[e]-=1
                labels[x]=-1
            continue
        if budget is not None and attempts>=budget:return {'status':'UNKNOWN','reason':'budget exhausted','attempts':attempts}
        c=next_color[depth];next_color[depth]+=1;attempts+=1
        # Global translation sends the first vertex to 0 and only permutes edge colors.
        if depth==0 and c!=0:continue
        delta=[(c+labels[y])%3 for y in back[depth]];V[c]+=1
        for e in delta:E[e]+=1
        rv=N-depth-1;re=M-assigned_edges[depth+1]
        good=all(vlow<=v+rv and v<=vhigh for v in V) and all(elow<=e+re and e<=ehigh for e in E)
        if good:
            labels[vertex]=c;updates[depth]=delta;depth+=1
            if depth<N:next_color[depth]=0
        else:
            V[c]-=1
            for e in delta:E[e]-=1
    return {'status':'NO','reason':'all assignments exhausted modulo global translation','attempts':attempts,'scope':'this finite input only'}

if __name__=='__main__':
    p=argparse.ArgumentParser(__doc__);p.add_argument('input');p.add_argument('m',type=int);p.add_argument('k',type=int);p.add_argument('output');p.add_argument('--budget',type=int,default=None);a=p.parse_args()
    inp=json.loads(Path(a.input).read_text(encoding='utf-8-sig'));adj=inp.get('adjacency')
    if adj is None:adj=[[j for j,x in enumerate(row) if x=='1'] for row in inp['rows']]
    Path(a.output).write_text(json.dumps(decide(adj,a.m,a.k,a.budget),indent=2),encoding='utf8')
