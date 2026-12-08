from pathlib import Path
import subprocess,json,time,gzip
from collections import Counter
from general_t2 import verify
from n5_outer_strip_scan import orders
ROOT=Path(__file__).resolve().parent
if __name__=='__main__':
    rows=[];start=time.monotonic()
    for k in range(1,25):
        for parts in [(5,),(2,3)]:
            for m in [1,2]:
                lines=[' '.join([str(m),str(k),','.join(map(str,parts)),'0.1','1','2',','.join(map(str,order))]) for order in orders(parts)]
                output=subprocess.run([str(ROOT/'solvers/free_A_fixed_B_batch.exe')],input='\n'.join(lines)+'\n',capture_output=True,text=True,check=True).stdout
                trials=[json.loads(x) for x in output.splitlines()];assert len(trials)==len(lines)
                found=[x for x in trials if x['status']=='FOUND']
                for x in found:assert verify(m,k,parts,x['labels'])
                row=dict(n=5,k=k,parts=parts,m0=m,B_step=2,status='CERTIFIED_ALL_M_IN_PARITY' if found else 'NO_WITNESS_IN_BOUNDED_FIXED_B_TEMPLATES',seed=found[0] if found else None,counts=dict(Counter(x['status'] for x in trials)),trials=trials);rows.append(row)
                print({key:val for key,val in row.items() if key not in ['trials','seed']},flush=True)
        (ROOT/'results'/'n5_free_A_outer_seeds.json.gz').write_bytes(gzip.compress(json.dumps(rows,separators=(',',':')).encode()))
    summary=dict(cases=len(rows),certified=sum(r['seed'] is not None for r in rows),elapsed=time.monotonic()-start,full_goal_complete=False,scope='Every positive seed certifies all m in one parity at its fixed k; bounded fixed-B failures are not graph negatives.')
    (ROOT/'results'/'n5_free_A_outer_scan_summary.json').write_text(json.dumps(summary,indent=2),encoding='utf-8');print(json.dumps(summary,indent=2))
