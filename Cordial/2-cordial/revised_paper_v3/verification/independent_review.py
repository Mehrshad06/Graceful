"""Independent recheck of degree four and bounded complementary-target search."""
from pathlib import Path
from itertools import combinations
from collections import Counter
import json, random
import networkx as nx

ROOT = Path(__file__).resolve().parents[1]
OUT = ROOT / "verification"
RNG = random.Random(2026121403)
COUNTS = Counter()

def regular(n, degree=4):
    rows = [set((i+j) % n for j in range(degree)) for i in range(n)]
    for _ in range(80*n):
        a,b = RNG.sample(range(n), 2)
        u,v = RNG.choice(tuple(rows[a])), RNG.choice(tuple(rows[b]))
        if u != v and v not in rows[a] and u not in rows[b]:
            rows[a].remove(u)
            rows[b].remove(v)
            rows[a].add(v)
            rows[b].add(u)
    return rows

def graph(rows):
    n = len(rows)
    g = nx.Graph()
    g.add_nodes_from(range(n), part=0)
    g.add_nodes_from(range(n, 2*n), part=1)
    g.add_edges_from((i,n+j) for i,row in enumerate(rows) for j in row)
    return g

def representatives(n, degree):
    # A lexicographically maximal orbit representative has ordered rows and columns.
    masks = sorted((sum(1 << (n-1-j) for j in cols)
                    for cols in combinations(range(n), degree)), reverse=True)
    def visit(prefix, totals, signatures, last):
        if len(prefix) == n:
            if all(x == degree for x in totals):
                yield prefix
            return
        left = n-len(prefix)-1
        for mask in masks:
            if mask > last:
                continue
            bits = [(mask >> (n-1-j)) & 1 for j in range(n)]
            if any(signatures[j] == signatures[j-1] and bits[j] > bits[j-1]
                   for j in range(1,n)):
                continue
            sums = [x+y for x,y in zip(totals,bits)]
            if any(x > degree or x+left < degree for x in sums):
                continue
            yield from visit(prefix+(mask,), sums,
                             [2*x+y for x,y in zip(signatures,bits)], mask)
    seen = []
    for masks0 in visit((), [0]*n, [0]*n, (1<<n)-1):
        rows = [{j for j in range(n) if mask >> j & 1} for mask in masks0]
        g = graph(rows)
        if any(nx.is_isomorphic(g,h,node_match=lambda a,b:a["part"]==b["part"])
               for h in seen):
            continue
        seen.append(g)
        yield rows

def sparse_sets(rows, h, d, edge_count):
    n = len(rows)
    if edge_count:
        column = n-1
        neighbors = [i for i in range(n) if column in rows[i]]
        others = [i for i in range(n) if column not in rows[i]]
        selected = set(neighbors[-edge_count:] + others[:h-edge_count])
        occupied = set().union(*(rows[i] for i in selected))
        free = sorted(set(range(n))-occupied, reverse=True)
        columns = {column, *free[:h+d-1]}
    else:
        selected = set(range(n-h,n))
        occupied = set().union(*(rows[i] for i in selected)) if selected else set()
        columns = set(sorted(set(range(n))-occupied, reverse=True)[:h+d])
    assert len(selected)==h and len(columns)==h+d
    assert sum(len(rows[i] & columns) for i in selected)==edge_count
    return selected,columns

def recounted(rows, a,b,c,d):
    n = len(rows)
    assert all(len(row)==4 for row in rows)
    assert all(sum(j in row for row in rows)==4 for j in range(n))
    edge_labels = [int(x!=y) for x in a for y in b]
    edge_labels += [int(b[i]!=c[j]) for i,row in enumerate(rows) for j in row]
    edge_labels += [int(x!=y) for x in c for y in d]
    labels = a+b+c+d
    assert abs(labels.count(1)-labels.count(0))<=1
    assert abs(edge_labels.count(1)-edge_labels.count(0))<=1
    COUNTS["direct_witnesses"] += 1
    return [labels.count(0),labels.count(1),edge_labels.count(0),edge_labels.count(1)]

def labeling12(rows):
    n = len(rows)
    if n==8:
        for selected in combinations(range(n),2):
            for columns in combinations(range(n),2):
                if sum(j in rows[i] for i in selected for j in columns)==3:
                    return [1], [int(i not in selected) for i in range(n)], \
                           [int(j in columns) for j in range(n)], [0,0]
        components = list(nx.connected_components(graph(rows)))
        assert len(components)==2
        b,c = [0]*n,[0]*n
        for component in components:
            bs = sorted(x for x in component if x<n)
            cs = sorted(x-n for x in component if x>=n)
            assert len(bs)==len(cs)==4 and all(rows[x]==set(cs) for x in bs)
            for x in bs[-2:]:
                b[x]=1
            for x in cs[-2:]:
                c[x]=1
        COUNTS["K44_union_cases"] += 1
        return [1],b,c,[0,1]
    q,r = divmod(n,10)
    pars = [(q,0,0),(q,0,0),(q+1,0,2),(q,1,0),(q,1,0),
            (q,1,0),(q+1,0,1),(q+1,0,1),(q+2,0,3),(q+1,0,0)]
    h,d,e = pars[r]
    selected,columns = sparse_sets(rows,h,d,e)
    return [1],[int(i not in selected) for i in range(n)], \
           [int(j in columns) for j in range(n)],[0,0]

def labeling11(rows):
    n = len(rows)
    assert n%2==0
    if n==8:
        selected = {n-2,n-1}
        u,v = rows[n-2],rows[n-1]
        if u & v:
            columns = {max(u & v),max(set(range(n))-u-v)}
        else:
            columns = set(sorted(v)[-2:])
    else:
        h = (n+5)//6
        selected,columns = sparse_sets(rows,h,0,3*h-n//2)
    return [1],[int(i not in selected) for i in range(n)], \
           [int(j in columns) for j in range(n)],[0]

def target(rows):
    n = len(rows)
    r,p = n//2,(n+1)//2
    if n<=9:
        choices = combinations(range(n),r)
    else:
        choices = (RNG.sample(range(n),r) for _ in range(128))
    for columns0 in choices:
        columns = set(columns0)
        weights = [2*len(row & columns)-4 for row in rows]
        desired = sum(weights)//2
        states = {(0,0):()}
        for i,w in enumerate(weights):
            for (size,total),indices in list(states.items()):
                if size<p:
                    states.setdefault((size+1,total+w), indices+(i,))
        if (p,desired) in states:
            selected = set(states[p,desired])
            e = sum(len(rows[i] & columns) for i in selected)
            assert e==n
            return dict(B1=sorted(selected),C1=sorted(columns),edges=e,
                        triple=[2*p-n,2*r-n,0])
    return None

samples = []
by_n = {}
for n in range(4,8):
    reps = list(representatives(n,4))
    by_n[n] = len(reps)
    samples += [(f"representative_{n}_{i}",rows) for i,rows in enumerate(reps)]
for n in list(range(4,33))+[40,41,62,64]:
    samples += [(f"switched_{n}_{i}",regular(n)) for i in range(4)]
for n in range(8,33):
    sizes = [4]*(n//4-1)+[n%4+4]
    rows,offset = [],0
    for size in sizes:
        rows += [{offset+j for j in row} for row in regular(size)]
        offset += size
    samples.append((f"disconnected_{n}",rows))
assert by_n=={4:1,5:1,6:4,7:16}
results = []
for name,rows in samples:
    n = len(rows)
    witnesses = {"22":recounted(rows,[1,1],[1]*n,[0]*n,[0,0])}
    a,b,c,d = labeling12(rows)
    witnesses["12"] = recounted(rows,a,b,c,d)
    recounted(rows,[0,1]+a,b,c,d+[0,1])
    tr = [{i for i,row in enumerate(rows) if j in row} for j in range(n)]
    a,b,c,d = labeling12(tr)
    witnesses["21"] = recounted(rows,d,c,b,a)
    if n%2==0:
        a,b,c,d = labeling11(rows)
        witnesses["11"] = recounted(rows,a,b,c,d)
    balanced = target(rows)
    COUNTS["balanced_targets_found" if balanced else "balanced_targets_unfound"] += 1
    if balanced:
        # Apply the same middle labels to the bipartite complement and recount all bases.
        comp = [set(range(n))-row for row in rows]
        b = [int(i in balanced["B1"]) for i in range(n)]
        c = [int(j in balanced["C1"]) for j in range(n)]
        assert all(len(x)==n-4 for x in comp)
        for m,k,x,y in [(2,2,0,0),(1,2,1,0),(1,1,1,-1)]:
            a=[1]*((m+x)//2)+[0]*((m-x)//2)
            d=[1]*((k+y)//2)+[0]*((k-y)//2)
            e1=sum(v!=w for v in a for w in b)+sum(b[i]!=c[j] for i,row in enumerate(comp) for j in row)+sum(v!=w for v in c for w in d)
            order=m+k+2*n
            assert abs(2*(sum(a+b+c+d))-order)<=1
            assert abs(2*e1-n*(m+k+n-4))<=1
            COUNTS["complement_base_witnesses"] += 1
    results.append(dict(name=name,n=n,connected=nx.is_connected(graph(rows)),
                        rows=[sorted(x) for x in rows],witnesses=witnesses,
                        complementary_target=balanced))
COUNTS["graphs"] = len(samples)
COUNTS["connected_graphs"] = sum(x["connected"] for x in results)
COUNTS["disconnected_graphs"] = len(results)-COUNTS["connected_graphs"]
report = dict(status="PASS",seed=2026121403,small_representatives=by_n,
              counts=dict(COUNTS),results=results)
(OUT/"independent_review.json").write_text(json.dumps(report,indent=2)+"\n")
print(dict(COUNTS))
