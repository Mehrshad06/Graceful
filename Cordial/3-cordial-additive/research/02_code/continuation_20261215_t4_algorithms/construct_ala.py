"""Unified proved-family constructors with independent verification.

Optional complete exact fallback is separate from an infinite existence proof.
"""
import argparse,json,sys,subprocess,tempfile
from pathlib import Path
HERE=Path(__file__).resolve().parent
sys.path.insert(0,str(HERE/'dependencies'))
from exact_ala import validate,verify,decide
from profile4 import search
from core_completion import complete

def matching(adj,m,k):
    n=len(adj);row=next(x for x in json.loads((HERE/'dependencies/tails.json').read_text(encoding='utf-8-sig')) if (x['r'],x['s'],x['l'])==(m%3,n%3,k%3))
    seq=lambda size,key:[i%3 for i in range(size-size%3)]+[int(c) for c in row[key]]
    A=seq(m,'A');B=seq(n,'B');paired=seq(n,'C');D=seq(k,'D');C=[None]*n
    for i,r in enumerate(adj):C[r[0]]=paired[i]
    return {'m':m,'n':n,'k':k,'t':1,'A':A,'B':B,'C':C,'D':D}

def universal(adj,m,k):
    n=len(adj);t=len(adj[0]);N=m+2*n+k
    if min(m,k)<max(t,n-t) or (m+k+t)%3 or (N%3==0 and (m-t)%3):return None
    v=[N//3]*3
    if N%3==1:v[(m-t+2)%3]+=1
    if N%3==2:v=[x+1 for x in v];v[(t-m+2)%3]-=1
    a=[m+t-n+v[0]-v[2],m-t+v[1]-v[0],m+n+v[2]-v[1]]
    d=[k-t+v[0]-v[1],k+t-n+v[1]-v[2],k+n+v[2]-v[0]]
    assert all(x>=0 and x%3==0 for x in a+d)
    return {'m':m,'n':n,'k':k,'t':t,'A':[i for i in range(3) for _ in range(a[i]//3)],'B':[0]*n,'C':[1]*n,'D':[i for i in range(3) for _ in range(d[i]//3)]}

def construct(adj,m,k,profile_budget=0,exact_budget=0):
    n,t=validate(adj,m,k);w=None;method=None;meta={}
    if t==1:w=matching(adj,m,k);method='T1_ALL_N'
    elif t==3:
        from ala_constructor import construct_ala
        w=construct_ala(adj,m,k);method='T3_ALL_N'
    elif t==n-3:
        from complement_cubic import construct_complement
        w=construct_complement(adj,m,k);method='N_MINUS_3_ALL_N'
    elif t in (2,n-2,n-1,n):
        exe=HERE/'family_bridge.exe'
        if not exe.exists():raise RuntimeError('Compile family_bridge.cpp with g++ -std=c++17 -O2 -o family_bridge.exe first')
        with tempfile.TemporaryDirectory() as tmp:
            matrix=Path(tmp)/'matrix.txt';matrix.write_text(' '.join(''.join('1' if j in set(row) else '0' for j in range(n)) for row in adj))
            w=json.loads(subprocess.check_output([str(exe),str(matrix),str(m),str(k)],text=True))
        method='T2_OR_DENSE_ALL_N'
    if w is None:
        w=universal(adj,m,k)
        if w is not None:method='ANY_T_OUTER_SUFFICIENT_CONDITION'
    if w is None and t==4 and profile_budget:
        core,meta=search(adj,profile_budget)
        if core is not None:w=complete(n,t,core['B'],core['C'],m,k);method='T4_PROFILE_CONDITIONAL'
    if w is not None:return {'status':'YES','method':method,'witness':w,'verification':verify(adj,w),'metadata':meta}
    if exact_budget is None or exact_budget>0:
        result=decide(adj,m,k,exact_budget);result['method']='FINITE_EXACT_DECISION';return result
    return {'status':'UNKNOWN','reason':'no implemented sufficient construction applies; exact fallback not requested','family_proved':n<=10,'profile_metadata':meta}

if __name__=='__main__':
    p=argparse.ArgumentParser(__doc__);p.add_argument('input');p.add_argument('m',type=int);p.add_argument('k',type=int);p.add_argument('output');p.add_argument('--profile-budget',type=int,default=0);p.add_argument('--exact-budget',type=int,default=0,help='0 disabled; positive finite budget; -1 unlimited complete decision');a=p.parse_args()
    if a.exact_budget< -1 or a.profile_budget<0:p.error('invalid budget')
    inp=json.loads(Path(a.input).read_text(encoding='utf-8-sig'));adj=inp.get('adjacency')
    if adj is None:adj=[[j for j,c in enumerate(row) if c=='1']for row in inp['rows']]
    result=construct(adj,a.m,a.k,a.profile_budget,None if a.exact_budget==-1 else a.exact_budget)
    Path(a.output).write_text(json.dumps(result,ensure_ascii=False,indent=2),encoding='utf8')
