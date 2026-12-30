"""Integer CP-SAT model of a positive-distance three-move local trap."""
from pathlib import Path
import argparse
import json
import sys
import time
from itertools import combinations_with_replacement
from ortools.sat.python import cp_model

ROOT=Path(__file__).resolve().parent
sys.path.insert(0,str(ROOT.parent/'general_t_attack'))
from verify import row_target

CASES=[(8,4),(9,4),(10,4),(10,5),(11,5),(12,5),(12,6),(13,5),(14,5),(14,6)]

def build(n,t,d,sign,lex=True,profiles=False):
    label,p,r,target=row_target(n,t)
    h=target-sign*d
    model=cp_model.CpModel()
    A=[[model.new_bool_var(f'a_{i}_{j}') for j in range(n)] for i in range(n)]
    for i in range(n):model.add(sum(A[i])==t)
    for j in range(n):model.add(sum(A[i][j] for i in range(n))==t)
    rb=[model.new_int_var(0,t,f'r_{i}') for i in range(n)]
    sc=[model.new_int_var(0,t,f's_{j}') for j in range(n)]
    for i in range(n):model.add(rb[i]==sum(A[i][:r]))
    for j in range(n):model.add(sc[j]==sum(A[i][j] for i in range(p)))
    model.add(sum(rb[:p])==h)
    # Independent permutations within each of the four blocks preserve every constraint.
    for group in (range(p),range(p,n)):
        for i in list(group)[:-1]:
            model.add(rb[i]<=rb[i+1])
            if lex:
                same=model.new_bool_var(f'row_equal_{i}')
                model.add(rb[i]==rb[i+1]).only_enforce_if(same)
                model.add(rb[i]!=rb[i+1]).only_enforce_if(same.Not())
                model.add(sum((1<<j)*A[i][j] for j in range(n))<=sum((1<<j)*A[i+1][j] for j in range(n))).only_enforce_if(same)
    for group in (range(r),range(r,n)):
        for j in list(group)[:-1]:
            model.add(sc[j]<=sc[j+1])
            if lex:
                same=model.new_bool_var(f'col_equal_{j}')
                model.add(sc[j]==sc[j+1]).only_enforce_if(same)
                model.add(sc[j]!=sc[j+1]).only_enforce_if(same.Not())
                model.add(sum((1<<i)*A[i][j] for i in range(n))<=sum((1<<i)*A[i][j+1] for i in range(n))).only_enforce_if(same)
    # Necessary graphically realizable histogram sums make useful propagation cuts.
    if h>=0:
        model.add(sum(rb[p:])==r*t-h)
        model.add(sum(sc[r:])==p*t-h)
    if profiles:
        def choices(size,total):
            return [x for x in combinations_with_replacement(range(t+1),size) if sum(x)==total]
        def allowed(inner,outer,total_inner,total_outer):
            result=[]
            for left in choices(inner,total_inner):
                for right in choices(outer,total_outer):
                    if all(not(0<sign*(b-a)<2*d) for a in left for b in right):
                        result.append(left+right)
            return result
        row_profiles=allowed(p,n-p,h,r*t-h)
        column_profiles=allowed(r,n-r,h,p*t-h)
        model.add_allowed_assignments(rb,row_profiles)
        model.add_allowed_assignments(sc,column_profiles)
    domain=cp_model.Domain.from_intervals([[-2*t-2,0],[2*d,2*t+2]])
    def forbid(expression,name):
        delta=model.new_int_var_from_domain(domain,name)
        model.add(delta==sign*expression)
    for i in range(p):
        for i0 in range(p,n):forbid(rb[i0]-rb[i],f'B_{i}_{i0}')
    for j in range(r):
        for j0 in range(r,n):forbid(sc[j0]-sc[j],f'C_{j}_{j0}')
    for i in range(p):
        for i0 in range(p,n):
            for j in range(r):
                for j0 in range(r,n):
                    expr=rb[i0]-rb[i]+sc[j0]-sc[j]+A[i0][j0]+A[i][j]-A[i0][j]-A[i][j0]
                    forbid(expr,f'BC_{i}_{i0}_{j}_{j0}')
    return model,A,{'n':n,'t':t,'d':d,'sign':sign,'row':label,'p':p,'r':r,'hstar':target,'h':h,'lex':lex,'profiles':profiles}

def solve_case(n,t,d,sign,seconds=30,workers=4,lex=True,profiles=False):
    model,A,record=build(n,t,d,sign,lex,profiles)
    error=model.validate()
    assert not error,error
    solver=cp_model.CpSolver()
    solver.parameters.max_time_in_seconds=seconds
    solver.parameters.num_search_workers=workers
    solver.parameters.random_seed=2027010101
    start=time.time();status=solver.solve(model)
    record.update({'status':solver.status_name(status),'seconds':time.time()-start,
                   'branches':solver.num_branches,'conflicts':solver.num_conflicts,
                   'response':solver.response_stats(),'solver':'OR-Tools CP-SAT',
                   'meaning':'UNSAT' if status==cp_model.INFEASIBLE else 'SAT' if status in (cp_model.OPTIMAL,cp_model.FEASIBLE) else 'UNKNOWN'})
    if status in (cp_model.OPTIMAL,cp_model.FEASIBLE):
        record['rows']=[sum(solver.value(A[i][j])<<j for j in range(n)) for i in range(n)]
        record['matrix']=[[solver.value(A[i][j]) for j in range(n)] for i in range(n)]
    return record

def main():
    parser=argparse.ArgumentParser()
    parser.add_argument('--seconds',type=float,default=30)
    parser.add_argument('--distance',type=int,default=1)
    parser.add_argument('--output',default='cp_results_d1.json')
    parser.add_argument('--workers',type=int,default=4)
    parser.add_argument('--no-lex',action='store_true')
    parser.add_argument('--retry',action='store_true')
    parser.add_argument('--profiles',action='store_true')
    args=parser.parse_args()
    records=[]
    requested=[(n,t,sign) for n,t in CASES for sign in (1,-1)]
    if args.retry:
        previous=json.loads((ROOT/'cp_results_d1.json').read_text(encoding='utf-8'))['records']
        requested=[(x['n'],x['t'],x['sign']) for x in previous if x['meaning']=='UNKNOWN']
    for n,t,sign in requested:
        record=solve_case(n,t,args.distance,sign,args.seconds,args.workers,not args.no_lex,args.profiles)
        records.append(record)
        print(json.dumps({key:value for key,value in record.items() if key not in ('response','matrix','rows')}),flush=True)
        (ROOT/args.output).write_text(json.dumps({'ortools_version':__import__('ortools').__version__,'records':records},indent=2),encoding='utf-8')

if __name__=='__main__':main()
