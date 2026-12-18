"""Construct a strong cubic-core witness from an admissible order-three action.

Input JSON: rows (0/1 strings), sigma_B, sigma_C (zero-based permutations).
No search for labels or automorphisms is performed.
"""
import argparse, json
from pathlib import Path

def canonical(n):
    q,r=divmod(n,3)
    return (q,q,q) if r==0 else (q+1,q,q) if r==1 else (q,q+1,q+1)

def construct(item):
    rows=item['rows']; n=len(rows)
    if n<3 or any(len(r)!=n or set(r)-set('01') or r.count('1')!=3 for r in rows):
        raise ValueError('expected a simple cubic bipartite core')
    if any(sum(rows[i][j]=='1' for i in range(n))!=3 for j in range(n)):
        raise ValueError('column degree is not three')
    b,c=item['sigma_B'],item['sigma_C']
    for p in [b,c]:
        if sorted(p)!=list(range(n)) or any(p[p[p[i]]]!=i for i in range(n)):
            raise ValueError('action must preserve the side and have cube identity')
    for i in range(n):
        for j in range(n):
            if rows[i][j]!=rows[b[i]][c[j]]:raise ValueError('not an automorphism')
            if rows[i][j]=='1' and b[i]==i and c[j]==j:
                raise ValueError('an edge joins two fixed vertices')
    def label(p):
        f=[-1]*n;fixed=[i for i in range(n) if p[i]==i]
        for i in range(n):
            if f[i]<0 and p[i]!=i:
                f[i]=0;f[p[i]]=1;f[p[p[i]]]=2
        colors=[x for x,count in enumerate(canonical(len(fixed))) for _ in range(count)]
        for i,x in zip(fixed,colors):f[i]=x
        return f
    return label(b),label(c)

if __name__=='__main__':
    p=argparse.ArgumentParser(__doc__);p.add_argument('input');p.add_argument('output')
    a=p.parse_args();item=json.loads(Path(a.input).read_text(encoding='utf8'))
    B,C=construct(item)
    Path(a.output).write_text(json.dumps({'B':B,'C':C,'method':'order-three orbits, no search'},indent=2),encoding='utf8')
