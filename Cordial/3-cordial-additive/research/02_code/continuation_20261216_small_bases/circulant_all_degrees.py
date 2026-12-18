"""All cyclic bipartite offset cores, all n,t and positive outer sizes.

No size congruence or consecutive-offset assumption. One C cut shift is found
in <=n unit-step count updates; vertex labels are periodic 012.
"""
import argparse,json,sys
from pathlib import Path
HERE=Path(__file__).resolve().parent
sys.path.insert(0,str(HERE.parent/'continuation_20261216_unrestricted_outer'))
from core_completion import canonical
from finish_core import complete
from exact_ala import verify,validate

def validate_offsets(n,offsets):
    if not isinstance(n,int)or n<1 or not offsets or len(set(offsets))!=len(offsets)or any(not isinstance(x,int)or not 0<=x<n for x in offsets):raise ValueError('positive n and distinct offsets in 0..n-1')
    return set(offsets)

def choose_shift(n,offsets):
    S=validate_offsets(n,offsets);t=len(S);s=n%3
    if not s:return 0,{'method':'UNIFORM_PERIOD','updates':0}
    special=2 if s==1 else 1;target=t//3 if s==1 else(t+2)//3
    if S==set(range(t)):
        a=n-1 if s==2 and t%3==1 else 0
        if sum(((d+a)%n)%3==special for d in S)!=target:raise ArithmeticError('closed consecutive formula')
        return a,{'method':'CLOSED_CONSECUTIVE','special_residue':special,'target':target,'count':target,'updates':0}
    current=sum(x%3==special for x in S);a=0;sign=1 if s==1 else-1
    for step in range(n):
        if current==target:return a,{'method':'CYCLIC_CUT','special_residue':special,'target':target,'count':current,'updates':step}
        current+=sign*(int((n-1-a)%n in S)-int((n-2-a)%n in S));a=(a+3)%n
    raise ArithmeticError('unit-step averaging theorem failed')

def construct_core(n,offsets):
    S=validate_offsets(n,offsets);a,meta=choose_shift(n,S);phase=1 if n%3==2 else 0
    B=[(i+phase)%3 for i in range(n)];C=[(((j+a)%n)+phase)%3 for j in range(n)]
    if [B.count(i)for i in range(3)]!=list(canonical(n))or[C.count(i)for i in range(3)]!=list(canonical(n)):raise ArithmeticError('middle counts')
    return {'n':n,'t':len(S),'B':B,'C':C,'shift':a,'color_phase':phase,'metadata':meta}

def from_matrix(adj):
    n,t=validate(adj,1,1);S=set(adj[0])
    if any(set(row)!={(i+d)%n for d in S}for i,row in enumerate(adj)):return None
    return sorted(S)

def construct(n,offsets,m,k):
    core=construct_core(n,offsets);adj=[[(i+d)%n for d in offsets]for i in range(n)]
    w=complete(n,len(offsets),core['B'],core['C'],m,k)
    return {'status':'YES','method':'ALL_CIRCULANT_CORES','witness':w,'verification':verify(adj,w),'metadata':{'shift':core['shift'],'color_phase':core['color_phase'],'outer_shift_B':(w['B'][0]-core['B'][0])%3,'outer_shift_C':(w['C'][0]-core['C'][0])%3,'A_counts':[w['A'].count(i)for i in range(3)],'D_counts':[w['D'].count(i)for i in range(3)],**core['metadata']}}

if __name__=='__main__':
    p=argparse.ArgumentParser(__doc__);p.add_argument('input');p.add_argument('m',type=int);p.add_argument('k',type=int);p.add_argument('output');a=p.parse_args()
    inp=json.loads(Path(a.input).read_text(encoding='utf-8-sig'))
    if 'offsets'in inp:n=inp['n'];S=inp['offsets']
    else:
        adj=inp.get('adjacency')
        if adj is None:adj=[[j for j,c in enumerate(row)if c=='1']for row in inp['rows']]
        n=len(adj);S=from_matrix(adj)
        if S is None:raise ValueError('supplied indexing is not cyclic-offset form; arbitrary core theorem not claimed')
    Path(a.output).write_text(json.dumps(construct(n,S,a.m,a.k),indent=2),encoding='utf8')
