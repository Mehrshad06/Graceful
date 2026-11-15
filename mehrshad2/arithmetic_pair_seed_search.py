"""Joint exact-cover MILP for two arithmetic core label sets.
Positive seeds permit both outer sizes to grow by a proved lemma.
The optimizer is a proposer; all results pass an independent graph check.
"""
import json,time,itertools
from pathlib import Path
from collections import Counter
import numpy as np
from scipy.optimize import milp,Bounds,LinearConstraint
from scipy.sparse import coo_matrix
from general_t2 import verify
from trade_formulas import canonical_orders
from outer_extension import extend
ROOT=Path(__file__).resolve().parent
def solve(n,m,k,g,h,X,seconds=.2,relaxed=False):
    # Proved template obstructions; never a graph-negative classification.
    if g==h:return None
    if n%2==0 and g%2==1 and h%2==0 and k%2==1:return None
    if n%2==0 and g%2==0 and h%2==1 and m%2==1:return None
    q=n*(m+k+2);B=[g*i for i in range(n)];C=[X+h*i for i in range(n)]
    if max(B)>=X or max(C)>q:return None
    items=[]
    for a in range(max(B)+1 if relaxed else max(C)+1,q+1):
        if a in C or (a<X and (X-a-1)%(h*n)<h):continue
        items.append(('A',a,[a-b for b in B]))
    for d in range(X):
        if d not in B:items.append(('D',d,[c-d for c in C]))
    for b in range(n):
        for c in range(n):items.append(('E',(b,c),[C[c]-B[b]]))
    ri=[];ci=[];vv=[];rhs=[1]*q+[m,k]+[2]*(2*n);base=len(rhs)
    for j,(kind,value,diffs) in enumerate(items):
        for d in diffs:ri.append(d-1);ci.append(j);vv.append(1)
        if kind in ['A','D']:ri.append(q+(kind=='D'));ci.append(j);vv.append(1)
        if kind in ['A','D']:ri.append(base+value);ci.append(j);vv.append(1)
        else:
            b,c=value
            for r in [q+2+b,q+2+n+c]:ri.append(r);ci.append(j);vv.append(1)
    mat=coo_matrix((vv,(ri,ci)),shape=(base+q+1,len(items)),dtype=float).tocsc()
    result=milp(np.zeros(len(items)),integrality=np.ones(len(items)),bounds=Bounds(0,1),constraints=LinearConstraint(mat,np.array(rhs+[0]*(q+1)),np.array(rhs+[1]*(q+1))),options={'time_limit':seconds,'mip_rel_gap':0})
    if result.x is None or any(abs(v-round(v))>1e-5 for v in result.x):return None
    chosen=[item for item,v in zip(items,result.x) if v>.5]
    es=[v for kind,v,ds in chosen if kind=='E'];parts,bo,co=canonical_orders(n,es)
    L=[[v for kind,v,ds in chosen if kind=='A'],[B[b] for b in bo],[C[c] for c in co],[v for kind,v,ds in chosen if kind=='D']]
    assert verify(m,k,parts,sum(L,[]))
    for a,b in [(0,0),(1,1),(3,4),(11,13)]:
        from relaxed_outer_extension import extend as relaxed_extend
        assert verify(m+g*a,k+h*b,parts,sum(relaxed_extend(L,g,h,a,b),[]))
    return dict(parts=parts,m0=m,k0=k,g=g,h=h,X=X,layers=L)
def main():
    rows=[];counts=Counter();started=time.monotonic();attempts=0
    # Odd residues are the missing focus, but include a known positive control.
    control=solve(4,1,2,1,2,11,1)
    print('control candidate',control,flush=True)
    for n in [5,7]:
        for m,k in [(1,1),(1,2),(2,1),(2,2),(1,3),(3,1),(3,3),(3,5),(5,3)]:
            for g,h in [(1,2),(1,3),(2,3),(3,2),(1,4),(2,4),(3,4),(4,3),(1,5),(2,5),(3,5)]:
                q=n*(m+k+2)
                for X in range(g*(n-1)+1,q-h*(n-1)-m+1):
                    c=solve(n,m,k,g,h,X,.12);attempts+=1
                    if c:
                        key=(tuple(c['parts']),g,h,m%g,k%h)
                        if not counts[key]:rows.append(c);print('FOUND',c,flush=True)
                        counts[key]+=1
                out=dict(attempts=attempts,seconds=time.monotonic()-started,certificates=rows,scope='Only verified positive seeds imply parameter families; unsuccessful restricted searches give no graph-negative proof.')
                (ROOT/'results'/'arithmetic_pair_seed_discovery.json').write_text(json.dumps(out,indent=2),encoding='utf-8')
            print('DONE',n,m,k,'attempts',attempts,'certificates',len(rows),flush=True)
if __name__=='__main__':main()
