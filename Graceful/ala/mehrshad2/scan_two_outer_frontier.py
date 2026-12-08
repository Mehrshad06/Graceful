import json,subprocess
from pathlib import Path
from general_t2 import verify,partitions
ROOT=Path(__file__).resolve().parent
def main():
 rows=[]
 for n in [7,8,9]:
  for k in [2,3]:
   for parts in partitions(n):
    line=' '.join(map(str,[1,k,','.join(map(str,parts)),'.3',1,1,','.join(map(str,range(n)))]))+'\n'
    raw=subprocess.run([str(ROOT/'solvers/free_A_fixed_B_batch.exe')],input=line,text=True,capture_output=True,check=True).stdout;s=json.loads(raw)
    if s['status']=='FOUND':assert verify(1,k,parts,s['labels'])
    rows.append(dict(parts=parts,m0=1,k=k,B_step=1,seed=s if s['status']=='FOUND' else None,trial=s))
   (ROOT/'results'/'two_outer_frontier_seeds.json').write_text(json.dumps(rows,indent=2));print(n,k,'found',sum(r['seed'] is not None for r in rows if sum(r['parts'])==n and r['k']==k),flush=True)
if __name__=='__main__':main()
