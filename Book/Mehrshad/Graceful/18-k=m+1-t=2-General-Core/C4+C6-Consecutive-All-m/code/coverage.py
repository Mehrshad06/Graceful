from pathlib import Path
import sys,json,subprocess,time,collections
ROOT=Path(r'C:\0Me\IUST\Graceful\Graceful\ala')
sys.path.insert(0,str(ROOT/'mehrshad2'));sys.path.insert(0,str(ROOT/'mehrshadanti'))
from basic_proved_formulas import construct as old
from general_t2 import partitions,verify
from proved_periodic_formulas import UnprovedCase
from cycle_even_C4_families import construct_4C4
from n5_complete_C10_and_2C_frontier import construct_C10_all_mk

def build(m,parts):
    k=m+1
    if list(parts)==[5]:return construct_C10_all_mk(m,k)
    if list(parts)==[2,2,2,2]:
        flat=construct_4C4(m,k);n=8
        return [flat[:m],flat[m:m+n],flat[m+n:m+2*n],flat[m+2*n:]]
    return old(m,k,parts)

if __name__=='__main__':
    out=Path(__file__).resolve().parent;rows=[];checks=0;uncovered=[]
    for n in range(3,15):
        for parts in partitions(n):
            for m in list(range(1,13))+[19,20,49,50,99,100]:
                try:L=build(m,parts)
                except UnprovedCase:
                    uncovered.append({'m':m,'k':m+1,'parts':parts});continue
                # Extension constructors sometimes return flat arrays; normalize explicitly.
                if L and isinstance(L[0],int):L=[L[:m],L[m:m+n],L[m+n:m+2*n],L[m+2*n:]]
                assert verify(m,m+1,parts,sum(L,[])),(m,parts)
                checks+=1
    (out/'t2_existing_coverage.json').write_text(json.dumps({'verified_cases':checks,'uncovered_cases':len(uncovered),'uncovered':uncovered,'meaning':'Uncovered means no formula in the checked dispatcher; it is not a nongracefulness claim.','bounds':'3<=n<=14; m=1..12,19,20,49,50,99,100'},indent=2))
    # New unrestricted finite searches beyond the checked formula dispatcher.
    selected=[(9,[2,3]),(4,[2,2,3]),(4,[2,3,4]),(4,[3,3,3]),(3,[2,2,2,2,3]),(2,[2,2,2,2,2,3])]
    for m,parts in selected:
        cmd=[str(ROOT/'mehrshad2'/'solvers'/'t2_exact.exe'),str(m),str(m+1),','.join(map(str,parts)),'5','1']
        r=json.loads(subprocess.check_output(cmd,text=True));r['independent_check']=None
        if r['status']=='FOUND':
            assert verify(m,m+1,parts,r['labels']);r['independent_check']=True
        rows.append(r);print(m,parts,r['status'],flush=True)
        (out/'t2_new_searches.json').write_text(json.dumps(rows,indent=2))
    print('Verified formula cases:',checks,'Uncovered:',len(uncovered),flush=True)
