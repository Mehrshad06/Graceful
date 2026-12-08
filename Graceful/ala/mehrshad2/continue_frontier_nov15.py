import json,subprocess
from n5_outer_strip_scan import orders,ROOT
from general_t2 import verify
def main():
 rows=[]
 for parts,m,k,g in [((2,3),3,7,1),((2,3),4,7,1),((2,3),3,8,1),((5,),3,9,1),((5,),4,9,1),((2,3),2,7,3)]:
  lines=[' '.join(map(str,[m,k,','.join(map(str,parts)),'.4',1,g,','.join(map(str,o))])) for o in orders(parts)]
  output=subprocess.run([str(ROOT/'solvers/free_A_fixed_B_batch.exe')],input='\n'.join(lines)+'\n',capture_output=True,text=True,check=True).stdout
  trials=[json.loads(s) for s in output.splitlines()];good=[r for r in trials if r['status']=='FOUND']
  for r in good:assert verify(m,k,parts,r['labels'])
  rows.append(dict(parts=parts,m0=m,k=k,B_step=g,seed=good[0] if good else None,trials=trials))
  (ROOT/'results'/'frontier_nov15.json').write_text(json.dumps(rows,indent=2));print(parts,m,k,g,bool(good),flush=True)
if __name__=='__main__':main()
