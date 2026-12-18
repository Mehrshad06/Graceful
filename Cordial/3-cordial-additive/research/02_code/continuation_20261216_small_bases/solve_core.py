"""New closed cyclic/periodic proofs followed by all previous proved methods."""
import argparse,json,sys
from pathlib import Path
from circulant_all_degrees import from_matrix,construct as cyclic
from quartic_family import family,construct as periodic
sys.path.insert(0,str(Path(__file__).resolve().parent.parent/'continuation_20261216_unrestricted_outer'))
from construct_any import construct as previous

def construct(inp,m,k,core_budget=2000000,exact_budget=0):
    if 'offsets'in inp:return cyclic(inp['n'],inp['offsets'],m,k)
    if 'adjacency'not in inp:inp={**inp,'adjacency':[[j for j,x in enumerate(row)if x=='1']for row in inp['rows']]}
    if inp.get('family')=='quartic_periodic_repair':
        expected=family(inp['q'],inp.get('complement',False))
        if [sorted(r)for r in inp['adjacency']]!=expected['adjacency']:raise ValueError('periodic-family metadata does not match the supplied graph')
        return periodic(inp['q'],m,k,inp.get('complement',False))
    S=from_matrix(inp['adjacency'])
    if S is not None:return cyclic(len(inp['adjacency']),S,m,k)
    return previous(inp,m,k,core_budget,exact_budget)

if __name__=='__main__':
    p=argparse.ArgumentParser(__doc__);p.add_argument('input');p.add_argument('m',type=int);p.add_argument('k',type=int);p.add_argument('output');p.add_argument('--core-budget',type=int,default=2000000);p.add_argument('--exact-budget',type=int,default=0);p.add_argument('--unlimited',action='store_true');a=p.parse_args()
    if min(a.core_budget,a.exact_budget)<0:p.error('nonnegative budgets required')
    inp=json.loads(Path(a.input).read_text(encoding='utf-8-sig'));Path(a.output).write_text(json.dumps(construct(inp,a.m,a.k,a.core_budget,None if a.unlimited else a.exact_budget),indent=2))
