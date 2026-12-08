"""Every n=7 core with min(m,k)=1, via four finite proof seeds."""
import json
from pathlib import Path
from general_t2 import verify
from proved_periodic_formulas import reverse_components
ROOT=Path(__file__).resolve().parent
TABLE={(2,2,3):([21,7,19,11,18,23,10],8),(2,5):([21,19,12,17,20,7,13],8),(3,4):([9,21,14,22,18,15,23],17),(7,):([21,20,7,12,11,22,19],23)}
def construct(m,k,parts):
 parts=tuple(parts)
 if parts not in TABLE or m<1 or k<1 or min(m,k)!=1:raise ValueError('n=7 sorted core partition and one outer size 1 required')
 C,d=TABLE[parts];size=m if k==1 else k
 L=[[28+7*j for j in range(size)],list(range(7)),list(C),[d]]
 return L if k==1 else reverse_components(L,parts)
def main():
 checks=0
 for parts in TABLE:
  for a in list(range(1,151))+[1000]:
   for m,k in [(a,1),(1,a)]:assert verify(m,k,parts,sum(construct(m,k,parts),[]));checks+=1
 result=dict(checks=checks,failures=0,theorem='Every n=7 simple 2-regular bipartite core, min(m,k)=1',proof='documents/proofs/PROOFS_FA_n7_one_outer.md')
 (ROOT/'results'/'n7_one_outer_validation.json').write_text(json.dumps(result,indent=2));print(result)
if __name__=='__main__':main()
