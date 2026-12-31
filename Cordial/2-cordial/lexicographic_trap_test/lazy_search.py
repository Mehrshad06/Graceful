"""Valid neutral-energy cuts added after exact candidate checking."""
from pathlib import Path
import argparse
import json
import time
from ortools.sat.python import cp_model
from lex_model import build_lex
from check_witnesses import verify

ROOT=Path(__file__).resolve().parent

def main():
    parser=argparse.ArgumentParser()
    parser.add_argument('--n',type=int,default=14)
    parser.add_argument('--t',type=int,default=6)
    parser.add_argument('--sign',type=int,default=1)
    parser.add_argument('--seconds',type=float,default=180)
    parser.add_argument('--output',default='lazy_results.json')
    args=parser.parse_args()
    model,A,record,add=build_lex(args.n,args.t,args.sign,True,False,True)
    cuts=set();history=[];start=time.time();result='UNKNOWN'
    while time.time()-start<args.seconds:
        solver=cp_model.CpSolver()
        solver.parameters.max_time_in_seconds=min(30,args.seconds-(time.time()-start))
        solver.parameters.num_search_workers=4
        solver.parameters.random_seed=2027010202
        status=solver.solve(model)
        history.append({'status':solver.status_name(status),'seconds':solver.wall_time,'cuts':len(cuts)})
        if status==cp_model.INFEASIBLE:result='UNSAT';break
        if status not in (cp_model.OPTIMAL,cp_model.FEASIBLE):continue
        rows=[sum(solver.value(A[i][j])<<j for j in range(args.n)) for i in range(args.n)]
        candidate={**record,'rows':rows}
        checked=verify(candidate,False)
        if not checked['lex_improvements']:
            result='SAT';record['rows']=rows;break
        added=0
        for improvement in checked['lex_improvements']:
            move=improvement['move']
            assert move[0]=='BC',move
            key=tuple(move[1:])
            if key not in cuts:add(*key);cuts.add(key);added+=1
        assert added
        print('cuts',len(cuts),'iteration',len(history),flush=True)
    record.update({'meaning':result,'lazy_cuts':len(cuts),'seconds':time.time()-start,'history':history})
    (ROOT/args.output).write_text(json.dumps({'records':[record]},indent=2),encoding='utf-8')
    print(json.dumps({key:value for key,value in record.items() if key not in ('history','rows')}),flush=True)

if __name__=='__main__':main()
