"""Validate the model by exhaustive independent matrix enumeration in small orders."""
from collections import Counter
from itertools import combinations
from pathlib import Path
import json
import sys
from ortools.sat.python import cp_model
from exact_model import build

ROOT=Path(__file__).resolve().parent
sys.path.insert(0,str(ROOT.parent/'all_t_simultaneous_swap'))
from local_search import neighbors

def matrices(n,t):
    masks=[sum(1<<j for j in c) for c in combinations(range(n),t)]
    def visit(rows,degrees):
        if len(rows)==n:
            yield rows
            return
        remaining=n-len(rows)-1
        for mask in masks:
            next_degrees=[degree+(mask>>j&1) for j,degree in enumerate(degrees)]
            if all(x<=t<=x+remaining for x in next_degrees):
                yield from visit(rows+[mask],next_degrees)
    yield from visit([],[0]*n)

def main():
    checked=Counter();records=[]
    for n in range(2,6):
        for t in range(n//2+1):
            all_rows=list(matrices(n,t))
            for d in (1,2):
                for sign in (1,-1):
                    model,A,item=build(n,t,d,sign,lex=False)
                    p=item['p'];r=item['r'];h=item['h'];target=item['hstar']
                    S=(1<<p)-1;T=(1<<r)-1
                    traps=[]
                    for rows in all_rows:
                        actual=sum((rows[i]&T).bit_count() for i in range(p))
                        if actual!=h:continue
                        if all(abs(actual+delta-target)>=d for _,_,delta,_ in neighbors(rows,S,T)):
                            traps.append(rows)
                    solver=cp_model.CpSolver();solver.parameters.num_search_workers=1
                    status=solver.solve(model)
                    assert (status in (cp_model.FEASIBLE,cp_model.OPTIMAL))==bool(traps)
                    # Check the stronger symmetry reduction separately, not by assumption.
                    model2,_,_=build(n,t,d,sign,lex=True)
                    status2=solver.solve(model2)
                    assert (status2 in (cp_model.FEASIBLE,cp_model.OPTIMAL))==bool(traps)
                    model3,_,_=build(n,t,d,sign,lex=True,profiles=True)
                    status3=solver.solve(model3)
                    assert (status3 in (cp_model.FEASIBLE,cp_model.OPTIMAL))==bool(traps)
                    checked['cases']+=1;checked['labeled_matrices_recounted']+=len(all_rows)
                    records.append({**item,'matrix_count':len(all_rows),'trap_count':len(traps),
                                    'unsymmetrized':solver.status_name(status),'symmetrized':solver.status_name(status2),
                                    'histogram_cuts':solver.status_name(status3)})
    # Distance zero must admit a balanced target, providing a positive control.
    positive,_,_=build(4,2,0,1,lex=True)
    solver=cp_model.CpSolver()
    status=solver.solve(positive)
    assert status in (cp_model.OPTIMAL,cp_model.FEASIBLE)
    checked['positive_controls']+=1
    result={'status':'PASS','counts':dict(checked),'records':records}
    (ROOT/'model_validation.json').write_text(json.dumps(result,indent=2),encoding='utf-8')
    print(json.dumps({'status':'PASS','counts':dict(checked)}))

if __name__=='__main__':main()
