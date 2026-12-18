"""Reproducible regular block inputs. The proof checks the actual matrix."""
import argparse,itertools,json,random
from pathlib import Path
from twisted_blocks import analyze,construct,validate
from verify_all_outer import check

def build(D,r,linksB,linksC,tau,defects,seed=0):
    rng=random.Random(seed);N=len(D);n=3*N+r;adj=[set()for _ in range(n)];defects=set(defects)
    for i,j in itertools.product(range(N),repeat=2):
        d=D[i][j];a=rng.randrange(3);sigma=2 if(i,j)in defects else 1
        for x,y in itertools.product(range(3),repeat=2):
            perm=y==(sigma*x+a)%3
            if d==3 or d==1 and perm or d==2 and not perm:adj[3*i+x].add(3*j+y)
    for f,groups in enumerate(linksB):
        for i in groups:
            for x in range(3):adj[3*i+x].add(3*N+f)
    for f,groups in enumerate(linksC):
        for j in groups:
            for x in range(3):adj[3*N+f].add(3*j+x)
    for x,y in itertools.product(range(r),repeat=2):
        if tau==r or tau==1 and x==y:adj[3*N+x].add(3*N+y)
    return {'adjacency':[sorted(row)for row in adj],'B_triples':[list(range(3*i,3*i+3))for i in range(N)],'C_triples':[list(range(3*i,3*i+3))for i in range(N)],'B_fixed':list(range(3*N,n)),'C_fixed':list(range(3*N,n))}

def complement(inp):
    n=len(inp['adjacency']);return {**inp,'adjacency':[[j for j in range(n)if j not in set(row)]for row in inp['adjacency']]}

def examples(seed=2026121604,extensions=0):
    if not isinstance(extensions,int)or extensions<0:raise ValueError('nonnegative extension count')
    links=[[0],[1]]
    def extend(base,extra):
        N=3+2*extensions;D=[[0]*N for _ in range(N)]
        for i,j in itertools.product(range(3),repeat=2):D[i][j]=base[i][j]
        for h in range(extensions):
            for i,j in itertools.product(range(2),repeat=2):D[3+2*h+i][3+2*h+j]=extra[i][j]
        return D
    first=build(extend([[1,1,1],[1,1,1],[1,1,2]],[[2,2],[2,2]]),2,links,links,1,[(0,0),(0,1),(1,0)],seed)
    second=build(extend([[1,1,2],[1,2,1],[2,1,2]],[[3,2],[2,3]]),2,links,links,2,[(0,0),(0,1),(1,0)],seed+1)
    return [first,second,complement(second),complement(first)]

def select_forest(D,rng):
    N=len(D);positive=[(i,j)for i,j in itertools.product(range(N),repeat=2)if D[i][j]==1];negative=[(i,j)for i,j in itertools.product(range(N),repeat=2)if D[i][j]==2]
    rng.shuffle(positive);rng.shuffle(negative)
    if positive and negative:return[positive[0],negative[0]]
    for cells in [positive,negative]:
        for triple in itertools.combinations(cells,3):
            # A bipartite simple graph with three edges cannot contain a cycle.
            return list(triple)
    return[]

def random_regular(N,t,rng):
    if not 1<=t<=3*N:raise ValueError('degree')
    h,s=divmod(t,3);D=[[3*int((j-i)%N<h)+s*int((j-i)%N==h)for j in range(N)]for i in range(N)]
    for _ in range(20*N*N):
        i,j=rng.sample(range(N),2);a,b=rng.sample(range(N),2)
        if min(D[i][a],D[j][b])>0 and max(D[i][b],D[j][a])<3:D[i][a]-=1;D[j][b]-=1;D[i][b]+=1;D[j][a]+=1
    return build(D,0,[],[],0,select_forest(D,rng),rng.randrange(10**9))

def run(extensions=0):
    W=Path(__file__).parent;out=[];certs=[]
    for inp in examples(extensions=extensions):
        n,t=validate(inp['adjacency'],1,1);assert analyze(inp)['status']=='CRITERION_MET';out.append({'input':inp,'output':construct(inp,1,1)})
        cert={'status':'ALL_OUTER_CERTIFIED','input':inp,'n':n,'t':t,'seeds':[]}
        for m,k in itertools.product(range(1,4),repeat=2):
            result=construct(inp,m,k);cert['seeds'].append({'m':m,'k':k,'witness':result['witness'],'verification':result['verification'],'method':result['method']})
        check(cert);certs.append(cert)
    stem='n11'if not extensions else f'n{11+6*extensions}'
    (W/(stem+'_examples.json')).write_text(json.dumps(out,indent=2));(W/('all_outer_'+stem+'_certificates.json')).write_text(json.dumps(certs,indent=2));print(json.dumps({'status':'PASS','degrees':[len(x['input']['adjacency'][0])for x in out],'independent_certificate_bases':36}))
if __name__=='__main__':
    p=argparse.ArgumentParser(__doc__);p.add_argument('--extensions',type=int,default=0);run(p.parse_args().extensions)
