from pathlib import Path
import json
from closure import close, diff, width
from itertools import product
root=Path(__file__).resolve().parent
def decode(line):
    n=ord(line[0])-63
    pairs = [(i,j) for j in range(n) for i in range(j)]
    return n,[(i,j) for k,(i,j) in enumerate(pairs) if (ord(line[1+k//6])-63)>>(5-k%6)&1]
base=set()
for line in (root/'blocks.g6').read_text().splitlines():
    n,edges=decode(line)
    options = [set() for _ in range(n)]
    for f in product(range(3), repeat=n):
        a,b = diff(f)
        if width(a,b)>2:
            continue
        c,d = diff((f[u]+f[v])%3 for u,v in edges)
        if width(c,d)<=2:
            for i,color in enumerate(f):
                if color == 0:
                    options[i].add((a,b,c,d))
    base.update(map(frozenset,options))
states=close(sorted(base,key=lambda s:(len(s),sorted(s))),2)
if not states:
    raise RuntimeError('Closure failed')
(root/'certificate.json').write_text(json.dumps(sorted(sorted(s) for s in states)),encoding='utf8')

