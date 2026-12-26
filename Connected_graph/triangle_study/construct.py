"""Construct a 3-cordial labeling of a connected cactus with only triangle cycles."""
import argparse
import json
from itertools import product
from pathlib import Path


def differences(vertices, edges):
    return (vertices[0]-vertices[2], vertices[1]-vertices[2],
            edges[0]-edges[2], edges[1]-edges[2])


def counts(first, second):
    offset = -min(first,second,0)
    return [first+offset,second+offset,offset]


def bounded(state, limit):
    for start in (0,2):
        triple = counts(*state[start:start+2])
        if max(triple)-min(triple)>limit:
            return False
    return True


def transition(left, right, operation, a, b):
    vertices = [0,0,0]
    edges = [0,0,0]
    for state,shift in ((left,a),(right,b)):
        vc = counts(*state[:2])
        ec = counts(*state[2:])
        for color in range(3):
            vertices[(color+shift)%3] += vc[color]
            edges[(color+2*shift)%3] += ec[color]
    if operation==0:
        vertices[0] -= 1
    elif operation==1:
        edges[b] += 1
    else:
        vertices[0] += 1
        for color in (a,b,(a+b)%3):
            edges[color] += 1
    return differences(vertices,edges)


def merge(left, right, operation, root):
    output = {}
    shifts = list(product(range(3),repeat=2)) if operation==2 else [(0,b) for b in range(3)] if operation==1 else [(0,0)]
    for ls,ln in left.items():
        for rs,rn in right.items():
            for a,b in shifts:
                state = transition(ls,rs,operation,a,b)
                if bounded(state,3):
                    output.setdefault(state,(root,((ln,a),(rn,b))))
    return output


def blocks(n, edges):
    adjacency = [[] for _ in range(n)]
    for index,(u,v) in enumerate(edges):
        adjacency[u].append((v,index))
        adjacency[v].append((u,index))
    entry = [-1]*n
    low = [0]*n
    entry[0] = 0
    timer = 1
    stack = [(0,-1,-1,iter(adjacency[0]))]
    active = []
    result = []
    while stack:
        u,parent,parent_edge,neighbors = stack[-1]
        item = next(neighbors,None)
        if item is None:
            stack.pop()
            if parent>=0:
                low[parent] = min(low[parent],low[u])
                if low[u]>=entry[parent]:
                    component = []
                    while True:
                        index = active.pop()
                        component.append(edges[index])
                        if index==parent_edge:
                            break
                    vertices = sorted({v for edge in component for v in edge})
                    if not (len(component)==1 or len(component)==3 and len(vertices)==3):
                        raise ValueError('Every block must be an edge or triangle')
                    result.append(vertices)
        else:
            v,index = item
            if index==parent_edge:
                continue
            if entry[v]<0:
                entry[v] = low[v] = timer
                timer += 1
                active.append(index)
                stack.append((v,u,index,iter(adjacency[v])))
            elif entry[v]<entry[u]:
                low[u] = min(low[u],entry[v])
                active.append(index)
    if timer!=n:
        raise ValueError('Graph must be connected')
    return result


def solve(graph):
    n = graph['n']
    if type(n)!=int or n<1:
        raise ValueError('Expected a positive integer order')
    edges = []
    for pair in graph['edges']:
        if len(pair)!=2 or not all(type(v)==int and 0<=v<n for v in pair) or pair[0]==pair[1]:
            raise ValueError('Invalid edge')
        edges.append(tuple(sorted(pair)))
    if len(set(edges))!=len(edges):
        raise ValueError('Duplicate edge')
    components = blocks(n,edges)
    incident = [[] for _ in range(n)]
    for i,component in enumerate(components):
        for v in component:
            incident[v].append(i)
    parent_block = {0:None}
    order = [0]
    child_blocks = [[] for _ in range(n)]
    for u in order:
        for index in incident[u]:
            if index==parent_block[u]:
                continue
            others = [v for v in components[index] if v!=u]
            child_blocks[u].append(others)
            for v in others:
                parent_block[v] = index
                order.append(v)
    tables = {}
    maximum_states = 0
    for u in reversed(order):
        seed = {(1,0,0,0):(u,())}
        current = seed
        for children in child_blocks[u]:
            if len(children)==1:
                branch = merge(seed,tables.pop(children[0]),1,u)
            else:
                branch = merge(tables.pop(children[0]),tables.pop(children[1]),2,u)
            current = merge(current,branch,0,u)
        tables[u] = current
        maximum_states = max(maximum_states,len(current))
    final = next((node for state,node in tables[0].items() if bounded(state,1)),None)
    if final is None:
        raise RuntimeError('Certified invariant failed')
    labels = [None]*n
    pending = [(final,0)]
    while pending:
        (root,children),shift = pending.pop()
        if labels[root] is not None and labels[root]!=shift:
            raise RuntimeError('Inconsistent reconstructed root')
        labels[root] = shift
        pending.extend((node,(color+shift)%3) for node,color in children)
    vertex_counts = [labels.count(color) for color in range(3)]
    edge_counts = [0,0,0]
    for u,v in edges:
        edge_counts[(labels[u]+labels[v])%3] += 1
    if sum(vertex_counts)!=n or max(vertex_counts)-min(vertex_counts)>1 or max(edge_counts)-min(edge_counts)>1:
        raise RuntimeError('Invalid reconstructed witness')
    return dict(labels=labels,vertex_counts=vertex_counts,edge_counts=edge_counts,
                blocks=len(components),maximum_vertex_states=maximum_states)


if __name__=='__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('input',type=Path)
    args = parser.parse_args()
    print(json.dumps(solve(json.loads(args.input.read_text(encoding='utf-8-sig')))))
