import argparse,itertools,json,sys
from pathlib import Path
from cycle_blocks import construct,analyze
sys.path.insert(0,str(Path(__file__).resolve().parent.parent/'continuation_20261216_twisted_blocks'))
from make_examples import build,complement
from verify_all_outer import check

def examples(h=0,seed=2026121801):
    if not isinstance(h,int)or h<0:raise ValueError('nonnegative extension parameter')
    cells=[(0,1),(0,2),(1,0),(1,2),(2,0),(2,1)]
    def extend(base,extra):
        N=3+2*h;D=[[0]*N for _ in range(N)]
        for i,j in itertools.product(range(3),repeat=2):D[i][j]=base[i][j]
        for a in range(h):
            for i,j in itertools.product(range(2),repeat=2):D[3+2*a+i][3+2*a+j]=extra[i][j]
        return D
    links=[[0],[1]]
    a=build(extend([[1,1,1],[1,1,1],[1,1,2]],[[2,2],[2,2]]),2,links,links,1,cells,seed)
    b=build(extend([[2,1,1],[1,2,1],[1,1,3]],[[3,2],[2,3]]),2,links,links,2,cells,seed+1)
    return[a,b,complement(b),complement(a)]

def degree_family(t,seed=2026121802):
    if t<3:raise ValueError('t>=3')
    cells=[(0,1),(0,2),(1,0),(1,2),(2,0),(2,1)]
    return build([[1]*t for _ in range(t)],0,[],[],0,cells,seed)

def run(h=0):
    W=Path(__file__).parent;rows=[];certs=[]
    for inp in examples(h):
        out=construct(inp,1,1);assert out['status']=='YES';rows.append({'input':inp,'output':out});n=len(inp['adjacency']);t=len(inp['adjacency'][0])
        cert={'status':'ALL_OUTER_CERTIFIED','input':inp,'n':n,'t':t,'seeds':[]}
        for m,k in itertools.product(range(1,4),repeat=2):
            o=construct(inp,m,k);cert['seeds'].append({'m':m,'k':k,'witness':o['witness'],'verification':o['verification'],'method':o['method']})
        check(cert);certs.append(cert)
    stem=f'n{11+6*h}';(W/(stem+'_cycle_examples.json')).write_text(json.dumps(rows,indent=2));(W/('all_outer_'+stem+'_cycle_certificates.json')).write_text(json.dumps(certs,indent=2))
    print(json.dumps({'status':'PASS','n':11+6*h,'degrees':[len(r['input']['adjacency'][0])for r in rows],'independent_base_checks':36}))
if __name__=='__main__':
    p=argparse.ArgumentParser(__doc__);p.add_argument('--extensions',type=int,default=0);run(p.parse_args().extensions)
