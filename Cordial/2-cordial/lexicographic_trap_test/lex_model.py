"""CP-SAT local traps with symmetric energy; true lex order includes overshoots."""
from pathlib import Path
import argparse
import json
import sys
import time
from ortools.sat.python import cp_model

ROOT=Path(__file__).resolve().parent
sys.path.insert(0,str(ROOT.parent/'no_local_trap_attack'))
from exact_model import build

CASES=[(14,6),(12,6),(14,5),(15,6),(16,6)]

def build_lex(n,t,sign,full=True,simultaneous=True,lazy=False):
    model,A,record=build(n,t,1,sign,True,True)
    p,r=record['p'],record['r']
    rb=[sum(A[i][:r]) for i in range(n)]
    sc=[sum(A[i][j] for i in range(p)) for j in range(n)]
    rbv=[];scv=[]
    for i in range(n):
        value=model.new_int_var(0,t,f'rr_{i}');model.add(value==rb[i]);rbv.append(value)
    for j in range(n):
        value=model.new_int_var(0,t,f'ss_{j}');model.add(value==sc[j]);scv.append(value)
    weightedR=[];weightedC=[]
    for j in range(n):
        terms=[]
        for i in range(n):
            value=model.new_int_var(0,t,f'ra_{i}_{j}')
            model.add_multiplication_equality(value,[rbv[i],A[i][j]])
            terms.append(value)
        weightedR.append(sum(terms))
    for i in range(n):
        terms=[]
        for j in range(n):
            value=model.new_int_var(0,t,f'sa_{i}_{j}')
            model.add_multiplication_equality(value,[scv[j],A[i][j]])
            terms.append(value)
        weightedC.append(sum(terms))
    squaresR=[];squaresC=[]
    for i in range(n):
        value=model.new_int_var(0,t*t,f'r_square_{i}')
        model.add_multiplication_equality(value,[rbv[i],rbv[i]]);squaresR.append(value)
    for j in range(n):
        value=model.new_int_var(0,t*t,f's_square_{j}')
        model.add_multiplication_equality(value,[scv[j],scv[j]]);squaresC.append(value)
    # Redundant double-counting identities expose energy propagation to the solver.
    model.add(sum(weightedR)==r*t*t)
    model.add(sum(weightedC)==p*t*t)
    model.add(sum(weightedR[:r])==sum(squaresR))
    model.add(sum(weightedC[:p])==sum(squaresC))
    if p==r:
        # Transposition exchanges the two energies and preserves the entire neighborhood.
        model.add(sum(squaresR)<=sum(squaresC))
    for j in range(n):
        model.add(weightedR[j]>=t if j<r else weightedR[j]>=0)
        model.add(weightedR[j]<=t*t if j<r else weightedR[j]<=t*(t-1))
    for i in range(n):
        model.add(weightedC[i]>=t if i<p else weightedC[i]>=0)
        model.add(weightedC[i]<=t*t if i<p else weightedC[i]<=t*(t-1))
    changesR={};changesC={}
    overlapsR=[];overlapsC=[]
    for j in range(r):
        for j0 in range(r,n):
            products=[]
            for i in range(n):
                value=model.new_bool_var(f'cc_{i}_{j}_{j0}')
                model.add_multiplication_equality(value,[A[i][j],A[i][j0]])
                products.append(value)
            overlapsR.extend(products)
            changesR[j,j0]=2*(weightedR[j0]-weightedR[j]+t-sum(products))
    for i in range(p):
        for i0 in range(p,n):
            products=[]
            for j in range(n):
                value=model.new_bool_var(f'bb_{i}_{i0}_{j}')
                model.add_multiplication_equality(value,[A[i][j],A[i0][j]])
                products.append(value)
            overlapsC.extend(products)
            changesC[i,i0]=2*(weightedC[i0]-weightedC[i]+t-sum(products))
    model.add(sum(overlapsR)==r*t*t-sum(squaresR))
    model.add(sum(overlapsC)==p*t*t-sum(squaresC))
    def enforce(expression,energy,name):
        for delta in ((0,2*sign) if full else (0,)):
            equal=model.new_bool_var(name+'_'+str(delta))
            model.add(expression==delta).only_enforce_if(equal)
            model.add(expression!=delta).only_enforce_if(equal.Not())
            model.add(energy>=0).only_enforce_if(equal)
    for (i,i0),energy in changesC.items():enforce(rbv[i0]-rbv[i],energy,f'Bneutral_{i}_{i0}')
    for (j,j0),energy in changesR.items():enforce(scv[j0]-scv[j],energy,f'Cneutral_{j}_{j0}')
    def add_simultaneous(i,i0,j,j0):
        delta=rbv[i0]-rbv[i]+scv[j0]-scv[j]+A[i0][j0]+A[i][j]-A[i0][j]-A[i][j0]
        enforce(delta,changesC[i,i0]+changesR[j,j0],f'BCneutral_{i}_{i0}_{j}_{j0}')
    if simultaneous:
        for i,i0 in changesC:
            for j,j0 in changesR:add_simultaneous(i,i0,j,j0)
    record.update({'full_equal_distance':full,'simultaneous_energy':simultaneous})
    return (model,A,record,add_simultaneous) if lazy else (model,A,record)

def solve(n,t,sign,seconds=45,full=True,simultaneous=True):
    model,A,record=build_lex(n,t,sign,full,simultaneous)
    assert not model.validate(),model.validate()
    solver=cp_model.CpSolver()
    solver.parameters.max_time_in_seconds=seconds
    solver.parameters.num_search_workers=4
    solver.parameters.random_seed=2027010201
    start=time.time();status=solver.solve(model)
    record.update({'status':solver.status_name(status),'seconds':time.time()-start,
                   'meaning':'UNSAT' if status==cp_model.INFEASIBLE else 'SAT' if status in (cp_model.OPTIMAL,cp_model.FEASIBLE) else 'UNKNOWN',
                   'response':solver.response_stats()})
    if record['meaning']=='SAT':
        record['rows']=[sum(solver.value(A[i][j])<<j for j in range(n)) for i in range(n)]
    return record

def main():
    parser=argparse.ArgumentParser()
    parser.add_argument('--seconds',type=float,default=45)
    parser.add_argument('--weak',action='store_true')
    parser.add_argument('--singles-only',action='store_true')
    parser.add_argument('--output',default='lex_results.json')
    parser.add_argument('--n',type=int)
    parser.add_argument('--t',type=int)
    parser.add_argument('--sign',type=int,choices=(1,-1))
    args=parser.parse_args()
    records=[]
    requested=CASES if args.n is None else [(args.n,args.t)]
    for n,t in requested:
        for sign in ((1,-1) if args.sign is None else (args.sign,)):
            item=solve(n,t,sign,args.seconds,not args.weak,not args.singles_only)
            records.append(item)
            print(json.dumps({key:value for key,value in item.items() if key!='response'}),flush=True)
            (ROOT/args.output).write_text(json.dumps({'ortools_version':__import__('ortools').__version__,'records':records},indent=2),encoding='utf-8')

if __name__=='__main__':main()
