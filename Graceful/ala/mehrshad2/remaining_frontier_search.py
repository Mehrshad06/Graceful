"""Target the first uncovered outer size and new complete core tables."""
import json,subprocess
from pathlib import Path
from general_t2 import verify,partitions
from n5_outer_strip_scan import orders
ROOT=Path(__file__).resolve().parent
def main():
 rows=[]
 for parts in [(5,),(2,3)]:
  for m,g in [(9,1),(11,1),(13,1),(9,2)]:
   lines=[' '.join(map(str,[m,9,','.join(map(str,parts)),'.3',1,g,','.join(map(str,o))])) for o in orders(parts)]
   out=subprocess.run([str(ROOT/'solvers/free_A_fixed_B_batch.exe')],input='\n'.join(lines)+'\n',capture_output=True,text=True,check=True).stdout
   trials=[json.loads(x) for x in out.splitlines()];good=[r for r in trials if r['status']=='FOUND']
   for r in good:assert verify(m,9,parts,r['labels'])
   rows.append(dict(parts=parts,m0=m,k=9,B_step=g,seed=good[0] if good else None,trials=trials))
   (ROOT/'results'/'remaining_frontier_outer9.json').write_text(json.dumps(rows,indent=2));print(parts,m,g,bool(good),flush=True)
 larger=[]
 for n in [11,12,13]:
  for parts in partitions(n):
   line=' '.join(map(str,[1,1,','.join(map(str,parts)),'.2',1,1,','.join(map(str,range(n)))]))+'\n'
   raw=subprocess.run([str(ROOT/'solvers/free_A_fixed_B_batch.exe')],input=line,text=True,capture_output=True,check=True).stdout;r=json.loads(raw)
   if r['status']=='FOUND':assert verify(1,1,parts,r['labels'])
   larger.append(r)
  (ROOT/'results'/'remaining_frontier_one_outer.json').write_text(json.dumps(larger,indent=2));print('n',n,'found',sum(r['status']=='FOUND' for r in larger if r['n']==n),'total',len(list(partitions(n))),flush=True)
if __name__=='__main__':main()
