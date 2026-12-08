"""Search monotone insertion gadgets in the normalized R construction.
Old core edges are preserved. Four B and two C per color are inserted.
"""
from pathlib import Path
from itertools import combinations,product
from collections import Counter
import json
from audit_t2 import R
from elementary_trades import signature
ROOT=Path(__file__).resolve().parent

def normalized(n,E):
 h=(n-2)//4;r=n//2;_,_,C,_=R(1,n,1);x=n+h+1;y=3*n-h;low=set(range(h+1,h+r+1))
 return [(b,0 if c in low else 1,C[c]-(x if c in low else y)) for b,c in E]

def gadget_patterns(bcut,ucut,K,missing):
 result=[]
 for color in [0,1]:
  cand=[(b,u) for b in range(bcut,bcut+4) for u in [ucut,ucut+1] if K+u-b in missing[color]];patterns=[]
  for es in combinations(cand,4):
   if sorted(K+u-b for b,u in es)!=missing[color]:continue
   if Counter(u for b,u in es)!=Counter({ucut:2,ucut+1:2}):continue
   db=Counter(b for b,u in es)
   if max(db.values())>2:continue
   patterns.append((es,db))
  result.append(patterns)
 out=[]
 for (e0,d0),(e1,d1) in product(*result):
  if any(d0[b]+d1[b]!=2 for b in range(bcut,bcut+4)):continue
  es={(b-bcut,u-ucut) for b,u in e0}|{(b-bcut,2+u-ucut) for b,u in e1}
  out.append({'parts':signature(4,es),'edges_low':e0,'edges_high':e1})
 return out

def find(n,E):
 r=n//2;nr=r+2;K=(3*nr+1)//2;edges=normalized(n,E);out=[]
 for bc,uc in product(range(n+1),range(r+1)):
  values=[[],[]]
  for b,c,u in edges:values[c].append(K+u+2*(u>=uc)-b-4*(b>=bc))
  if any(len(set(v))!=n or min(v)<1 or max(v)>n+4 for v in values):continue
  missing=[sorted(set(range(1,n+5))-set(v)) for v in values]
  for g in gadget_patterns(bc,uc,K,missing):out.append({'B_cut':bc,'C_cut':uc,'missing':missing,**g})
 return out
if __name__=='__main__':
 rows=[]
 for n in range(6,51,4):
  E={(i,j) for i in range(n) for j in [i,(i+1)%n]};f=find(n,E);rows.append({'n':n,'gadgets':f});print(n,len(f),[(x['B_cut'],x['C_cut'],x['parts']) for x in f[:8]],flush=True)
 (ROOT/'results'/'padding_consecutive_insertions.json').write_text(json.dumps(rows,indent=2),encoding='utf-8')
