"""Explicit order-three projective-plane incidence graph, no external dependency."""
from itertools import product
def graph():
    vectors=[]
    for v in product(range(3),repeat=3):
        if v==(0,0,0):continue
        first=next(x for x in v if x);u=tuple((x*(1 if first==1 else 2))%3 for x in v)
        if u not in vectors:vectors.append(u)
    adj=[[j for j,l in enumerate(vectors)if sum(x*y for x,y in zip(v,l))%3==0]for v in vectors]
    assert len(vectors)==13 and all(len(row)==4 for row in adj)
    assert all(sum(c in row for row in adj)==4 for c in range(13))
    for i in range(13):
        for j in range(i):assert len(set(adj[i])&set(adj[j]))==1
    return {'adjacency':adj,'points_and_lines':vectors,'degree':4}
if __name__=='__main__':
    import json,argparse
    from pathlib import Path
    p=argparse.ArgumentParser();p.add_argument('output');a=p.parse_args();Path(a.output).write_text(json.dumps(graph(),indent=2))
