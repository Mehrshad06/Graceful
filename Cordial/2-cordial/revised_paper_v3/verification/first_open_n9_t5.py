"""Fresh bounded evidence at n=9,t=5 using the fixed-connector recurrence."""
from pathlib import Path
import random,json
import networkx as nx
ROOT=Path(__file__).resolve().parents[1]
rng=random.Random(2026121409)
def graph(rows):
    n=len(rows)
    g=nx.Graph()
    g.add_nodes_from(range(2*n))
    g.add_edges_from((i,n+j) for i,row in enumerate(rows) for j in row)
    return g
def random_rows():
    rows=[set((i+j)%9 for j in range(5)) for i in range(9)]
    for _ in range(720):
        a,b=rng.sample(range(9),2)
        u,v=rng.choice(tuple(rows[a])),rng.choice(tuple(rows[b]))
        if u!=v and v not in rows[a] and u not in rows[b]:
            rows[a].remove(u)
            rows[b].remove(v)
            rows[a].add(v)
            rows[b].add(u)
    return rows
def complement(rows):
    return [set(range(9))-row for row in rows]
def witness(rows,m,k):
    n=9
    for mask in range(1<<n):
        c=[mask>>j&1 for j in range(n)]
        v=2*sum(c)-n
        weights=[2*sum(c[j] for j in row)-5 for row in rows]
        states={(0,0):0}
        for i,w in enumerate(weights):
            for (p,z),b in list(states.items()):
                states.setdefault((p+1,z+w),b|(1<<i))
        for (p,z),mask_b in states.items():
            u=2*p-n
            g=sum(weights)-2*z
            for x in range(-m,m+1,2):
                for eps in [-1,0,1]:
                    y=eps-x-u-v
                    if abs(y)>k or (y-k)%2 or abs(g-x*u-v*y)>1:
                        continue
                    a=[1]*((m+x)//2)+[0]*((m-x)//2)
                    b=[mask_b>>i&1 for i in range(n)]
                    d=[1]*((k+y)//2)+[0]*((k-y)//2)
                    e1=sum(s!=t for s in a for t in b)
                    e1+=sum(b[i]!=c[j] for i,row in enumerate(rows) for j in row)
                    e1+=sum(s!=t for s in c for t in d)
                    labels=a+b+c+d
                    q=n*(m+k+5)
                    assert abs(2*sum(labels)-len(labels))<=1 and abs(2*e1-q)<=1
                    return dict(A=a,B=b,C=c,D=d,V0=labels.count(0),V1=sum(labels),
                                E0=q-e1,E1=e1)
    return None
h1=[set((i+j)%9 for j in range(4)) for i in range(9)]
h2=[set(range(4)) for _ in range(4)]
h2 += [set(range(4,9))-{4+i} for i in range(5)]
samples=[("complement_of_circulant_quartic",complement(h1)),
         ("complement_of_disconnected_quartic",complement(h2))]
seen=[graph(rows) for _,rows in samples]
attempts=0
while len(samples)<52:
    attempts+=1
    rows=random_rows()
    g=graph(rows)
    if any(nx.is_isomorphic(g,h) for h in seen):
        continue
    samples.append((f"random_{len(samples)-1:02}",rows))
    seen.append(g)
    assert attempts<50000
results=[]
for name,rows in samples:
    assert all(len(row)==5 for row in rows)
    assert all(sum(j in row for row in rows)==5 for j in range(9))
    witnesses={}
    for m,k in [(2,2),(1,2),(1,1)]:
        w=witness(rows,m,k)
        assert w is not None
        witnesses[f"{m}{k}"]=w
    results.append(dict(name=name,rows=[sorted(row) for row in rows],witnesses=witnesses))
data=dict(status="PASS",n=9,t=5,seed=2026121409,connectors=52,instances=156,
          cordial=156,noncordial=0,discrepancies=0,random_attempts=attempts,
          pairwise_nonisomorphic=True,uniform_sampling=False,results=results)
(ROOT/"verification/first_open_n9_t5.json").write_text(json.dumps(data,indent=2)+"\n")
print({k:v for k,v in data.items() if k!="results"})
