import argparse,itertools,json,sys
from pathlib import Path
from arbitrary_cycles import construct,analyze
sys.path.insert(0,str(Path(__file__).resolve().parent.parent/'continuation_20261218_cycle_blocks'))
from make_cycle_examples import build,complement
from verify_all_outer import check

def examples(h=0,seed=2026121804):
    if not isinstance(h,int)or h<0:raise ValueError('nonnegative extension count')
    def extend(base,extra):
        N=3+2*h;D=[[0]*N for _ in range(N)]
        for i,j in itertools.product(range(3),repeat=2):D[i][j]=base[i][j]
        for a in range(h):
            for i,j in itertools.product(range(2),repeat=2):D[3+2*a+i][3+2*a+j]=extra[i][j]
        return D
    links=[[0],[1]];square=[(0,0),(0,1),(1,0),(1,1)]
    a=build(extend([[1,1,1],[1,1,1],[1,1,2]],[[2,2],[2,2]]),2,links,links,1,square+[(0,2),(2,0)],seed)
    b=build(extend([[1,1,2],[1,1,2],[2,2,1]],[[3,2],[2,3]]),2,links,links,2,square+[(0,2)],seed+1)
    return[a,b,complement(b),complement(a)]

def cycle_family(length,seed=2026121805):
    if length<4 or length%2:raise ValueError('even cycle length >=4')
    q=length//2;N=q+1;cells=[(i,i)for i in range(q)]+[((i+1)%q,i)for i in range(q)]
    extra=(-length)%3
    if extra>=1:cells.append((q,0))
    if extra>=2:cells.append((0,q))
    return build([[1]*N for _ in range(N)],0,[],[],0,cells,seed)

def run(h=0):
    W=Path(__file__).parent;rows=[];certs=[]
    for inp in examples(h):
        n=len(inp['adjacency']);t=len(inp['adjacency'][0]);o=construct(inp,1,1);assert o['status']=='YES';rows.append({'input':inp,'output':o})
        cert={'status':'ALL_OUTER_CERTIFIED','input':inp,'n':n,'t':t,'seeds':[]}
        for m,k in itertools.product(range(1,4),repeat=2):
            out=construct(inp,m,k);cert['seeds'].append({'m':m,'k':k,'witness':out['witness'],'verification':out['verification'],'method':out['method']})
        check(cert);certs.append(cert)
    stem=f'n{11+6*h}';(W/(stem+'_length_examples.json')).write_text(json.dumps(rows,indent=2));(W/('all_outer_'+stem+'_length_certificates.json')).write_text(json.dumps(certs,indent=2));print(json.dumps({'status':'PASS','n':11+6*h,'bases':36}))
if __name__=='__main__':
    p=argparse.ArgumentParser(__doc__);p.add_argument('--extensions',type=int,default=0);run(p.parse_args().extensions)
