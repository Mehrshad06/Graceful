"""Enumerate core 2-factors with R's fixed B,C labels and core differences.
This asks which cycle partitions can use the SAME vertex-label sets.
It is an ansatz classification, never a graph non-gracefulness certificate.
"""
from pathlib import Path
from collections import Counter
import json,time
from audit_t2 import R
ROOT=Path(__file__).resolve().parent

def scan(n,k=1,seconds=10):
 A,B,C,D=R(1,n,k);h=(n-2)//4;r=n//2
 target=list(range(r*k+1,r*k+n+1))+list(range((k+1)*n+1,(k+2)*n+1))
 candidates={d:[(i,j) for i,b in enumerate(B) for j,c in enumerate(C) if c-b==d] for d in target}
 db=[0]*n;dc=[0]*n;chosen=[];hist=Counter();ex={};nodes=0;timed=False;start=time.monotonic()
 def signature():
  adj=[[] for _ in range(2*n)]
  for i,j in chosen:adj[i].append(n+j);adj[n+j].append(i)
  seen=set();parts=[]
  for v in range(2*n):
   if v in seen:continue
   todo=[v];seen.add(v);cnt=0
   while todo:
    u=todo.pop();cnt+=1
    for w in adj[u]:
     if w not in seen:seen.add(w);todo.append(w)
   parts.append(cnt//2)
  return tuple(sorted(parts))
 def dfs(left):
  nonlocal nodes,timed
  nodes+=1
  if nodes%1024==1 and time.monotonic()-start>seconds:timed=True;return
  if not left:
   assert db==dc==[2]*n
   p=signature();hist[p]+=1;ex.setdefault(p,list(chosen));return
  best=None;opts=None
  for d in left:
   choices=[(i,j) for i,j in candidates[d] if db[i]<2 and dc[j]<2]
   if not choices:return
   if opts is None or len(choices)<len(opts):best=d;opts=choices
  # A vertex must still have enough incident options to reach degree two.
  bcap=[0]*n;ccap=[0]*n
  for d in left:
   for i,j in candidates[d]:
    if db[i]<2 and dc[j]<2:bcap[i]+=1;ccap[j]+=1
  if any(db[i]+bcap[i]<2 or dc[i]+ccap[i]<2 for i in range(n)):return
  newleft=left-{best}
  for i,j in opts:
   db[i]+=1;dc[j]+=1;chosen.append((i,j));dfs(newleft);chosen.pop();db[i]-=1;dc[j]-=1
   if timed:return
 dfs(set(target))
 return {'n':n,'k':k,'nodes':nodes,'seconds':time.monotonic()-start,'complete':not timed,'partition_counts':{'+'.join(map(str,p)):cnt for p,cnt in sorted(hist.items())},'examples':{'+'.join(map(str,p)):es for p,es in ex.items()},'note':'No missing partition implies non-gracefulness; only fixed-R sets tested.'}
if __name__=='__main__':
 rows=[]
 for n in [6,10,14]:
  a=scan(n,seconds=10);rows.append(a);print(json.dumps({k:v for k,v in a.items() if k!='examples'}),flush=True)
 (ROOT/'results'/'R_fixed_sets_core_trades.json').write_text(json.dumps(rows,indent=2),encoding='utf-8')
