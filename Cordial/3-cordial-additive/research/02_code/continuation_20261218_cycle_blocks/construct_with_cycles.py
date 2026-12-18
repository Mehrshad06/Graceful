import argparse,json,sys
from pathlib import Path
from cycle_blocks import construct as cycles
sys.path.insert(0,str(Path(__file__).resolve().parent.parent/'continuation_20261216_twisted_blocks'))
from construct_with_blocks import construct as previous

def construct(inp,m,k,core_budget=2000000,exact_budget=0):
    if'adjacency'in inp:
        out=cycles(inp,m,k)
        if out['status']=='YES':return out
    return previous(inp,m,k,core_budget,exact_budget)

if __name__=='__main__':
    p=argparse.ArgumentParser(__doc__);p.add_argument('input');p.add_argument('m',type=int);p.add_argument('k',type=int);p.add_argument('output');p.add_argument('--core-budget',type=int,default=2000000);p.add_argument('--exact-budget',type=int,default=0);p.add_argument('--unlimited',action='store_true');a=p.parse_args()
    if min(a.core_budget,a.exact_budget)<0:p.error('nonnegative budgets required')
    inp=json.loads(Path(a.input).read_text(encoding='utf-8-sig'))
    if'adjacency'not in inp and'rows'in inp:inp['adjacency']=[[j for j,x in enumerate(row)if x=='1']for row in inp['rows']]
    Path(a.output).write_text(json.dumps(construct(inp,a.m,a.k,a.core_budget,None if a.unlimited else a.exact_budget),indent=2))
