"""Broaden the exceptional-prefix ansatz; accept only exact certificates.
Negative solver results are search records, never graph nonexistence claims.
"""
import json,time
from pathlib import Path
from symbolic_periodic_milp import solve
ROOT=Path(__file__).resolve().parent
def main():
 out=[];start=time.monotonic()
 jobs=[]
 for delta in [17,19,21,23,25,27,29,31,33,35,37,39]:
  for d in [8,9,10,11,12,13,14,15,16]:
   if d<delta:jobs.append((delta,[[0,d]]))
 for delta in [17,21,25,29,33]:
  for prefix in [[[8,8]],[[8,16]],[[0,8],[0,9]],[[0,9],[0,11]],[[0,8],[8,8]],[[0,9],[8,9]]]:
   jobs.append((delta,prefix))
 for i,(delta,prefix) in enumerate(jobs):
  row=solve([2,2,2,2],delta,prefix,m0=1,g=1,seconds=2,free_A=True)
  out.append(row)
  (ROOT/'results'/'n8_four_squares_broad_search.json').write_text(json.dumps(dict(completed=i+1,total=len(jobs),seconds=time.monotonic()-start,records=out),indent=2))
  print(i+1,delta,prefix,row['status'],row.get('solver_status'),flush=True)
  if row.get('certificate'):break
if __name__=='__main__':main()
