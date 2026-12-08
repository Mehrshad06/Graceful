"""Connected even cores n=4..34, every positive m,k; no search."""
import json
from pathlib import Path
from basic_proved_formulas import construct
from general_t2 import verify
ROOT=Path(__file__).resolve().parent
def main():
 checks=0
 for n in range(4,35,2):
  for m in [1,2,3,5,11,23,1000]:
   for k in [1,2,3,7,19,31,997]:assert verify(m,k,[n],sum(construct(m,k,[n]),[]));checks+=1
 out=dict(checks=checks,failures=0,theorem='Every connected even core n=4..34 and every positive m,k',proof='documents/proofs/PROOFS_FA_connected_even_through34.md')
 (ROOT/'results'/'connected_even_through34_validation.json').write_text(json.dumps(out,indent=2));print(out)
if __name__=='__main__':main()
