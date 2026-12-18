"""Construct a witness for a tree of connected pieces with at most two ports each."""
import argparse
import json
from itertools import product
from pathlib import Path


def signature(v, e):
    return v[0]-v[2], v[1]-v[2], e[0]-e[2], e[1]-e[2]


def bounded(s, limit):
    a,b,c,d = s
    return max(0,a,b)-min(0,a,b)<=limit and max(0,c,d)-min(0,c,d)<=limit


def rotate(a, b, t):
    return ((a,b),(-b,a-b),(b-a,-a))[t%3]


def merge(left, right, color):
    a,b,c,d = right
    x,y = rotate(a,b,color)
    z,w = rotate(c,d,2*color)
    return left[0]+x, left[1]+y, left[2]+z, left[3]+w


def bridge(parent, child):
    out = {}
    for left, lnode in parent.items():
        for right, rnode in child.items():
            for t in range(3):
                a,b,c,d = merge(left,right,t)
                state = a,b,c+(t==0)-(t==2),d+(t==1)-(t==2)
                if bounded(state,2):
                    out.setdefault(state, ((), ((lnode,0),(rnode,t))))
    return out


def piece(vertices, edges, root, port, child):
    out = {}
    other = [v for v in vertices if v!=root]
    for labels in product(range(3),repeat=len(other)):
        colors = dict(zip(other,labels))
        colors[root] = 0
        # The child already contains the shared vertex.
        rest = [(v,c) for v,c in colors.items() if v!=port]
        vc = [sum(c==i for _,c in rest) for i in range(3)]
        ec = [0,0,0]
        for u,v in edges:
            ec[(colors[u]+colors[v])%3] += 1
        delta = signature(vc,ec)
        t = colors[port]
        for state,node in child.items():
            combined = merge(delta,state,t)
            if bounded(combined,2):
                out.setdefault(combined, (rest, ((node,t),)))
    return out


def singleton(v):
    return {(1,0,0,0): ([(v,0)],())}


def decompose(n, edges, groups=None):
    adj = [[] for _ in range(n)]
    for u,v in edges:
        adj[u].append(v)
        adj[v].append(u)
    # Iterative low-link search for bridges, starting at vertex zero.
    entry = [-1]*n
    low = [0]*n
    entry[0] = 0
    timer = 1
    stack = [(0,-1,iter(adj[0]))]
    bridges = set()
    while stack:
        u,parent,it = stack[-1]
        v = next(it,None)
        if v is None:
            stack.pop()
            if parent>=0:
                low[parent] = min(low[parent],low[u])
                if low[u]>entry[parent]:
                    bridges.add(tuple(sorted((parent,u))))
        elif entry[v]<0:
            entry[v] = low[v] = timer
            timer += 1
            stack.append((v,u,iter(adj[v])))
        elif v!=parent:
            low[u] = min(low[u],entry[v])
    if timer!=n:
        raise ValueError('Input must be connected')
    if groups is not None:
        vertices = [v for group in groups for v in group]
        if any(not group for group in groups) or sorted(vertices)!=list(range(n)):
            raise ValueError("Expected a partition of all vertices")
        group_id = {v:i for i,group in enumerate(groups) for v in group}
        cuts = {(u,v) for u,v in edges if group_id[u]!=group_id[v]}
        if not cuts<=bridges or len(cuts)!=len(groups)-1:
            raise ValueError("Groups must form a tree of connected pieces")
        bridges = cuts
    owner = [-1]*n
    pieces = []
    for start in range(n):
        if owner[start]>=0:
            continue
        vertices = [start]
        owner[start] = len(pieces)
        for u in vertices:
            for v in adj[u]:
                if owner[v]<0 and tuple(sorted((u,v))) not in bridges:
                    vertices.append(v)
                    owner[v] = len(pieces)
        pieces.append(vertices)
    internal = [[] for _ in pieces]
    links = [dict() for _ in pieces]
    for u,v in edges:
        a,b = owner[u],owner[v]
        if a==b:
            internal[a].append((u,v))
        else:
            links[a][b] = u
            links[b][a] = v
    return pieces,internal,links


def solve(graph):
    n = graph['n']
    if type(n)!=int or n<1:
        raise ValueError('Expected a positive order')
    edges = set()
    for u,v in graph['edges']:
        if not all(type(x)==int and 0<=x<n for x in (u,v)) or u==v:
            raise ValueError('Invalid edge')
        edge = tuple(sorted((u,v)))
        if edge in edges:
            raise ValueError('Duplicate edge')
        edges.add(edge)
    pieces,internal,links = decompose(n,edges,graph.get("groups"))
    parent = {0:None}
    order = [0]
    for i in order:
        for j in links[i]:
            if j not in parent:
                parent[j] = i
                order.append(j)
    tables = {}
    for i in reversed(order):
        ports = set(links[i].values())
        if len(pieces[i])>7 or len(ports)>2:
            raise ValueError('Each selected piece needs at most seven vertices and two ports')
        root = links[i].get(parent[i], min(ports or pieces[i]))
        second = min((ports-{root}) or (set(pieces[i])-{root}) or {root})
        table = singleton(second)
        for j,v in links[i].items():
            if j!=parent[i] and v==second:
                table = bridge(table,tables.pop(j))
        if len(pieces[i])>1:
            table = piece(pieces[i],internal[i],root,second,table)
        if second!=root:
            for j,v in links[i].items():
                if j!=parent[i] and v==root:
                    table = bridge(table,tables.pop(j))
        tables[i] = table
    node = next(node for state,node in tables[0].items() if bounded(state,1))
    f = [None]*n
    pending = [(node,0)]
    while pending:
        (items,children),shift = pending.pop()
        for v,c in items:
            f[v] = (c+shift)%3
        for child,t in children:
            pending.append((child,(shift+t)%3))
    vc = [f.count(i) for i in range(3)]
    ec = [0,0,0]
    for u,v in edges:
        ec[(f[u]+f[v])%3] += 1
    if sum(vc)!=n or max(vc)-min(vc)>1 or max(ec)-min(ec)>1:
        raise RuntimeError('Invalid reconstruction')
    return dict(labels=f, vertex_counts=vc, edge_counts=ec, pieces=len(pieces))


if __name__=='__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('graph',type=Path)
    args = parser.parse_args()
    print(json.dumps(solve(json.loads(args.graph.read_text(encoding='utf-8-sig')))))


