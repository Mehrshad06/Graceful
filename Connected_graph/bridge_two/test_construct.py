import json
from pathlib import Path
from random import Random
from construct import solve
from verify import graph_list

root = Path(__file__).parent
rng = Random(20261218)


def check(graph):
    result = solve(graph)
    f = result['labels']
    assert len(f)==graph['n'] and set(f)<={0,1,2}
    sums = [(f[u]+f[v])%3 for u,v in graph['edges']]
    for values in (f,sums):
        sizes = [values.count(c) for c in range(3)]
        assert max(sizes)-min(sizes)<=1
    return result


def make_tree(size):
    edges = []
    ports = []
    n = 0
    for i in range(size):
        k = rng.randint(3,7)
        vertices = list(range(n,n+k))
        edges.extend(zip(vertices,vertices[1:]+vertices[:1]))
        for a in range(k):
            for b in range(a+2,k):
                if (a,b)!=(0,k-1) and rng.random()<0.4:
                    edges.append((n+a,n+b))
        ports.append(rng.sample(vertices,2))
        if i:
            parent = rng.randrange(i)
            edges.append((rng.choice(ports[parent]),rng.choice(ports[i])))
        n += k
    return dict(n=n,edges=edges)


if __name__=='__main__':
    graphs = graph_list()
    for n,edges in graphs:
        check(dict(n=n,edges=edges,groups=[list(range(n))]))
    for i in range(50):
        check(make_tree(10))
    check(dict(n=1001,edges=[(0,i) for i in range(1,1001)]))
    example = json.loads((root/'example.json').read_text())
    print('Verified',len(graphs),'small graphs, 50 trees of pieces and a 1001-vertex star')
    print(check(example))

