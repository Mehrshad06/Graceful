"""All even cycle lengths for uniform-sign cactus triplet-block cores."""
import argparse,json,sys
from pathlib import Path
HERE=Path(__file__).resolve().parent
sys.path.insert(0,str(HERE.parent/'continuation_20261218_cycle_blocks'))
from cycle_blocks import structure,cactus_cycles,validate,verify,canonical,complete

def balanced_cycle_targets(length,gain,residual_color=0):
    """Canonical cycle counts, prescribed alternating sum, any even L>=4."""
    if length<4 or length%2 or gain not in range(3)or residual_color not in range(3):raise ValueError('even L>=4 and colors in F3')
    base4=[[0,1,0,2],[0,0,2,1],[0,0,1,2]]
    if length%6==4:z=base4[gain][:]
    elif length%6==2:z=[(c+1)%3 for c in base4[gain]]+[(c+2)%3 for c in base4[0]]
    else:
        z=[0,0,1,1,2,2]
        if gain:z[1],z[2]=z[2],z[1];z=[gain*c%3 for c in z]
    z+=([0,0,1,1,2,2]*((length-len(z))//6))
    return[(c+residual_color)%3 for c in z]

def analyze(inp):
    info=structure(inp)
    if info['status']!='STRUCTURE_MET':return info
    edges=info['defects'];cycles=cactus_cycles(2*(info['n']//3),edges,info['n']//3)
    def fail(reason):return {'status':'CRITERION_NOT_MET','reason':reason,'not_a_negative_graph':True}
    if cycles is None:return fail('defect graph is not a cactus')
    if info['signed_total']%3:return fail('signed defect total is not divisible by three')
    if any(len({edges[e]['weight']for e in cycle})!=1 for cycle in cycles):return fail('a cycle has mixed signs')
    return{**info,'status':'CRITERION_MET','cycles':cycles}

def choose_phases(info):
    N=info['n']//3;edges=[dict(e)for e in info['defects']];used=set();items=[];cycles=info['cycles']
    for ci,cycle in enumerate(cycles):
        used.update(cycle);r=len(cycle)%3
        if r:items.append({'kind':'cycle','index':ci,'weight':edges[cycle[0]]['weight']*(1 if r==1 else-1)})
    for eid,e in enumerate(edges):
        if eid not in used:items.append({'kind':'bridge','index':eid,'weight':e['weight']})
    positive=[item for item in items if item['weight']==1];negative=[item for item in items if item['weight']==-1];paired=min(len(positive),len(negative))
    for item in positive[:paired]+negative[:paired]:item['color']=0
    for i,item in enumerate(positive[paired:]+negative[paired:]):item['color']=i%3
    if sum(item['weight']for item in items)%3:raise ArithmeticError('residual item identity')
    cycle_color={item['index']:item['color']for item in items if item['kind']=='cycle'}
    for item in items:
        if item['kind']=='bridge':edges[item['index']]['target']=item['color']
    for ci,cycle in enumerate(cycles):
        gain=sum((-1)**i*edges[eid]['a']for i,eid in enumerate(cycle))%3
        z=balanced_cycle_targets(len(cycle),gain,cycle_color.get(ci,0))
        for eid,color in zip(cycle,z):edges[eid]['target']=color
    nbr=[[]for _ in range(2*N)]
    for e in edges:
        u,v=e['i'],N+e['j'];h=(e['target']-e['a'])%3;nbr[u].append((v,h));nbr[v].append((u,h))
    phase=[None]*(2*N)
    for root in range(2*N):
        if phase[root]is not None:continue
        phase[root]=0;stack=[root]
        while stack:
            u=stack.pop()
            for v,h in nbr[u]:
                if phase[v]is None:phase[v]=(h-phase[u])%3;stack.append(v)
                elif(phase[u]+phase[v])%3!=h:raise ArithmeticError('cycle closure')
    return phase,edges,items

def construct(inp,m,k):
    validate(inp['adjacency'],m,k);info=analyze(inp)
    if info['status']!='CRITERION_MET':return{**info,'status':'UNKNOWN'}
    n=info['n'];N=n//3;p=info['partition'];phase,edges,items=choose_phases(info);B=[None]*n;C=B[:]
    for side,labels,offset in[('B',B,0),('C',C,N)]:
        for i,group in enumerate(p[side+'_triples']):
            for x,v in enumerate(group):labels[v]=(x+phase[i+offset])%3
        raw=[c for c,count in enumerate(canonical(n%3))for _ in range(count)]
        for v,c in zip(p[side+'_fixed'],raw):labels[v]=c
    if n%3==2 and info['fixed_degree']==1:
        for y,v in enumerate(p['C_fixed']):C[v]=(-B[p['B_fixed'][next(x for x in range(2)if info['fixed_matrix'][x][y])]])%3
    E=[0]*3
    for b,row in enumerate(inp['adjacency']):
        for c in row:E[(B[b]+C[c])%3]+=1
    K,r=divmod(n*info['t'],3)
    if E!=[K+r,K,K]:raise ArithmeticError('strong core identity')
    w=complete(n,info['t'],B,C,m,k)
    return{'status':'YES','method':'ARBITRARY_LENGTH_UNIFORM_SIGN_CACTUS','witness':w,'verification':verify(inp['adjacency'],w),'metadata':{'cycle_lengths':[len(cycle)for cycle in info['cycles']],'cycles':info['cycles'],'defects':edges,'residual_items':items,'B_phases':phase[:N],'C_phases':phase[N:],'raw_B':B,'raw_C':C,'raw_core_edges':E,'signed_total':info['signed_total']}}

if __name__=='__main__':
    p=argparse.ArgumentParser(__doc__);p.add_argument('input');p.add_argument('m',type=int);p.add_argument('k',type=int);p.add_argument('output');a=p.parse_args();inp=json.loads(Path(a.input).read_text(encoding='utf-8-sig'));Path(a.output).write_text(json.dumps(construct(inp,a.m,a.k),indent=2))
