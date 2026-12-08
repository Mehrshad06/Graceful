from pathlib import Path
from itertools import combinations,product
from collections import Counter
import json
from padding_search import normalized
from elementary_trades import signature
ROOT=Path(__file__).resolve().parent

def find(n,E):
 r=n//2;K=(3*(r+2)+1)//2;old=normalized(n,E);old_by=[[e for e in old if e[1]==c] for c in [0,1]];out=[]
 for bc in range(n+1):
  options=[[],[]]
  for color in [0,1]:
   for uc in range(r+1):
    vals=[K+u+2*(u>=uc)-b-4*(b>=bc) for b,c,u in old_by[color]]
    if len(set(vals))!=n or min(vals)<1 or max(vals)>n+4:continue
    missing=sorted(set(range(1,n+5))-set(vals));cand=[(b,u) for b in range(bc,bc+4) for u in [uc,uc+1] if K+u-b in missing]
    for es in combinations(cand,4):
     if sorted(K+u-b for b,u in es)!=missing:continue
     if Counter(u for b,u in es)!=Counter({uc:2,uc+1:2}):continue
     db=Counter(b for b,u in es)
     if max(db.values())<=2:options[color].append((uc,missing,es,db))
  for a,b in product(*options):
   if any(a[3][v]+b[3][v]!=2 for v in range(bc,bc+4)):continue
   es={(v-bc,u-a[0]) for v,u in a[2]}|{(v-bc,2+u-b[0]) for v,u in b[2]}
   out.append({'B_cut':bc,'C_cuts':[a[0],b[0]],'parts':signature(4,es),'missing':[a[1],b[1]],'new_edges':[a[2],b[2]]})
 return out
if __name__=='__main__':
 rows=[]
 for n in range(6,51,4):
  E={(i,j) for i in range(n) for j in [i,(i+1)%n]};f=find(n,E);rows.append({'n':n,'gadgets':f});print(n,len(f),[(x['B_cut'],x['C_cuts'],x['parts']) for x in f[:6]],flush=True)
 (ROOT/'results'/'padding_independent_color_insertions.json').write_text(json.dumps(rows,indent=2),encoding='utf-8')
