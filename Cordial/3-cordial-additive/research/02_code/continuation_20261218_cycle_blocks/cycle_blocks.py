"""Cactus-cycle extension of the proved regular triplet-block criterion."""
import argparse,json,sys
from pathlib import Path
HERE=Path(__file__).resolve().parent
sys.path.insert(0,str(HERE.parent/'continuation_20261216_twisted_blocks'))
from twisted_blocks import partition
from exact_ala import validate,verify
from core_completion import canonical
from finish_core import complete

def structure(inp):
    adj=inp['adjacency'];n,t=validate(adj,1,1);p=partition(inp,n);N=n//3;r=n%3;A=[set(row)for row in adj];bad=[]
    def fail(reason):return {'status':'CRITERION_NOT_MET','reason':reason,'not_a_negative_graph':True}
    for i,B in enumerate(p['B_triples']):
        for j,C in enumerate(p['C_triples']):
            M=[[int(c in A[b])for c in C]for b in B];d=sum(M[0])
            if[sum(row)for row in M]!=[d]*3 or[sum(M[x][y]for x in range(3))for y in range(3)]!=[d]*3:return fail('a triple block is not biregular')
            if d in[1,2]:
                perm=[next(y for y in range(3)if M[x][y]==int(d==1))for x in range(3)]
                if(perm[1]-perm[0])%3==2:bad.append({'i':i,'j':j,'a':perm[0],'weight':1 if d==1 else-1})
    for B in p['B_triples']:
        for c in p['C_fixed']:
            if len({c in A[b]for b in B})!=1:return fail('triple-to-fixed adjacency is not all-or-none')
    for b in p['B_fixed']:
        for C in p['C_triples']:
            if len({c in A[b]for c in C})!=1:return fail('fixed-to-triple adjacency is not all-or-none')
    F=[[int(c in A[b])for c in p['C_fixed']]for b in p['B_fixed']];tau=sum(F[0])if r else 0
    if any(sum(row)!=tau for row in F)or any(sum(F[x][y]for x in range(r))!=tau for y in range(r)):return fail('fixed block not regular')
    return {'status':'STRUCTURE_MET','n':n,'t':t,'partition':p,'defects':bad,'fixed_degree':tau,'fixed_matrix':F,'signed_total':sum(e['weight']for e in bad)}

def cactus_cycles(vertex_count,edges,N):
    """Iterative DFS. Edge-disjoint fundamental cycles characterize a cactus."""
    nbr=[[]for _ in range(vertex_count)]
    for eid,e in enumerate(edges):
        a,b=e['i'],N+e['j'];nbr[a].append((b,eid));nbr[b].append((a,eid))
    depth=[-1]*vertex_count;parent=[None]*vertex_count;parent_edge=[None]*vertex_count;cycles=[];used=set()
    for root in range(vertex_count):
        if depth[root]>=0:continue
        depth[root]=0;stack=[(root,iter(nbr[root]))]
        while stack:
            u,it=stack[-1]
            try:v,eid=next(it)
            except StopIteration:stack.pop();continue
            if eid==parent_edge[u]:continue
            if depth[v]<0:depth[v]=depth[u]+1;parent[v]=u;parent_edge[v]=eid;stack.append((v,iter(nbr[v])))
            elif depth[v]<depth[u]:
                cycle=[eid];x=u
                while x!=v:cycle.append(parent_edge[x]);x=parent[x]
                if used.intersection(cycle):return None
                used.update(cycle);cycles.append(cycle)
    return cycles

def cycle_targets(edges,cycle):
    L=len(cycle)
    if L%6 or len({edges[e]['weight']for e in cycle})!=1:raise ValueError('cycle must have length divisible by six and one weight sign')
    # Opposite parity positions 1 and 2 have colors 0 and 1.
    z=[(i//2)%3 for i in range(L)]
    desired=sum((-1)**i*edges[e]['a']for i,e in enumerate(cycle))%3
    if desired:
        z[1],z[2]=z[2],z[1]
        actual=sum((-1)**i*c for i,c in enumerate(z))%3
        factor=desired*pow(actual,-1,3)%3;z=[factor*c%3 for c in z]
    assert sum((-1)**i*(c-edges[e]['a'])for i,(e,c)in enumerate(zip(cycle,z)))%3==0
    assert[z.count(i)for i in range(3)]==[L//3]*3
    return z

def analyze(inp):
    info=structure(inp)
    if info['status']!='STRUCTURE_MET':return info
    N=info['n']//3;edges=info['defects'];cycles=cactus_cycles(2*N,edges,N)
    def fail(reason):return {'status':'CRITERION_NOT_MET','reason':reason,'not_a_negative_graph':True}
    if cycles is None:return fail('defect graph is not a cactus')
    if info['signed_total']%3:return fail('signed defect total not divisible by three')
    for cycle in cycles:
        if len(cycle)%6:return fail('a cycle length is not divisible by six')
        if len({edges[e]['weight']for e in cycle})!=1:return fail('a cycle has mixed weight signs')
    return {**info,'status':'CRITERION_MET','cycles':cycles}

def choose_phases(info):
    N=info['n']//3;edges=[dict(e)for e in info['defects']];used=set()
    for cycle in info['cycles']:
        for eid,z in zip(cycle,cycle_targets(edges,cycle)):edges[eid]['target']=z;used.add(eid)
    rest=[e for i,e in enumerate(edges)if i not in used];positive=[e for e in rest if e['weight']==1];negative=[e for e in rest if e['weight']==-1];paired=min(len(positive),len(negative))
    for e in positive[:paired]+negative[:paired]:e['target']=0
    for i,e in enumerate(positive[paired:]+negative[paired:]):e['target']=i%3
    nbr=[[]for _ in range(2*N)]
    for e in edges:
        a,b=e['i'],N+e['j'];h=(e['target']-e['a'])%3;nbr[a].append((b,h));nbr[b].append((a,h))
    phase=[None]*(2*N)
    for root in range(2*N):
        if phase[root]is not None:continue
        phase[root]=0;stack=[root]
        while stack:
            u=stack.pop()
            for v,h in nbr[u]:
                if phase[v]is None:phase[v]=(h-phase[u])%3;stack.append(v)
                elif(phase[u]+phase[v])%3!=h:raise ArithmeticError('cycle compatibility failed')
    return phase,edges

def construct(inp,m,k):
    validate(inp['adjacency'],m,k);info=analyze(inp)
    if info['status']!='CRITERION_MET':return {**info,'status':'UNKNOWN'}
    n=info['n'];N=n//3;p=info['partition'];phase,edges=choose_phases(info);B=[None]*n;C=B[:]
    for side,labels,shift in [('B',B,0),('C',C,N)]:
        for i,group in enumerate(p[side+'_triples']):
            for x,v in enumerate(group):labels[v]=(x+phase[i+shift])%3
        raw=[c for c,count in enumerate(canonical(n%3))for _ in range(count)]
        for v,c in zip(p[side+'_fixed'],raw):labels[v]=c
    if n%3==2 and info['fixed_degree']==1:
        for y,v in enumerate(p['C_fixed']):C[v]=(-B[p['B_fixed'][next(x for x in range(2)if info['fixed_matrix'][x][y])]])%3
    E=[0]*3
    for b,row in enumerate(inp['adjacency']):
        for c in row:E[(B[b]+C[c])%3]+=1
    K,r=divmod(n*info['t'],3)
    if E!=[K+r,K,K]:raise ArithmeticError('core identity')
    w=complete(n,info['t'],B,C,m,k)
    return {'status':'YES','method':'CACTUS_CYCLE_TRIPLET_BLOCKS','witness':w,'verification':verify(inp['adjacency'],w),'metadata':{'cycles':info['cycles'],'defects':edges,'B_phases':phase[:N],'C_phases':phase[N:],'raw_B':B,'raw_C':C,'raw_core_edges':E,'signed_total':info['signed_total'],'outer_shift_B':(w['B'][0]-B[0])%3,'outer_shift_C':(w['C'][0]-C[0])%3}}

if __name__=='__main__':
    p=argparse.ArgumentParser(__doc__);p.add_argument('input');p.add_argument('m',type=int);p.add_argument('k',type=int);p.add_argument('output');a=p.parse_args();inp=json.loads(Path(a.input).read_text(encoding='utf-8-sig'));Path(a.output).write_text(json.dumps(construct(inp,a.m,a.k),indent=2))
