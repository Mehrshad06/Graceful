"""Larger seed m0=3; arbitrary A,C,D; only B is an AP."""
import json,subprocess
from general_t2 import verify
from n5_outer_strip_scan import orders,ROOT
OUT=ROOT/'results'/'odd_outer_fixed_seeds.json'
def main():
    rows=[]
    for k in [3,5,7,9,11,13]:
        for parts in [(5,),(2,3)]:
            for m,g in [(3,2),(1,4),(3,4),(3,3),(1,1)]:
                lines=[' '.join(map(str,[m,k,','.join(map(str,parts)),'.06',1,g,','.join(map(str,order))])) for order in orders(parts)]
                result=subprocess.run([str(ROOT/'solvers/free_A_fixed_B_batch.exe')],input='\n'.join(lines)+'\n',capture_output=True,text=True,check=True)
                trials=[json.loads(line) for line in result.stdout.splitlines()];found=[r for r in trials if r['status']=='FOUND']
                for r in found:assert verify(m,k,parts,r['labels'])
                row=dict(parts=parts,m0=m,k=k,B_step=g,seed=found[0] if found else None,trials=trials);rows.append(row)
                OUT.write_text(json.dumps(rows,indent=2),encoding='utf-8')
                print(parts,m,k,g,'FOUND' if found else 'NO_SEED',flush=True)
                if found and m==3 and g==2:break
if __name__=='__main__':main()
