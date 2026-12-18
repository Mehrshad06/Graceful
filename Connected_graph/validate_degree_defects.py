import json
from pathlib import Path
root=Path(__file__).resolve().parent
checked=forced=0
minimum=11550
for line in (root/"degree_defect11.jsonl").read_text().splitlines():
    record=json.loads(line)
    text=record["g6"]
    n=ord(text[0])-63
    assert n==11
    edges=[]
    degree=[0]*n
    bit=0
    for j in range(1,n):
        for i in range(j):
            present=((ord(text[1+bit//6])-63)>>(5-bit%6))&1
            edges.append((i,j,present))
            if present:
                degree[i]+=1
                degree[j]+=1
            bit+=1
    assert sum(degree)==36 and min(degree)>=3 and max(degree)<=5
    for complement,key in enumerate(("labels","complement_labels")):
        f=[int(a) for a in record[key]]
        assert len(f)==n and all(c in (0,1,2) for c in f)
        vc=[f.count(c) for c in range(3)]
        ec=[0,0,0]
        adjacency=[[] for _ in range(n)]
        for u,v,present in edges:
            if bool(present)!=bool(complement):
                ec[(f[u]+f[v])%3]+=1
                adjacency[u].append(v)
                adjacency[v].append(u)
        seen={0}
        stack=[0]
        while stack:
            for u in adjacency[stack.pop()]:
                if u not in seen:
                    seen.add(u)
                    stack.append(u)
        assert len(seen)==n
        assert max(vc)-min(vc)<=1 and max(ec)-min(ec)<=1
    exceptional=[i for i,d in enumerate(degree) if d%3]
    if len(exceptional)==2:
        f=record["labels"]
        assert f[exceptional[0]]==f[exceptional[1]]
        forced+=1
    assert 0<record["original_count"]<=11550 and 0<record["complement_count"]<=11550
    minimum=min(minimum,record["original_count"])
    checked+=1
summary=dict(graphs=checked,witnesses=2*checked,two_defect_graphs=forced,minimum_original_count=minimum,fixed_size_partitions=11550)
(root/"degree_defect11_validation.json").write_text(json.dumps(summary,indent=2),encoding="utf8")
print(summary)
