"""Every simple regular core, every t, sufficiently large outer parts.

For n>=6, 1<=t<n, m,k >= sufficient_bound(n,t) is sufficient.
Combined with the prior unconditional degree classes, m,k>=n*min(t,n-t)
suffices for every simple regular core and every degree.
No symmetry or neighborhood-profile premise. Polynomial construction: <=2 B
swaps and three C rotations. Smaller inputs can produce UNKNOWN, never NO.
Small n and complete cores use earlier finite/residue results.
"""
from collections import Counter
from functools import lru_cache
from itertools import product,permutations
import argparse,json
from pathlib import Path
from core_completion import canonical,conv,compositions,balanced
from finish_core import complete
from exact_ala import validate,verify

def layer(counts):
    if any(not isinstance(x,int)or x<0 for x in counts):raise ValueError('nonnegative integral color counts required')
    return [c for c,count in enumerate(counts)for _ in range(count)]

def core_counts(adj,B,C):
    e=[0]*3
    for i,row in enumerate(adj):
        for j in row:e[(B[i]+C[j])%3]+=1
    return e

def sufficient_bound(n,t):
    x=n*min(t,n-t)
    return max((2*x+2)//3+10,(x+2)//3+13)

@lru_cache(None)
def dense_patch(r,s,l):
    for a in compositions(r):
        for d in compositions(l):
            for entries in product(range(9),repeat=s):
                b=[0]*3;c=[0]*3
                for z in entries:b[z//3]+=1;c[z%3]+=1
                V=[a[i]+b[i]+c[i]+d[i]for i in range(3)]
                ab,bc,cd=conv(a,b),conv(b,c),conv(c,d)
                if balanced(V)and balanced([ab[i]+bc[i]+cd[i]for i in range(3)]):return a,d,entries
    raise ArithmeticError('complete-core finite table incomplete')

def dense(n,m,k):
    a,d,entries=dense_patch(m%3,n%3,k%3)
    B=[i%3 for i in range(n-n%3)];C=B[:]
    for z in entries:B.append(z//3);C.append(z%3)
    return {'n':n,'t':n,'m':m,'k':k,'A':[i%3 for i in range(m-m%3)]+layer(a),'B':B,'C':C,'D':[i%3 for i in range(k-k%3)]+layer(d)}

@lru_cache(None)
def small_witness(rows):
    adj=rows;n=len(adj);t=len(adj[0]);initial=layer(canonical(n));choices=sorted(set(permutations(initial)));K,r=divmod(n*t,3)
    for B in choices:
        for C in choices:
            if core_counts(adj,B,C)==[K+r,K,K]:return B,C
    raise ArithmeticError('contradicts previously certified n<=5 core criterion')

def small_core(adj,m,k):
    B,C=small_witness(tuple(tuple(r)for r in adj));return complete(len(adj),len(adj[0]),list(B),list(C),m,k)

def select_B(adj,beta):
    """Find B of the prescribed counts with A^T B nonconstant in F_3."""
    n=len(adj);columns=[set()for _ in range(n)]
    for i,row in enumerate(adj):
        for j in row:columns[j].add(i)
    u=0;v=next(j for j in range(n)if columns[j]!=columns[0])
    difference=[int(i in columns[u])-int(i in columns[v])for i in range(n)]
    B=layer(beta);swaps=[]
    score=lambda:sum(x*c for x,c in zip(difference,B))%3
    if score()==0:
        i=0;j=next(j for j in range(1,n)if difference[j]%3!=difference[i]%3)
        if B[i]==B[j]:
            z=next(z for z in range(n)if B[z]!=B[i]);B[i],B[z]=B[z],B[i];swaps.append([i,z])
        if score()==0:B[i],B[j]=B[j],B[i];swaps.append([i,j])
    if score()==0:raise ArithmeticError('two-swap lemma failed')
    weights=[sum(B[i]for i in col)%3 for col in columns]
    if len(set(weights))==1:raise ArithmeticError('nonconstant weights required')
    return B,weights,{'columns':[u,v],'swaps':swaps}

def construct(adj,m,k):
    n,t=validate(adj,m,k);d=min(t,n-t);bound=sufficient_bound(n,t)
    if t==n:
        w=dense(n,m,k);return {'status':'YES','method':'COMPLETE_CORE','witness':w,'verification':verify(adj,w)}
    if n<=5:
        w=small_core(adj,m,k);return {'status':'YES','method':'PREVIOUS_FINITE_CORE_CRITERION','witness':w,'verification':verify(adj,w)}
    p=(n+1)//3;eps=n-3*p;gamma=[p+eps,p,p];beta=[gamma[0]-2,gamma[1]+1,gamma[2]+1]
    complement=t>n//2
    working=[sorted(set(range(n))-set(row))for row in adj]if complement else adj
    B,weights,selection=select_B(working,beta)
    groups={c:[j for j,w in enumerate(weights)if w==c]for c in range(3)}
    a=next(c for c in range(3)if len(groups[c])>=2);b=next(c for c in range(3)if c!=a and groups[c])
    reserved=[groups[a][0],groups[a][1],groups[b][0]];remaining=layer([x-1 for x in gamma]);C=[None]*n
    for j,c in zip([j for j in range(n)if j not in reserved],remaining):C[j]=c
    V=list(canonical(m+2*n+k));E=list(canonical(n*(m+k+t)));S=[V[i]-beta[i]-gamma[i]for i in range(3)]
    full=conv(beta,gamma);selected=None;divisibility=[]
    for shift in range(3):
        for z,j in enumerate(reserved):C[j]=(z+shift)%3
        e=core_counts(working,B,C)
        core=[full[i]-e[i]for i in range(3)]if complement else e
        numerator=[p*(m+k)+eps*S[i]+m+core[i]-E[i]for i in range(3)]
        divisibility.append([x%3 for x in numerator])
        if all(x%3==0 for x in numerator):
            alpha=[x//3 for x in numerator];delta=[S[i]-alpha[i]for i in range(3)]
            selected={'B':B[:],'C':C[:],'alpha':alpha,'delta':delta,'core':core,'shift':shift}
    if selected is None:raise ArithmeticError('three-rotation integrality lemma failed')
    alpha,delta=selected['alpha'],selected['delta']
    if min(alpha+delta)<0:
        if min(m,k)>=bound:raise ArithmeticError('proved universal outer bound failed')
        return {'status':'UNKNOWN','reason':'outer parts below this sufficient construction','universal_sufficient_bound':bound,'signed_A_counts':alpha,'signed_D_counts':delta,'not_a_negative_graph':True}
    w={'n':n,'t':t,'m':m,'k':k,'A':layer(alpha),'B':selected['B'],'C':selected['C'],'D':layer(delta)}
    return {'status':'YES','method':'ALL_CORES_LARGE_OUTER','witness':w,'verification':verify(adj,w),'metadata':{'p':p,'epsilon':eps,'working_degree':d,'working_complement':complement,'universal_sufficient_bound':bound,'B_selection':selection,'reserved_C':reserved,'rotation':selected['shift'],'divisibility_checks':divisibility,'B_counts':beta,'C_counts':gamma,'A_counts':alpha,'D_counts':delta}}

if __name__=='__main__':
    ap=argparse.ArgumentParser(__doc__);ap.add_argument('input');ap.add_argument('m',type=int);ap.add_argument('k',type=int);ap.add_argument('output');args=ap.parse_args()
    inp=json.loads(Path(args.input).read_text(encoding='utf-8-sig'));adj=inp.get('adjacency')
    if adj is None:adj=[[j for j,x in enumerate(row)if x=='1']for row in inp['rows']]
    Path(args.output).write_text(json.dumps(construct(adj,args.m,args.k),indent=2),encoding='utf8')
