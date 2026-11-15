"""Enumerate 4-edge trades preserving each R core color's difference multiset.
Only swaps involving two low and two high C edges are considered.
"""
from pathlib import Path
from itertools import combinations,product
from collections import Counter
import json
from audit_t2 import R
ROOT=Path(__file__).resolve().parent

def signature(n,edges):
 adj=[[] for _ in range(2*n)]
 for b,c in edges:adj[b].append(n+c);adj[n+c].append(b)
 seen=set();parts=[]
 for v in range(2*n):
  if v in seen:continue
  todo=[v];seen.add(v);sz=0
  while todo:
   u=todo.pop();sz+=1
   for w in adj[u]:
    if w not in seen:seen.add(w);todo.append(w)
  parts.append(sz//2)
 return tuple(sorted(parts))

def trades(n,edges):
 h=(n-2)//4;r=n//2;A,B,C,D=R(1,n,1);low=set(range(h+1,h+r+1));el=[(b,c) for b,c in edges if c in low];hi_by_b={b:[c for bb,c in edges if bb==b and c not in low] for b in range(n)}
 result=[]
 for (b1,c1),(b2,c2) in combinations(sorted(el),2):
  if b1==b2 or c1==c2:continue
  b3=b2+C[c1]-C[c2];b4=b1+C[c2]-C[c1]
  if not 0<=b3<n or not 0<=b4<n or b3==b4:continue
  if len({b1,b2,b3,b4})<4:continue
  for c3,c4 in product(hi_by_b[b3],hi_by_b[b4]):
   if c3==c4:continue
   for a3,a4 in [(b1,b2),(b2,b1)]:
    oldh=sorted([C[c3]-b3,C[c4]-b4]);newh=sorted([C[c3]-a3,C[c4]-a4])
    if oldh!=newh:continue
    remove={(b1,c1),(b2,c2),(b3,c3),(b4,c4)};add={(b3,c1),(b4,c2),(a3,c3),(a4,c4)}
    if (add & (edges-remove)) or len(add)<4:continue
    new=(edges-remove)|add
    assert len(new)==len(edges)
    result.append((new,{'removed':sorted(remove),'added':sorted(add)}))
 return result

def main():
 rows=[]
 for n in [6,10,14,18,22,26]:
  E={(i,j) for i in range(n) for j in [i,(i+1)%n]};ts=trades(n,E);hist=Counter(signature(n,e) for e,t in ts)
  rows.append({'n':n,'trade_count':len(ts),'partitions':{'+'.join(map(str,p)):c for p,c in hist.items()},'trades':[dict(t,parts=signature(n,e)) for e,t in ts]})
  print(n,len(ts),hist,flush=True)
 (ROOT/'results'/'R_four_edge_trades.json').write_text(json.dumps(rows,indent=2),encoding='utf-8')
if __name__=='__main__':main()
