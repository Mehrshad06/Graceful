import json,random,subprocess
from pathlib import Path
from general_t2 import verify
ROOT=Path(__file__).resolve().parent
def main():
 rows=json.loads((ROOT/'results'/'remaining_frontier_one_outer.json').read_text());trials=[];rng=random.Random(1511)
 for idx,r in enumerate(rows):
  if r['status']=='FOUND':continue
  n=r['n'];parts=r['parts'];orders=[list(range(n)),list(range(0,n,2))+list(range(1,n,2))]
  for _ in range(2):o=list(range(n));rng.shuffle(o);orders.append(o)
  for order in orders:
   line=' '.join(map(str,[1,1,','.join(map(str,parts)),'2',1,1,','.join(map(str,order))]))+'\n'
   raw=subprocess.run([str(ROOT/'solvers/fixed_AP_batch.exe')],input=line,text=True,capture_output=True,check=True).stdout;s=json.loads(raw);trials.append(s)
   if s['status']=='FOUND':assert verify(1,1,parts,s['labels']);rows[idx]=s;break
  print(n,parts,rows[idx]['status'],flush=True)
  (ROOT/'results'/'remaining_frontier_one_outer_completed.json').write_text(json.dumps(rows,indent=2))
  (ROOT/'results'/'remaining_frontier_one_outer_retries.json').write_text(json.dumps(trials,indent=2))
if __name__=='__main__':main()
