"""Exact search after relaxing A_0=8k+24 to A_0=8k+a.
First moments prune whole label sets before integer edge exact cover.
"""
import itertools,json
from collections import Counter
from pathlib import Path
from trade_formulas import canonical_orders
from periodic_prefix import certify,construct
from general_t2 import verify
ROOT=Path(__file__).resolve().parent
def main():
 models=0;nodes=0;hit=None
 for L in range(1,9):
  for low in itertools.combinations([8,10,11,12,13,14,15,16],L):
   tau=int(8 in low);numer=148+3*L-tau-3*sum(low)
   if numer%4:continue
   a=numer//4
   if not 0<=a<24:continue
   res=[(16-c)%8+1 for c in low]
   if len(set(res))<L or 7 in res:continue
   remaining=[r for r in range(1,9) if r not in res]
   domains=[([2] if r==7 else [u for u in range(3) if r+8*u+1<=24 and r+8*u+1!=a]) for r in remaining]
   for us in itertools.product(*domains):
    if sum(us)+tau!=3*L:continue
    models+=1;C=[(0,c) for c in low]+[(8,r+8*u+1) for r,u in zip(remaining,us)]
    target=Counter()
    for slope,c in C:
     start=17-c if slope==0 else c-1;r=(start-1)%8+1;u=(start-r)//8
     target.update(('F',r+8*j) for j in range(u));target.update(('H',r+8*j) for j in range(u-1,3))
    minus=Counter(('H',a-b) for b in range(8));minus.update(('F',abs(c-9)) if slope==0 else ('H',c-9) for slope,c in C)
    if any(target[key]<v for key,v in minus.items()):continue
    target.subtract(minus);keys=sorted(key for key,v in target.items() if v)
    if len(keys)!=16 or any(target[key]!=1 for key in keys):continue
    possible=[[(b,c) for b in range(8) for c,(s,v) in enumerate(C) if ('H' if s else 'F',v-b)==key] for key in keys]
    bd=[0]*8;cd=[0]*8;es=[]
    def dfs(todo):
     nonlocal nodes,hit
     nodes+=1
     if not todo:
      parts,bo,co=canonical_orders(8,es)
      if parts!=[2,2,2,2]:return False
      cert=dict(parts=parts,m0=1,B_step=1,B_order=bo,C_affine=[list(C[c]) for c in co],D_start=17,D_affine=[[0,9]],A_affine=[[8,a]])
      p=certify(cert)
      if p is None or p['k_min']>4:return False
      for m,k in [(1,p['k_min']),(3,p['k_min']+7)]:assert verify(m,k,parts,sum(construct(cert,m,k),[]))
      cert['proof']=p;hit=cert;return True
     best=None;options=[]
     for t in todo:
      opts=[(b,c) for b,c in possible[t] if bd[b]<2 and cd[c]<2]
      if not opts:return False
      if best is None or len(opts)<len(options):best=t;options=opts
     rest=[t for t in todo if t!=best]
     for b,c in options:
      bd[b]+=1;cd[c]+=1;es.append((b,c));found=dfs(rest);es.pop();bd[b]-=1;cd[c]-=1
      if found:return True
     return False
    if dfs(list(range(16))):break
   if hit:break
  if hit:break
 out=dict(models=models,nodes=nodes,certificate=hit,scope='Exact positive certificate search in a shifted-A template; failure gives no graph-negative conclusion')
 (ROOT/'results'/'exact_n8_shifted_A_discovery.json').write_text(json.dumps(out,indent=2));print(json.dumps(out,indent=2))
if __name__=='__main__':main()
