from pathlib import Path
from collections import Counter
import json,time,random
from audit_t2 import R
ROOT=Path(__file__).resolve().parent

def find(parts,seconds=10):
 n=sum(parts);A,B,C,D=R(1,n,1);r=n//2;desired=Counter(parts);targets=list(range(r+1,r+n+1))+list(range(2*n+1,3*n+1));opts={d:[(i,n+j) for i,b in enumerate(B) for j,c in enumerate(C) if c-b==d] for d in targets};deg=[0]*(2*n);adj=[[] for _ in deg];chosen=[];found=None;nodes=0;start=time.monotonic();timed=False
 def topology_ok():
  closed=Counter();open_sizes=[];seen=set()
  for v in range(2*n):
   if v in seen or deg[v]==0:continue
   todo=[v];seen.add(v);members=[]
   while todo:
    x=todo.pop();members.append(x)
    for y in adj[x]:
     if y not in seen:seen.add(y);todo.append(y)
   if all(deg[x]==2 for x in members):closed[len(members)//2]+=1
   else:open_sizes.append(len(members))
  if any(closed[x]>desired[x] for x in closed):return False
  rem=[x for x,c in desired.items() if c>closed[x]]
  return not open_sizes or (rem and max(open_sizes)<=2*max(rem))
 def dfs(left):
  nonlocal found,nodes,timed
  nodes+=1
  if nodes%1024==1 and time.monotonic()-start>seconds:timed=True;return
  if not left:found=[(b,c-n) for b,c in chosen];return
  best=min(left,key=lambda d:sum(deg[b]<2 and deg[c]<2 for b,c in opts[d]));choices=[(b,c) for b,c in opts[best] if deg[b]<2 and deg[c]<2]
  if not choices:return
  for b,c in choices:
   deg[b]+=1;deg[c]+=1;adj[b].append(c);adj[c].append(b);chosen.append((b,c))
   if topology_ok():dfs(left-{best})
   if found:return
   chosen.pop();adj[b].pop();adj[c].pop();deg[b]-=1;deg[c]-=1
   if timed:return
 dfs(set(targets))
 return {'n':n,'parts':parts,'status':'FOUND' if found else 'UNKNOWN' if timed else 'EXHAUSTED_FIXED_R','edges':found,'nodes':nodes,'seconds':time.monotonic()-start}
if __name__=='__main__':
 partslist=[[2]*7,[2]*5+[4],[2]*4+[3,3]];rows=[]
 for p in partslist:
  a=find(p,10);rows.append(a);print({k:v for k,v in a.items() if k!='edges'},flush=True)
 (ROOT/'results'/'targeted_R_trades.json').write_text(json.dumps(rows,indent=2),encoding='utf-8')
