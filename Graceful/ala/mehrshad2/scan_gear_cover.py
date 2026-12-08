from pathlib import Path
from collections import defaultdict,Counter
import json,subprocess
from general_t2 import partitions,verify
ROOT=Path(__file__).resolve().parent

def canonical(triples,n):
 adj=defaultdict(list)
 for idx,(d,u,v) in enumerate(triples):adj[u].append((idx,v));adj[v].append((idx,u))
 seen=set();blocks=[]
 for start in range(1,n+1):
  if start in seen:continue
  vertices=[];edges=[];v=start;prev=None
  while True:
   seen.add(v);vertices.append(v);edge,w=next((e,w) for e,w in adj[v] if e!=prev);edges.append(edge)
   if w==start:break
   prev=edge;v=w
  blocks.append((vertices,edges))
 blocks.sort(key=lambda z:(len(z[0]),z[0]))
 return [len(v) for v,e in blocks],[n+triples[e][0] for vs,es in blocks for e in es],[n-v for vs,es in blocks for v in vs]

if __name__=='__main__':
 rows=[]
 for n in range(3,10):
  for parts in partitions(n):
   a=json.loads(subprocess.run([str(ROOT/'solvers/gear_cover.exe'),','.join(map(str,parts)),'0.5'],capture_output=True,text=True,check=True,timeout=3).stdout);a.update(n=n,parts=parts)
   if a['status']=='FOUND':
    pp,B,C=canonical(a['triples'],n);assert tuple(pp)==parts
    for k in [1,2,7,21]:assert verify(1,k,parts,[n]+B+C+[(3+j)*n for j in range(1,k+1)])
    a.update(B=B,C=C,independently_verified=True)
   rows.append(a)
  print(n,dict(Counter(x['status'] for x in rows if x['n']==n)),flush=True)
 (ROOT/'results'/'gear_triple_cover.json').write_text(json.dumps(rows,indent=2),encoding='utf-8')
