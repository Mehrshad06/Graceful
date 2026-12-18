"""One entry point: prior proofs, finite criterion, unrestricted outer theorem,
then optionally complete finite enumeration. YES labels always verified.
"""
import argparse,json
from pathlib import Path
from certify_all_outer import criterion,prior
from universal_outer import construct as unrestricted
from finish_core import complete
from exact_ala import validate,verify,decide

def construct(inp,m,k,core_budget=2000000,exact_budget=0):
    adj=inp['adjacency'];n,t=validate(adj,m,k);out=prior(inp,m,k)
    if out['status']=='YES':return out
    out=unrestricted(adj,m,k)
    if out['status']=='YES':return out
    core=criterion(adj,core_budget)
    if core['status']=='YES':
        w=complete(n,t,core['B'],core['C'],m,k);return {'status':'YES','method':'FINITE_CORE_CERTIFICATE','witness':w,'verification':verify(adj,w),'core_search':core}
    if exact_budget is None or exact_budget>0:return decide(adj,m,k,exact_budget)
    return {'status':'UNKNOWN','reason':'sufficient constructions not found within their domains/budgets; full exact enumeration not requested','core_search':core,'not_a_negative_graph':True}

if __name__=='__main__':
    p=argparse.ArgumentParser(__doc__);p.add_argument('input');p.add_argument('m',type=int);p.add_argument('k',type=int);p.add_argument('output');p.add_argument('--core-budget',type=int,default=2000000);p.add_argument('--exact-budget',type=int,default=0);p.add_argument('--unlimited',action='store_true');a=p.parse_args()
    if a.core_budget<0 or a.exact_budget<0:p.error('nonnegative budgets required')
    inp=json.loads(Path(a.input).read_text(encoding='utf-8-sig'))
    if'adjacency'not in inp:inp['adjacency']=[[j for j,x in enumerate(row)if x=='1']for row in inp['rows']]
    Path(a.output).write_text(json.dumps(construct(inp,a.m,a.k,a.core_budget,None if a.unlimited else a.exact_budget),indent=2),encoding='utf8')
