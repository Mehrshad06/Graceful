"""Complete fixed-n theorem for 3<=n<=14, every core, min(m,k)=1."""
import json
from pathlib import Path
from general_t2 import partitions,verify
from n3_all_outer import construct as n3
from n4_all_cores import construct as n4
from n5_frontier_formulas import construct as n5
from n6_all_cores import construct as n6
from finite_one_outer_catalog import construct as table
from trade_formulas import construct as trade
ROOT=Path(__file__).resolve().parent
def construct(m,k,parts):
 n=sum(parts)
 if not 3<=n<=14 or m<1 or k<1 or min(m,k)!=1:raise ValueError('3<=n<=14 and min(m,k)=1 required')
 if n==3:return n3(m,k)
 if n==4:return n4(m,k,parts)
 if n==5:return n5(m,k,parts)
 if n==6:return n6(m,k,parts)
 if n in [7,8,9,11,12,13]:return table(m,k,parts)
 cert=next(c for c in json.loads((ROOT/'results'/'R_trade_formula_certificates.json').read_text()) if c['n']==n and c['parts']==list(parts))
 return trade(m,k,cert)
def main():
 checks=0;cores=0
 for n in range(3,15):
  for parts in partitions(n):
   cores+=1
   for a in list(range(1,31))+[1000]:
    for m,k in [(a,1),(1,a)]:assert verify(m,k,parts,sum(construct(m,k,parts),[]));checks+=1
 out=dict(core_types=cores,checks=checks,failures=0,theorem='Every core for 3<=n<=14 and arbitrary positive outer sizes with min(m,k)=1',scope='Explicit finite core tables plus exact outer extension; no arbitrary-n classification')
 (ROOT/'results'/'one_outer_through14_validation.json').write_text(json.dumps(out,indent=2));print(out)
if __name__=='__main__':main()
