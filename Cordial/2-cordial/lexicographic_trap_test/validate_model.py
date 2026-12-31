"""Independent finite validation of weak and full lexicographic CP models."""
from collections import Counter
from pathlib import Path
import json
import sys
from ortools.sat.python import cp_model
from lex_model import build_lex
from check_witnesses import metrics,neighbors

ROOT=Path(__file__).resolve().parent
sys.path.insert(0,str(ROOT.parent/'no_local_trap_attack'))
from check_model import matrices

def main():
    counts=Counter();records=[]
    for n in range(2,6):
        for t in range(n//2+1):
            all_rows=list(matrices(n,t))
            for sign in (1,-1):
                for full in (False,True):
                    model,A,item=build_lex(n,t,sign,full,True)
                    assert not model.validate()
                    p,r=item['p'],item['r'];target=item['hstar'];desired=item['h']
                    S=(1<<p)-1;T=(1<<r)-1
                    possible=[]
                    for rows in all_rows:
                        h,phiR,phiC,_,_=metrics(rows,S,T)
                        if h!=desired:continue
                        valid=True
                        for nextS,nextT,delta,move in neighbors(rows,S,T):
                            h2,pr2,pc2,_,_=metrics(rows,nextS,nextT)
                            assert h2==h+delta
                            if abs(h2-target)<1:
                                valid=False;break
                            if (abs(h2-target)==1 if full else h2==h) and pr2+pc2<phiR+phiC:
                                valid=False;break
                        if valid:possible.append(rows)
                    solver=cp_model.CpSolver();solver.parameters.num_search_workers=1
                    status=solver.solve(model)
                    assert (status in (cp_model.OPTIMAL,cp_model.FEASIBLE))==bool(possible)
                    counts['cases']+=1;counts['matrix_recounts']+=len(all_rows)
                    records.append({**item,'trap_count':len(possible),'solver_status':solver.status_name(status)})
    old=json.loads((ROOT.parent/'no_local_trap_attack/cp_deep_14_6.json').read_text(encoding='utf-8'))['records'][0]
    fixed=[]
    for full,simultaneous,expected in ((False,False,True),(False,True,False),(True,False,False)):
        model,A,item=build_lex(14,6,1,full,simultaneous)
        for i in range(14):
            for j in range(14):model.add(A[i][j]==(old['rows'][i]>>j&1))
        solver=cp_model.CpSolver();status=solver.solve(model)
        assert (status in (cp_model.OPTIMAL,cp_model.FEASIBLE))==expected
        fixed.append({'full':full,'simultaneous':simultaneous,'status':solver.status_name(status)})
    result={'status':'PASS','counts':dict(counts),'records':records,'fixed_old_trap_controls':fixed}
    (ROOT/'model_validation.json').write_text(json.dumps(result,indent=2),encoding='utf-8')
    print(json.dumps({'status':'PASS','counts':dict(counts)}))

if __name__=='__main__':main()
