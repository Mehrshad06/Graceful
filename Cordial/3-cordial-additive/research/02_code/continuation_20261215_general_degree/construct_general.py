"""Run degree-independent sufficient constructions; UNKNOWN is never NO."""
import argparse,json,sys
from pathlib import Path
from exact_ala import validate
from orbit_lift import construct as orbit
from block_partition import construct as blocks
from general_profiles import construct as profiles

def construct(inp,m,k):
    adj=inp.get('adjacency')
    if adj is None:adj=[[j for j,c in enumerate(row)if c=='1']for row in inp['rows']]
    n,t=validate(adj,m,k);attempts=[]
    if 'permutation_B'in inp and 'permutation_C'in inp:
        out=orbit(adj,inp['permutation_B'],inp['permutation_C'],m,k,inp.get('fixed_witness'))
        if out['status']=='YES':return out
        attempts.append(out)
    if n%3==0:
        q=n//3;p=[(i+q)%n for i in range(n)];sets=[set(r)for r in adj]
        if all({p[c]for c in adj[b]}==sets[p[b]]for b in range(n)):
            return orbit(adj,p,p,m,k)
        for complement in [False,True]:
            out=blocks(adj,m,k,complement)
            if out['status']=='YES':return out
            attempts.append(out)
    if 'B'in inp:
        out=profiles(adj,inp['B'],m,k)
        if out['status']=='YES':return out
        attempts.append(out)
    previous=Path(__file__).resolve().parent.parent/'continuation_20261215_t4_algorithms'
    if (previous/'construct_ala.py').exists():
        sys.path.insert(0,str(previous))
        from construct_ala import construct as previously_proved
        out=previously_proved(adj,m,k)
        if out['status']=='YES':return out
    return {'status':'UNKNOWN','reason':'the supplied input does not meet an implemented sufficient premise','attempts':attempts,'not_a_negative_graph':True}

if __name__=='__main__':
    p=argparse.ArgumentParser(__doc__);p.add_argument('input');p.add_argument('m',type=int);p.add_argument('k',type=int);p.add_argument('output');a=p.parse_args()
    inp=json.loads(Path(a.input).read_text(encoding='utf-8-sig'));result=construct(inp,a.m,a.k)
    Path(a.output).write_text(json.dumps(result,indent=2),encoding='utf8')
