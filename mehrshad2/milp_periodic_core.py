"""Joint core/label selection with exact verification of positive witnesses.
Uses installed SciPy/HiGHS only for discovery. Floating infeasibility and
time limits are never certificates of graph nongracefulness.
Run with the installed Python312 interpreter (SciPy 1.15.2).
"""
from pathlib import Path
import json,time
import numpy as np
from scipy.optimize import milp,Bounds,LinearConstraint
from scipy.sparse import coo_matrix
from trade_formulas import canonical_orders
from periodic_prefix import certify,construct
from general_t2 import verify
ROOT=Path(__file__).resolve().parent

def solve(n,delta,d0,K=20,seconds=5):
    start=time.monotonic();m=2;q=n*(m+K+2);edge_max=q-2*n
    B=[2*i for i in range(n)];A=[q,q-1];D=[d0]+[delta+n*l for l in range(K-1)]
    forbidden=set(B+A+D);target=set(range(1,edge_max+1));candidates=[];cds=[];edges=[]
    stream_max=delta+n*(K-2)
    for c in range(q+1):
        if c in forbidden or delta<=c<=stream_max:continue
        diffs=[abs(c-d) for d in D]
        if len(set(diffs))!=K or not set(diffs)<=target:continue
        allowed=[i for i,b in enumerate(B) if abs(c-b) in target and abs(c-b) not in diffs]
        if len(allowed)<2:continue
        j=len(candidates);candidates.append(c);cds.append(diffs);edges.extend((i,j) for i in allowed)
    Cn=len(candidates);En=len(edges);binary=Cn+En;V=binary+2*En;Fmax=2*n-1
    rows=[];cols=[];values=[];lower=[];upper=[]
    def constraint(terms,lo,hi=None):
        row=len(lower);lower.append(lo);upper.append(lo if hi is None else hi)
        for col,val in terms:
            rows.append(row);cols.append(col);values.append(val)
    for i in range(n):constraint([(Cn+e,1) for e,(b,c) in enumerate(edges) if b==i],2)
    for j in range(Cn):constraint([(Cn+e,1) for e,(b,c) in enumerate(edges) if c==j]+[(j,-2)],0)
    constraint([(j,1) for j in range(Cn)],n)
    for d in range(1,edge_max+1):
        constraint([(j,1) for j,ds in enumerate(cds) if d in ds]+[(Cn+e,1) for e,(b,c) in enumerate(edges) if abs(candidates[c]-B[b])==d],1)
    # A connected 2-factor is one cycle. Continuous flow only enforces
    # connectivity; the edge/vertex selections themselves are binary.
    for i in range(n):
        terms=[]
        for e,(b,c) in enumerate(edges):
            if b==i:terms.extend([(binary+2*e,1),(binary+2*e+1,-1)])
        constraint(terms,Fmax if i==0 else -1)
    for j in range(Cn):
        terms=[(j,1)]
        for e,(b,c) in enumerate(edges):
            if c==j:terms.extend([(binary+2*e,-1),(binary+2*e+1,1)])
        constraint(terms,0)
    for e in range(En):
        for direction in [0,1]:constraint([(binary+2*e+direction,1),(Cn+e,-Fmax)],-np.inf,0)
    matrix=coo_matrix((values,(rows,cols)),shape=(len(lower),V),dtype=float).tocsc()
    result=milp(np.zeros(V),integrality=np.array([1]*binary+[0]*(2*En)),bounds=Bounds(np.zeros(V),np.array([1]*binary+[Fmax]*(2*En))),constraints=LinearConstraint(matrix,np.array(lower),np.array(upper)),options=dict(time_limit=seconds,mip_rel_gap=0))
    out=dict(n=n,k=K,D_start=delta,D_fixed=[d0],candidate_C=Cn,possible_core_edges=En,variables=V,constraints=len(lower),solver_status=int(result.status),solver_message=result.message,seconds=time.monotonic()-start,status='NO_VERIFIED_WITNESS',scope='Restricted discovery model only; no graph-negative claim')
    if result.x is None:return out
    if any(abs(x-round(x))>1e-5 for x in result.x[:binary]):return out
    selected=[j for j in range(Cn) if result.x[j]>0.5];chosen=[(b,c) for e,(b,c) in enumerate(edges) if result.x[Cn+e]>0.5]
    if len(selected)!=n or len(chosen)!=2*n:return out
    index={j:i for i,j in enumerate(selected)};es=[(b,index[c]) for b,c in chosen]
    parts,bo,co=canonical_orders(n,es)
    if parts!=[n]:return out
    Cs=[candidates[j] for j in selected];L=[A,[B[b] for b in bo],[Cs[c] for c in co],D]
    if not verify(2,K,[n],sum(L,[])):return out
    cert=dict(parts=[n],m0=2,B_step=2,B_order=bo,D_start=delta,D_fixed=[d0],C_affine=[[0,c] if c<delta else [n,c-n*K] for c in L[2]])
    proof=certify(cert);out['status']='VERIFIED_FINITE_WITNESS';out['seed_labels']=L
    if proof is not None:
        cert['proof']=proof;out['certificate']=cert;out['status']='CERTIFIED_PARAMETER_FAMILY'
        for k in [proof['k_min'],proof['k_min']+1,proof['k_min']+23]:
            for m in [2,8,24]:assert verify(m,k,[n],sum(construct(cert,m,k),[]))
    return out

if __name__=='__main__':
    rows=[]
    for n,delta,d in [(5,11,1),(7,15,1),(9,21,5),(13,27,1),(13,29,5),(15,31,1),(17,35,1),(19,41,5)]:
        row=solve(n,delta,d,seconds=5);rows.append(row);print({k:v for k,v in row.items() if k not in ['seed_labels','certificate']},'certificate',row.get('certificate'),flush=True)
        (ROOT/'results'/'milp_periodic_core_discovery.json').write_text(json.dumps(rows,indent=2),encoding='utf-8')
