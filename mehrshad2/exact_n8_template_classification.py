"""Integer-only exhaustive classification of one all-parameter n=8 template.
No floating MILP infeasibility is used as a proof.
"""
import json,itertools
from collections import Counter,defaultdict
from pathlib import Path
from trade_formulas import canonical_orders
from periodic_prefix import certify,construct
from general_t2 import verify
ROOT=Path(__file__).resolve().parent
def main():
 R=[2,3,4,5,7,8];counts=Counter();witnesses={};stats=[];models=0
 for b in range(3):
  for high2 in itertools.combinations([2,3],b):
   for high0 in itertools.combinations([r for r in R if r not in high2 and r!=2],b+1):
    models+=1;C=[(0,8),(0,11)]+[(8,1+r+8*(0 if r in high0 else 2 if r in high2 else 1)) for r in R]
    target=Counter()
    for a,c in C:
     start=17-c if a==0 else c-1;r=(start-1)%8+1;u=(start-r)//8
     target.update(('F',r+8*j) for j in range(u));target.update(('H',r+8*j) for j in range(u-1,3))
    subtract=Counter(('H',24-bb) for bb in range(8));subtract.update(('F',abs(c-9)) if a==0 else ('H',c-9) for a,c in C)
    if any(target[key]<v for key,v in subtract.items()):stats.append(dict(high0=high0,high2=high2,rejected='prefix resource mismatch'));continue
    target.subtract(subtract);keys=sorted(key for key,v in target.items() if v);assert len(keys)==16 and all(target[key]==1 for key in keys)
    possible=[]
    for kind,value in keys:
     possible.append([(bb,cc) for bb in range(8) for cc,(a,c) in enumerate(C) if ('H' if a else 'F',c-bb)==(kind,value)])
    bd=[0]*8;cd=[0]*8;chosen=[];local=Counter();nodes=0
    def dfs(todo):
     nonlocal nodes
     nodes+=1
     if not todo:
      parts,bo,co=canonical_orders(8,chosen);key=tuple(parts);counts[key]+=1;local[key]+=1
      if key not in witnesses:
       cert=dict(parts=parts,m0=1,B_step=1,B_order=bo,C_affine=[list(C[c]) for c in co],D_start=17,D_affine=[[0,9]])
       proof=certify(cert);assert proof and proof['k_min']==1
       for m,k in [(1,1),(3,5)]:assert verify(m,k,parts,sum(construct(cert,m,k),[]))
       cert['proof']=proof;witnesses[key]=cert
      return
     options=[];best=None
     for t in todo:
      opts=[(bb,cc) for bb,cc in possible[t] if bd[bb]<2 and cd[cc]<2]
      if not opts:return
      if best is None or len(opts)<len(options):best=t;options=opts
     rest=[t for t in todo if t!=best]
     for bb,cc in options:
      bd[bb]+=1;cd[cc]+=1;chosen.append((bb,cc));dfs(rest);chosen.pop();bd[bb]-=1;cd[cc]-=1
    dfs(list(range(16)))
    stats.append(dict(high0=high0,high2=high2,nodes=nodes,solutions=sum(local.values()),parts={str(k):v for k,v in local.items()}))
    print(models,'solutions',sum(local.values()),'nodes',nodes,flush=True)
 assert models==25
 out=dict(models=models,integer_nodes=sum(s.get('nodes',0) for s in stats),core_counts={str(k):v for k,v in sorted(counts.items())},witnesses=list(witnesses.values()),models_details=stats,scope='Exhaustive only for B=[0,7], A=8(k+3), D=[9]+AP(17,8,k-1), fixed C in [8,16], moving C=8k+c with 2<=c<=23, and all positive k. No graph-negative claim.')
 (ROOT/'results'/'exact_n8_template_classification.json').write_text(json.dumps(out,indent=2));print(out['core_counts'])
if __name__=='__main__':main()
