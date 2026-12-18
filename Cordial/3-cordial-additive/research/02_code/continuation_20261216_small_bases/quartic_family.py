"""A quartic family: an infinite fixed-B obstruction and a periodic repair.

The obstruction is to prescribed labels, never to the graph itself.
"""
import itertools,json,argparse,sys
from pathlib import Path
HERE=Path(__file__).resolve().parent
sys.path.insert(0,str(HERE.parent/'continuation_20261216_unrestricted_outer'))
from core_completion import canonical
from finish_core import complete
from exact_ala import verify

def family(q,complement=False):
    if not isinstance(q,int)or q<2:raise ValueError('q>=2')
    n=3*q+1;B=[list(range(q+1)),list(range(q+1,2*q+1)),list(range(2*q+1,n))]
    C=[list(range(q-1)),list(range(q-1,2*q)),list(range(2*q,n))];adj=[set()for _ in range(n)]
    for i,b in enumerate(B[0]):
        for group in[1,2]:adj[b].update([C[group][i],C[group][(i+1)%(q+1)]])
    for bg,cg in[(1,2),(2,1)]:
        active=C[0]+C[cg]
        for i,c in enumerate(active):adj[B[bg][i%q]].add(c);adj[B[bg][(i+1)%q]].add(c)
    assert all(len(row)==4 for row in adj)
    bad=[color for color,group in enumerate(B)for _ in group]
    rows=[[j for j in range(n)if j not in row]for row in adj]if complement else[sorted(row)for row in adj]
    return {'family':'quartic_periodic_repair','n':n,'t':n-4 if complement else 4,'q':q,'complement':complement,'adjacency':rows,'B_groups':B,'C_groups':C,'bad_B':None if complement else bad}

def phased(inp,phases):
    B=[None]*inp['n'];C=B[:]
    for groups,labels,offsets in[(inp['B_groups'],B,phases[:3]),(inp['C_groups'],C,phases[3:])]:
        for group,p in zip(groups,offsets):
            for i,v in enumerate(group):labels[v]=(i+p)%3
    return B,C

def counts(xs):return [xs.count(i)for i in range(3)]
def edge_counts(adj,B,C):
    E=[0]*3
    for i,row in enumerate(adj):
        for j in row:E[(B[i]+C[j])%3]+=1
    return E

def find_table():
    out=[]
    for q in[3,4,2]:
        inp=family(q);target=list(canonical(inp['n']));K,r=divmod(4*inp['n'],3);solutions=[]
        for phase in itertools.product(range(3),repeat=6):
            B,C=phased(inp,phase)
            if counts(B)==target and counts(C)==target and edge_counts(inp['adjacency'],B,C)==[K+r,K,K]:solutions.append(phase)
        out.append({'q_mod3':q%3,'base_q':q,'solutions':len(solutions),'phases':list(solutions[0])if solutions else None})
    return out

def construct(q,m,k,complement=False):
    inp=family(q,complement);table=json.loads((HERE/'periodic_phases.json').read_text());row=next(r for r in table if r['q_mod3']==q%3)
    if row['phases']is None:raise ValueError('phase construction not proved')
    B,C=phased(inp,row['phases']);w=complete(inp['n'],inp['t'],B,C,m,k)
    return {'status':'YES','method':'QUARTIC_PERIODIC_REPAIR','witness':w,'verification':verify(inp['adjacency'],w),'metadata':{'q':q,'phases':row['phases'],'complement':complement,'outer_shift_B':(w['B'][0]-B[0])%3,'outer_shift_C':(w['C'][0]-C[0])%3}}

def compose(qs,m,k):
    if not qs:raise ValueError('nonempty component list')
    adj=[];B=[];C=[];count=len(qs);bulk=count-count%3
    phases=[(i%3,i%3)for i in range(bulk)]
    if count%3==1:phases.append((0,0))
    if count%3==2:phases.extend([(1,2),(2,1)])
    table=json.loads((HERE/'periodic_phases.json').read_text())
    for q,(b,c)in zip(qs,phases):
        inp=family(q);row=next(r for r in table if r['q_mod3']==q%3);bb,cc=phased(inp,row['phases']);offset=len(B)
        adj.extend([[j+offset for j in r]for r in inp['adjacency']]);B.extend((x+b)%3 for x in bb);C.extend((x+c)%3 for x in cc)
    n=len(B);w=complete(n,4,B,C,m,k)
    return {'input':{'adjacency':adj,'component_parameters':qs},'output':{'status':'YES','method':'QUARTIC_COMPONENT_COMPOSITION','witness':w,'verification':verify(adj,w)}}

def progression(length,start):
    out=[length//3]*3
    for i in range(length%3):out[(start+2*i)%3]+=1
    return out

def closed_counts(q,phase):
    """Exact core edge formula, no graph construction; holds for every q>=2."""
    u,v,w,a,b,c=phase;E=[0]*3
    def add(length,start):
        x=progression(length,start)
        for i in range(3):E[i]+=x[i]
    for z in[b,c]:add(q+1,u+z);add(q,u+z+1);E[(u+z+q)%3]+=1
    for f,z in[(v,c),(w,b)]:
        add(q-1,f+a);add(q-1,f+a+1);add(q-1,f+z+1);add(q-1,f+z+2)
        for offset in[q-1,0,2*q-1,q]:E[(f+z+offset)%3]+=1
    return E

if __name__=='__main__':
    p=argparse.ArgumentParser(__doc__);p.add_argument('--table',action='store_true');p.add_argument('--q',type=int,default=4);p.add_argument('--m',type=int,default=1);p.add_argument('--k',type=int,default=1);p.add_argument('--complement',action='store_true');p.add_argument('--output');a=p.parse_args()
    if a.table:
        rows=find_table();(HERE/'periodic_phases.json').write_text(json.dumps(rows,indent=2));print(json.dumps(rows))
    elif a.output:Path(a.output).write_text(json.dumps({'input':family(a.q,a.complement),'output':construct(a.q,a.m,a.k,a.complement)},indent=2))
    else:p.error('--table or --output required')
