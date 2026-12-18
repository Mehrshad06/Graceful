"""Exact additive 3-cordial search. Input is JSON with n and zero-based edges."""
import argparse
import json
from itertools import combinations
from pathlib import Path


def read_graph(graph):
    n = graph['n']
    if type(n) is not int or n < 1:
        raise ValueError('Expected a positive integer n')
    edges = set()
    for u, v in graph['edges']:
        if not all(type(x) is int and 0 <= x < n for x in (u,v)) or u == v:
            raise ValueError('Invalid endpoint or loop')
        pair = min(u,v), max(u,v)
        if pair in edges:
            raise ValueError('Duplicate edge')
        edges.add(pair)
    return n, edges


def adjacency(n, edges):
    adj = [set() for _ in range(n)]
    for u,v in edges:
        adj[u].add(v)
        adj[v].add(u)
    return adj


def order_vertices(adj):
    # Finish one DFS subtree before starting the next. A completed branch
    # communicates with the remainder only through its exposed labels.
    remaining = set(range(len(adj)))
    order = []
    while remaining:
        start = max(remaining, key=lambda u: (len(adj[u]),-u))
        stack = [start]
        while stack:
            u = stack.pop()
            if u in remaining:
                remaining.remove(u)
                order.append(u)
                stack.extend(sorted(adj[u] & remaining,reverse=True))
    return order


def exact(n, edges):
    adj = adjacency(n,edges)
    order = order_vertices(adj)
    remaining = set(order)
    frontier = []
    # Keys retain all boundary colors and both count triples.
    # Store one witness per key and count every compatible assignment.
    states = {((), (0,0,0), (0,0,0)): (1, ())}
    peak = 1
    for u in order:
        remaining.remove(u)
        incident = [i for i,v in enumerate(frontier) if v in adj[u]]
        extended = frontier+[u]
        keep = [i for i,v in enumerate(extended) if adj[v] & remaining]
        new = {}
        for (boundary,vc,ec), (ways,history) in states.items():
            for color in range(3):
                vertices = list(vc)
                vertices[color] += 1
                if max(vertices) > (n+2)//3 or min(vertices)+len(remaining) < n//3:
                    continue
                counts = list(ec)
                for i in incident:
                    counts[(boundary[i]+color)%3] += 1
                if max(counts) > (len(edges)+2)//3 or min(counts)+len(edges)-sum(counts) < len(edges)//3:
                    continue
                colors = boundary+(color,)
                key = tuple(colors[i] for i in keep), tuple(vertices), tuple(counts)
                if key in new:
                    old, example = new[key]
                    new[key] = old+ways, example
                else:
                    new[key] = ways, history+(color,)
        frontier = [extended[i] for i in keep]
        states = new
        peak = max(peak,len(states))
    if not states:
        return 0, None, peak
    history = next(iter(states.values()))[1]
    labels = [0]*n
    for v,c in zip(order,history):
        labels[v] = c
    return sum(ways for ways,_ in states.values()), labels, peak


def solve(graph, reduce=False):
    n, edges = read_graph(graph)
    size, target = n, edges
    mode = 'direct'
    if reduce:
        if n%3 == 2:
            size += 1
            mode = 'cone'
        else:
            adj = adjacency(n,edges)
            seen = {0}
            stack = [0]
            while stack:
                fresh = adj[stack.pop()] - seen
                seen.update(fresh)
                stack.extend(fresh)
            if len(seen) < n:
                mode = 'complement'
        if mode != 'direct':
            target = set(combinations(range(size),2))-edges
    total, labels, peak = exact(size,target)
    result = dict(mode=mode, solutions=total, peak_states=peak)
    if labels is None:
        return dict(result,labels=None)
    labels = labels[:n]
    vc = [labels.count(i) for i in range(3)]
    ec = [0,0,0]
    for u,v in edges:
        ec[(labels[u]+labels[v])%3] += 1
    if max(vc)-min(vc)>1 or max(ec)-min(ec)>1:
        raise RuntimeError('Witness verification failed')
    return dict(result,labels=labels,vertex_counts=vc,edge_counts=ec)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('input', type=Path)
    parser.add_argument('--reduce',action='store_true')
    args = parser.parse_args()
    print(json.dumps(solve(json.loads(args.input.read_text(encoding='utf-8-sig')),args.reduce)))
