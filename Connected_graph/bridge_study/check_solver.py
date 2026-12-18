"""Compare both solvers with exhaustive enumeration, including disconnected inputs."""
import json
from itertools import combinations, product
from pathlib import Path
from solve import solve


def brute(n, edges):
    good = 0
    for labels in product(range(3),repeat=n):
        vc = [labels.count(i) for i in range(3)]
        if max(vc)-min(vc)>1:
            continue
        sums = [(labels[i]+labels[j])%3 for i,j in edges]
        ec = [sums.count(i) for i in range(3)]
        good += max(ec)-min(ec)<=1
    return good


def compare(n, edges):
    expected = brute(n,edges)
    for reduce in (False,True):
        result = solve(dict(n=n,edges=edges),reduce)
        if result['solutions'] != expected:
            raise RuntimeError((n,edges,expected,result))
    return expected


if __name__=='__main__':
    checked = 0
    for n in range(1,6):
        pairs = list(combinations(range(n),2))
        for mask in range(1<<len(pairs)):
            compare(n,[edge for i,edge in enumerate(pairs) if mask>>i&1])
            checked += 1
    graph = json.loads(Path(__file__).with_name('example.json').read_text())
    total = compare(graph['n'],graph['edges'])
    print(f'PASS: {checked} labeled graphs and bridge example with {total} solutions')
