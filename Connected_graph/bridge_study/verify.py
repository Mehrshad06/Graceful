"""Independent certificate checker. Uses ordinary counts and explicit relabeling."""
import json
from math import comb
from functools import cache
from itertools import permutations, product, combinations
from pathlib import Path

ROOT = Path(__file__).resolve().parent


def require(condition):
    if not condition:
        raise ValueError("Invalid certificate or incomplete graph list")


def counts(values):
    return tuple(values.count(i) for i in range(3))


def signature(v, e):
    return v[0]-v[2], v[1]-v[2], e[0]-e[2], e[1]-e[2]


def expand(x, y):
    offset = -min(0, x, y)
    return x+offset, y+offset, offset


def spread(values):
    return max(values)-min(values)


def good(s, bound):
    return max(spread(expand(*s[:2])), spread(expand(*s[2:]))) <= bound


def graph_list():
    graphs = []
    for line in (ROOT/'blocks.g6').read_text().splitlines():
        n = ord(line[0])-63
        bits = ''.join(format(ord(c)-63,'06b') for c in line[1:])
        pairs = [(i,j) for j in range(n) for i in range(j)]
        require(1 <= n <= 7 and len(bits) >= len(pairs))
        graphs.append((n, [pair for pair, bit in zip(pairs,bits) if bit=='1']))
    return graphs


def check_coverage(graphs):
    connected = [0]
    for n in range(1,8):
        # Subtract graphs by the size of the component containing vertex zero.
        total = 1 << comb(n,2)
        disconnected = sum(comb(n-1,k-1)*connected[k]*(1 << comb(n-k,2))
                           for k in range(1,n))
        connected.append(total-disconnected)
        pairs = list(combinations(range(n),2))
        masks = {edge: 1 << i for i,edge in enumerate(pairs)}
        covered = set()
        for size, edges in graphs:
            if size == n:
                reached = {0}
                for _ in range(n):
                    for u,v in edges:
                        if u in reached or v in reached:
                            reached.update((u,v))
                require(len(reached)==n)
                for p in permutations(range(n)):
                    covered.add(sum(masks[tuple(sorted((p[i],p[j])))] for i,j in edges))
        require(len(covered)==connected[n])

@cache
def attach(left, right):
    lv, le = expand(*left[:2]), expand(*left[2:])
    rv, re = expand(*right[:2]), expand(*right[2:])
    result = []
    for root in range(3):
        vertices = list(lv)
        edges = list(le)
        for i in range(3):
            vertices[(i+root)%3] += rv[i]
            edges[(i+2*root)%3] += re[i]
        edges[root] += 1
        if spread(vertices)<=2 and spread(edges)<=2:
            result.append(signature(vertices,edges))
    return result


def main():
    graphs = graph_list()
    check_coverage(graphs)
    family = [set(map(tuple,row)) for row in json.loads((ROOT/'certificate.json').read_text())]
    require(bool(family))
    for row in family:
        require(all(good(s,2) for s in row) and any(good(s,1) for s in row))
    roots = 0
    for n, edges in graphs:
        options = [set() for _ in range(n)]
        for f in product(range(3),repeat=n):
            s = signature(counts(f),counts([(f[u]+f[v])%3 for u,v in edges]))
            for root, color in enumerate(f):
                if color == 0:
                    options[root].add(s)
        for states in options:
            require(any(row <= states for row in family))
            roots += 1
    for left in family:
        for right in family:
            out = {s for u in left for v in right for s in attach(u,v)}
            require(any(row <= out for row in family))
    print(f"PASS: {len(graphs)} blocks, {roots} roots, {len(family)} sets, {len(family)**2} ordered pairs")


if __name__ == '__main__':
    main()

