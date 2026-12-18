"""Proved signed-forest triplet-block criterion; not a theorem for every core."""
from pathlib import Path
import argparse,json,sys
HERE=Path(__file__).resolve().parent
sys.path.insert(0,str(HERE.parent/'continuation_20261216_unrestricted_outer'))
from exact_ala import validate,verify
from core_completion import canonical
from finish_core import complete

def partition(inp,n):
    r=n%3;N=n//3
    out={}
    for side in ['B','C']:
        groups=inp.get(side+'_triples',[list(range(3*i,3*i+3))for i in range(N)])
        fixed=inp.get(side+'_fixed',list(range(3*N,n)))
        flat=[v for g in groups for v in g]+fixed
        if len(groups)!=N or any(len(g)!=3 for g in groups)or len(fixed)!=r or sorted(flat)!=list(range(n)):raise ValueError('partition must cover each side by triples and n mod 3 fixed vertices')
        out[side+'_triples']=groups;out[side+'_fixed']=fixed
    return out

def analyze(inp):
    adj=inp['adjacency'];n,t=validate(adj,1,1);p=partition(inp,n);N=n//3;r=n%3;A=[set(row)for row in adj];bad=[];baseline=0;blocks=[]
    def fail(reason):return {'status':'CRITERION_NOT_MET','reason':reason,'not_a_negative_graph':True}
    for i,B in enumerate(p['B_triples']):
        for j,C in enumerate(p['C_triples']):
            M=[[int(c in A[b])for c in C]for b in B];d=sum(M[0])
            if [sum(row)for row in M]!=[d]*3 or[sum(M[x][y]for x in range(3))for y in range(3)]!=[d]*3:return fail('a triple block is not biregular')
            if d in [0,3]:baseline+=d;blocks.append({'i':i,'j':j,'d':d});continue
            perm=[next(y for y in range(3)if M[x][y]==int(d==1))for x in range(3)]
            a=perm[0];sigma=(perm[1]-a)%3
            if any(perm[x]!=(sigma*x+a)%3 for x in range(3)):raise ArithmeticError('permutation must be affine over F3')
            blocks.append({'i':i,'j':j,'d':d,'sigma':sigma,'a':a})
            if sigma==1:baseline+=d
            else:
                weight=1 if d==1 else-1;baseline+=0 if d==1 else 3
                bad.append({'i':i,'j':j,'a':a,'weight':weight})
    for B in p['B_triples']:
        for c in p['C_fixed']:
            if len({c in A[b]for b in B})!=1:return fail('triple-to-fixed adjacency must be all or none')
    for b in p['B_fixed']:
        for C in p['C_triples']:
            if len({c in A[b]for c in C})!=1:return fail('fixed-to-triple adjacency must be all or none')
    F=[[int(c in A[b])for c in p['C_fixed']]for b in p['B_fixed']]
    tau=sum(F[0])if r else 0
    if any(sum(row)!=tau for row in F)or any(sum(F[x][y]for x in range(r))!=tau for y in range(r)):return fail('fixed block is not regular')
    if r and t%3!=tau%3:raise ArithmeticError('regular degree residue')
    parent=list(range(2*N))
    def root(x):
        while parent[x]!=x:parent[x]=parent[parent[x]];x=parent[x]
        return x
    for e in bad:
        a,b=root(e['i']),root(N+e['j'])
        if a==b:return fail('the defect graph has a cycle')
        parent[a]=b
    W=sum(e['weight']for e in bad)
    if W%3:return fail('signed defect total is not divisible by three')
    return {'status':'CRITERION_MET','n':n,'t':t,'partition':p,'blocks':blocks,'defects':bad,'signed_total':W,'fixed_degree':tau,'fixed_matrix':F,'block_baseline':baseline}

def core_labels(info):
    n=info['n'];N=n//3;p=info['partition'];bad=[dict(e)for e in info['defects']]
    positive=[e for e in bad if e['weight']==1];negative=[e for e in bad if e['weight']==-1];paired=min(len(positive),len(negative))
    for e in positive[:paired]+negative[:paired]:e['target']=0
    extra=positive[paired:]+negative[paired:]
    for i,e in enumerate(extra):e['target']=i%3
    nbr=[[]for _ in range(2*N)]
    for e in bad:
        b,c=e['i'],N+e['j'];h=(e['target']-e['a'])%3;nbr[b].append((c,h));nbr[c].append((b,h))
    phase=[None]*(2*N)
    for start in range(2*N):
        if phase[start]is not None:continue
        phase[start]=0;stack=[start]
        while stack:
            u=stack.pop()
            for v,h in nbr[u]:
                if phase[v]is None:phase[v]=(h-phase[u])%3;stack.append(v)
                elif (phase[u]+phase[v])%3!=h:raise ArithmeticError('forest phase equation')
    B=[None]*n;C=B[:]
    for groups,labels,ph in [(p['B_triples'],B,phase[:N]),(p['C_triples'],C,phase[N:])]:
        for group,s in zip(groups,ph):
            for x,v in enumerate(group):labels[v]=(x+s)%3
    r=n%3;fixed=list(canonical(r))
    raw=[color for color in range(3)for _ in range(fixed[color])]
    for v,color in zip(p['B_fixed'],raw):B[v]=color
    if r==2 and info['fixed_degree']==1:
        for y,v in enumerate(p['C_fixed']):
            x=next(x for x in range(r)if info['fixed_matrix'][x][y]);C[v]=(-B[p['B_fixed'][x]])%3
    else:
        for v,color in zip(p['C_fixed'],raw):C[v]=color
    return B,C,{'B_phases':phase[:N],'C_phases':phase[N:],'defects':bad}

def construct(inp,m,k):
    validate(inp['adjacency'],m,k);info=analyze(inp)
    if info['status']!='CRITERION_MET':return {'status':'UNKNOWN',**{k:v for k,v in info.items()if k!='status'}}
    B,C,details=core_labels(info);n,t=info['n'],info['t'];E=[0]*3
    for i,row in enumerate(inp['adjacency']):
        for j in row:E[(B[i]+C[j])%3]+=1
    K,r=divmod(n*t,3)
    if E!=[K+r,K,K]or tuple(B.count(c)for c in range(3))!=canonical(n)or tuple(C.count(c)for c in range(3))!=canonical(n):raise ArithmeticError('proved core identities failed')
    w=complete(n,t,B,C,m,k)
    return {'status':'YES','method':'SIGNED_FOREST_TRIPLET_BLOCKS','witness':w,'verification':verify(inp['adjacency'],w),'metadata':{**details,'signed_total':info['signed_total'],'fixed_degree':info['fixed_degree'],'raw_B':B,'raw_C':C,'raw_core_edges':E,'outer_shift_B':(w['B'][0]-B[0])%3,'outer_shift_C':(w['C'][0]-C[0])%3}}

if __name__=='__main__':
    p=argparse.ArgumentParser(__doc__);p.add_argument('input');p.add_argument('m',type=int);p.add_argument('k',type=int);p.add_argument('output');a=p.parse_args();inp=json.loads(Path(a.input).read_text(encoding='utf-8-sig'))
    Path(a.output).write_text(json.dumps(construct(inp,a.m,a.k),indent=2))
