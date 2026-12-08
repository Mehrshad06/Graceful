import json,random,subprocess
from pathlib import Path
from general_t2 import verify
ROOT=Path(__file__).resolve().parent
def main():
 rows=json.loads((ROOT/'results'/'two_outer_frontier_seeds.json').read_text());rng=random.Random(15112)
 for idx,r in enumerate(rows):
  if r['seed']:continue
  parts=r['parts'];n=sum(parts);k=r['k'];orders=[list(range(n)),list(range(0,n,2))+list(range(1,n,2))]
  for _ in range(3):o=list(range(n));rng.shuffle(o);orders.append(o)
  for o in orders:
   line=' '.join(map(str,[1,k,','.join(map(str,parts)),'2',1,1,','.join(map(str,o))]))+'\n'
   raw=subprocess.run([str(ROOT/'solvers/free_A_fixed_B_batch.exe')],input=line,text=True,capture_output=True,check=True).stdout;s=json.loads(raw)
   r.setdefault('retry_trials',[]).append(s)
   if s['status']=='FOUND':assert verify(1,k,parts,s['labels']);r['seed']=s;break
  print(n,k,parts,bool(r['seed']),flush=True)
  (ROOT/'results'/'two_outer_frontier_completed.json').write_text(json.dumps(rows,indent=2))
if __name__=='__main__':main()
