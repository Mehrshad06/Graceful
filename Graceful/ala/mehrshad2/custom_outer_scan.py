import json,subprocess
from n5_outer_strip_scan import orders,ROOT
from general_t2 import verify
def main():
    rows=[]
    for k in range(3,24,2):
        lines=[' '.join(map(str,[3,k,'5','.2',1,2,','.join(map(str,order))])) for order in orders((5,))]
        out=subprocess.run([str(ROOT/'solvers/custom_outer_batch_v2.exe')],input='\n'.join(lines)+'\n',text=True,capture_output=True,check=True)
        trials=[json.loads(x) for x in out.stdout.splitlines()];good=[r for r in trials if r['status']=='FOUND']
        for r in good:assert verify(3,k,[5],r['labels'])
        rows.append(dict(k=k,m0=3,B_step=2,parts=[5],seed=good[0] if good else None,trials=trials,solver='solvers/custom_outer_batch_v2.exe'))
        (ROOT/'results'/'custom_outer_n5_seeds.json').write_text(json.dumps(rows,indent=2),encoding='utf-8')
        print(k,'FOUND' if good else 'NO_SEED',flush=True)
if __name__=='__main__':main()
