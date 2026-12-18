"""Complete internal-order criterion recognition with optional finite budget."""
import argparse,copy,json
from pathlib import Path
from arbitrary_cycles import structure,analyze,construct as direct

def construct(inp,m,k,budget=64):
    if budget is not None and(not isinstance(budget,int)or budget<0):raise ValueError('nonnegative orientation budget')
    info=structure(inp)
    if info['status']!='STRUCTURE_MET':return{'status':'UNKNOWN','reason':'internal reorderings cannot change the failed block/all-or-none conditions','not_a_negative_graph':True,'structure':info}
    N=info['n']//3;bits=max(0,2*N-1);total=1<<bits;limit=total if budget is None else min(total,budget)
    for index in range(limit):
        mask=index<<1;candidate={**inp,**copy.deepcopy(info['partition'])}
        for side,offset in[('B',0),('C',N)]:
            for i,g in enumerate(candidate[side+'_triples']):
                if mask>>(i+offset)&1:g[1],g[2]=g[2],g[1]
        result=direct(candidate,m,k)
        if result['status']=='YES':
            return{**result,'method':'INTERNAL_ORIENTATION_CACTUS','orientation':{'tested':index+1,'reversed_triples_mask':mask,'partition':{key:candidate[key]for key in info['partition']},'scope':'all internal orders modulo global reversal; fixed triple sets'}}
    return{'status':'UNKNOWN','reason':'all internal orientations exhausted without this sufficient criterion'if limit==total else'orientation budget exhausted','orientations_tested':limit,'all_orientations_exhausted':limit==total,'not_a_negative_graph':True}

if __name__=='__main__':
    p=argparse.ArgumentParser(__doc__);p.add_argument('input');p.add_argument('m',type=int);p.add_argument('k',type=int);p.add_argument('output');p.add_argument('--budget',type=int,default=64);p.add_argument('--unlimited-orientations',action='store_true');a=p.parse_args()
    inp=json.loads(Path(a.input).read_text(encoding='utf-8-sig'));Path(a.output).write_text(json.dumps(construct(inp,a.m,a.k,None if a.unlimited_orientations else a.budget),indent=2))
