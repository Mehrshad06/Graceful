import json,subprocess
from n5_outer_strip_scan import orders,ROOT
from general_t2 import verify
def main():
    rows=[]
    tasks=[((2,3),3,k) for k in [2,4,6,7,8]]+[((5,),m,k) for k in [9,11] for m in [5,7]]
    for parts,m,k in tasks:
        lines=[' '.join(map(str,[m,k,','.join(map(str,parts)),'.3',1,2,','.join(map(str,order))])) for order in orders(parts)]
        output=subprocess.run([str(ROOT/'solvers/free_A_fixed_B_batch.exe')],input='\n'.join(lines)+'\n',capture_output=True,text=True,check=True).stdout
        trials=[json.loads(line) for line in output.splitlines()];good=[r for r in trials if r['status']=='FOUND']
        for r in good:assert verify(m,k,parts,r['labels'])
        rows.append(dict(parts=parts,m0=m,k=k,B_step=2,seed=good[0] if good else None,trials=trials))
        (ROOT/'results'/'fixed_frontier_seeds.json').write_text(json.dumps(rows,indent=2),encoding='utf-8')
        print(parts,m,k,'FOUND' if good else 'NO_SEED',flush=True)
if __name__=='__main__':main()
