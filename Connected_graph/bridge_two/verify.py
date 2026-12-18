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



def port_profiles(graphs):
    # Every ordered pair is enumerated directly. A smaller profile is harder.
    groups = {}
    total = 0
    for n, edges in graphs:
        choices = {(i,j): set() for i,j in permutations(range(n),2)}
        for f in product(range(3),repeat=n):
            s = signature(counts(f),counts([(f[u]+f[v])%3 for u,v in edges]))
            for i in range(n):
                if f[i] == 0:
                    for j in range(n):
                        if j != i:
                            choices[i,j].add((f[j],s))
        group = groups.setdefault((n%3,len(edges)%3),[])
        for row in choices.values():
            total += 1
            if not any(t <= row for t in group):
                group[:] = [t for t in group if not row < t]
                group.append(row)
    print("Ordered ports:", total, flush=True)
    return [row for group in groups.values() for row in group]


def transfer_check(profiles, family):
    bits = {s: 1<<i for i,s in enumerate(sorted(set.union(*family)))}
    targets = {}
    for row in family:
        residues = {((a+b)%3,(c+d)%3) for a,b,c,d in row}
        require(len(residues)==1)
        targets.setdefault(residues.pop(),[]).append(sum(bits[s] for s in row))

    @cache
    def contribution(t, s, k):
        base_v = expand(*s[:2])
        base_e = expand(*s[2:])
        result = 0
        for x,y,z,w in family[k]:
            vertices, edges = list(base_v), list(base_e)
            vertices[t] -= 1  # The shared root was counted in both graphs.
            for i, count in enumerate(expand(x,y)):
                vertices[(i+t)%3] += count
            for i, count in enumerate(expand(z,w)):
                edges[(i+2*t)%3] += count
            result |= bits.get(signature(vertices,edges),0)
        return result

    for row in profiles:
        ordered = sorted(row,key=lambda item: sum(map(abs,item[1])))
        _,(a,b,c,d) = ordered[0]
        for k,child in enumerate(family):
            x,y,z,w = next(iter(child))
            options = targets[((a+b+x+y-1)%3,(c+d+z+w)%3)]
            mask = 0
            for j,(t,s) in enumerate(ordered):
                mask |= contribution(t,s,k)
                if j%8 == 7 and any(mask & goal == goal for goal in options):
                    break
            require(any(mask & goal == goal for goal in options))
    print("PASS: minimal profiles",len(profiles),"transfers",len(profiles)*len(family))


def main():
    graphs = graph_list()
    check_coverage(graphs)
    family = [set(map(tuple,row)) for row in json.loads((ROOT/'certificate.json').read_text())]
    require({(1,0,0,0)} in family)
    for row in family:
        require(all(good(s,2) for s in row) and any(good(s,1) for s in row))
    for left in family:
        for right in family:
            out = {s for u in left for v in right for s in attach(u,v)}
            require(any(row <= out for row in family))
    print("PASS: blocks",len(graphs),"bridge pairs",len(family)**2,flush=True)
    transfer_check(port_profiles(graphs),family)


if __name__ == '__main__':
    main()
