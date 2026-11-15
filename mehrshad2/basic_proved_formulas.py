"""Unified entry point for direct formulas and finite proof tables.
Advanced replication/lift families remain in their separate modules.
"""
import json
from pathlib import Path
from general_t2 import verify,partitions
from proved_periodic_formulas import construct as periodic,reverse_components,UnprovedCase
from fixed_outer_formulas import construct as fixed
from small_outer_catalog import construct as small
from new_full_outer_formulas import construct as full
from one_outer_through14 import construct as one
from audit_t2 import R,S
from n3_all_outer import construct as n3
from n4_all_cores import construct as n4
from n5_frontier_formulas import construct as n5
from n6_all_cores import construct as n6
from trade_formulas import construct as trade
ROOT=Path(__file__).resolve().parent
def construct(m,k,parts):
 parts=list(parts);n=sum(parts)
 if any(type(x)!=int or x<1 for x in [m,k]) or n<3 or parts!=sorted(parts) or any(type(x)!=int or x<2 for x in parts):raise ValueError('positive integer outer sizes and sorted valid core partition required')
 if parts==[n]:
  if n%4==2:return R(m,n,k)
  if n%4==0 and (m%2==0 or k%2==0):return S(m,n,k) if k%2==0 else reverse_components(S(k,n,m),parts)
 if n==3:return n3(m,k)
 if n==4:return n4(m,k,parts)
 if n==6:return n6(m,k,parts)
 if n in [10,14]:
  c=next(c for c in json.loads((ROOT/'results'/'R_trade_formula_certificates.json').read_text()) if c['n']==n and c['parts']==parts);return trade(m,k,c)
 if n<=14 and min(m,k)==1:return one(m,k,parts)
 for build in [full,periodic,fixed,small]:
  try:return build(m,k,parts)
  except UnprovedCase:pass
 raise UnprovedCase('No formula in this dispatcher; other lift modules may apply; not a nongracefulness verdict')
def main():
 checks=0;cores=set()
 for maxn,bound in [(10,3),(12,2)]:
  for n in range(3,maxn+1):
   for parts in partitions(n):
    cores.add((n,parts))
    for little in range(1,bound+1):
     for large in [1,2,3,4,5,9,21,1000]:
      for m,k in [(little,large),(large,little)]:assert verify(m,k,parts,sum(construct(m,k,parts),[]));checks+=1
 out=dict(checks=checks,core_types=len(cores),failures=0,theorems=['Every core, 3<=n<=10, min(m,k)<=3','Every core, 3<=n<=12, min(m,k)<=2'],scope='Finite core certificates plus unbounded outer-extension proof')
 (ROOT/'results'/'basic_proved_formulas_validation.json').write_text(json.dumps(out,indent=2));print(out)
if __name__=='__main__':main()
