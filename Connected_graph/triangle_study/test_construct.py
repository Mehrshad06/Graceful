"""Check the constructor against an independent cycle criterion and direct counts."""
import json
from itertools import combinations, permutations
from pathlib import Path
from random import Random
from construct import solve

ROOT=Path(__file__).resolve().parent

def qualifies(n,edges):
    adjacency=[set() for _ in range(n)]
    for u,v in edges:
        adjacency[u].add(v)
        adjacency[v].add(u)
    seen={0}
    for _ in range(n):
        for u in list(seen):
            seen.update(adjacency[u])
    if len(seen)!=n:
        return False
    # All non-triangular simple cycles are forbidden.
    for length in range(4,n+1):
        for vertices in combinations(range(n),length):
            for rest in permutations(vertices[1:]):
                cycle=(vertices[0],)+rest
                if cycle[1]>cycle[-1]:
                    continue
                if all(cycle[(i+1)%length] in adjacency[cycle[i]] for i in range(length)):
                    return False
    return True

def validate(graph):
    result=solve(graph)
    labels=result['labels']
    if len(labels)!=graph['n'] or not set(labels)<={0,1,2}:
        raise ValueError('Invalid labels')
    values=[(labels[u]+labels[v])%3 for u,v in graph['edges']]
    for sequence in (labels,values):
        counts=[sequence.count(i) for i in range(3)]
        if max(counts)-min(counts)>1:
            raise ValueError('Unbalanced witness')
    return result

def main():
    checked=accepted=0
    for n in range(1,6):
        pairs=list(combinations(range(n),2))
        for mask in range(1<<len(pairs)):
            edges=[edge for i,edge in enumerate(pairs) if mask>>i&1]
            expected=qualifies(n,edges)
            try:
                validate(dict(n=n,edges=edges))
                actual=True
            except ValueError:
                actual=False
            if expected!=actual:
                raise RuntimeError((n,edges,expected,actual))
            checked+=1
            accepted+=actual
    rng=Random(2026121803)
    for sample in range(30):
        n=1
        edges=[]
        for step in range(25):
            root=rng.randrange(n)
            if rng.randrange(3)==0:
                edges.append((root,n))
                n+=1
            else:
                edges.extend([(root,n),(root,n+1),(n,n+1)])
                n+=2
        validate(dict(n=n,edges=edges))
    example=dict(n=9,edges=[[0,1],[1,2],[0,2],[0,3],[0,4],[3,4],
                            [1,5],[1,6],[5,6],[2,7],[2,8],[7,8]])
    example_result=validate(example)
    (ROOT/'example.json').write_text(json.dumps(example),encoding='utf8')
    failure=json.loads((ROOT/'failure_graph.json').read_text())
    failure_result=validate(failure)
    summary=dict(labeled_graphs_checked=checked,accepted=accepted,random_cacti=30,
                 example=example_result,failure_example=failure_result)
    (ROOT/'constructor_validation.json').write_text(json.dumps(summary,indent=2),encoding='utf8')
    print('PASS:',checked,'labeled graphs,',accepted,'in class, 30 random cacti, two examples')

if __name__=='__main__':
    main()
