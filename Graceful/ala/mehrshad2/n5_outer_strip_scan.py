"""For each fixed k, certify all m in both parity classes from AP-B seeds.
No bounded failure is a nongracefulness result. The all-m implication uses
the proved one-sided extension lemma, not extrapolation of search samples.
"""
from pathlib import Path
from itertools import permutations,combinations
from collections import Counter
import subprocess,json,time,gzip
from general_t2 import verify
ROOT=Path(__file__).resolve().parent

def orders(parts):
    return [[0]+list(p) for p in permutations(range(1,5)) if p[0]<p[-1]] if tuple(parts)==(5,) else [list(pair)+[i for i in range(5) if i not in pair] for pair in combinations(range(5),2)]

if __name__=='__main__':
    rows=[];start=time.monotonic()
    for k in range(1,33):
        for parts in [(5,),(2,3)]:
            for m in [1,2]:
                lines=[' '.join([str(m),str(k),','.join(map(str,parts)),'0.08','1','2',','.join(map(str,order))]) for order in orders(parts)]
                output=subprocess.run([str(ROOT/'solvers/fixed_AP_batch.exe')],input='\n'.join(lines)+'\n',text=True,capture_output=True,check=True).stdout
                trials=[json.loads(x) for x in output.splitlines()];assert len(trials)==len(lines)
                found=[x for x in trials if x['status']=='FOUND']
                for x in found:assert verify(m,k,parts,x['labels'])
                row=dict(n=5,k=k,parts=parts,m0=m,B_step=2,status='CERTIFIED_ALL_M_IN_PARITY' if found else 'NO_WITNESS_IN_BOUNDED_TEMPLATES',seed=found[0] if found else None,counts=dict(Counter(x['status'] for x in trials)),trials=trials)
                rows.append(row)
                print({key:val for key,val in row.items() if key not in ['trials','seed']},flush=True)
        (ROOT/'results'/'n5_outer_strip_seeds.json.gz').write_bytes(gzip.compress(json.dumps(rows,separators=(',',':')).encode()))
    summary=dict(cases=len(rows),certified=sum(r['seed'] is not None for r in rows),elapsed=time.monotonic()-start,scope='For fixed k each seed certifies every m of one parity. UNKNOWN/EXHAUSTED concern the fixed-AP label templates only.',full_goal_complete=False)
    (ROOT/'results'/'n5_outer_strip_scan_summary.json').write_text(json.dumps(summary,indent=2),encoding='utf-8');print(json.dumps(summary,indent=2))
