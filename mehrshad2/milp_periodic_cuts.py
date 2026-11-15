"""MILP core discovery with integer-checked witnesses and subtour cuts.
Incidental disconnected witnesses are retained as separate formula families.
Solver infeasibility is not used as a nongracefulness proof.
"""
from pathlib import Path
import time,json
import numpy as np
from scipy.optimize import milp,Bounds,LinearConstraint
from scipy.sparse import coo_matrix
from trade_formulas import canonical_orders
from periodic_prefix import certify,construct
from general_t2 import verify
ROOT=Path(__file__).resolve().parent

def solve(n,delta,d0,K=7,seconds=3):
    start=time.monotonic();q=n*(K+4);E=q-2*n;B=[2*i for i in range(n)];A=[q,q-1];D=[d0]+[delta+n*l for l in range(K-1)]
    forbidden=set(A+B+D);Cs=[];cds=[];edges=[];target=set(range(1,E+1))
    for c in range(q+1):
        if c in forbidden or delta<=c<=delta+n*(K-2):continue
        ds=[abs(c-d) for d in D]
        if len(set(ds))!=K or not set(ds)<=target:continue
        bs=[b for b in range(n) if abs(c-B[b]) in target and abs(c-B[b]) not in ds]
        if len(bs)<2:continue
        j=len(Cs);Cs.append(c);cds.append(ds);edges.extend((b,j) for b in bs)
    Cn=len(Cs);En=len(edges);V=Cn+En;ri=[];ci=[];va=[];lo=[];hi=[]
    def add(terms,l,u=None):
        r=len(lo);lo.append(l);hi.append(l if u is None else u)
        for j,x in terms:ri.append(r);ci.append(j);va.append(x)
    for b in range(n):add([(Cn+e,1) for e,(bb,c) in enumerate(edges) if bb==b],2)
    for c in range(Cn):add([(Cn+e,1) for e,(b,cc) in enumerate(edges) if cc==c]+[(c,-2)],0)
    add([(c,1) for c in range(Cn)],n)
    for d in range(1,E+1):add([(c,1) for c,ds in enumerate(cds) if d in ds]+[(Cn+e,1) for e,(b,c) in enumerate(edges) if abs(Cs[c]-B[b])==d],1)
    out=dict(n=n,k=K,D_start=delta,D_fixed=[d0],status='NO_VERIFIED_WITNESS',incidental_certificates=[],iterations=0,subtour_cuts=0,scope='Restricted MILP discovery; no graph-negative conclusion')
    seen=set()
    while time.monotonic()-start<seconds:
        mat=coo_matrix((va,(ri,ci)),shape=(len(lo),V),dtype=float).tocsc()
        result=milp(np.zeros(V),integrality=np.ones(V),bounds=Bounds(np.zeros(V),np.ones(V)),constraints=LinearConstraint(mat,np.array(lo),np.array(hi)),options=dict(time_limit=max(.01,seconds-(time.monotonic()-start)),mip_rel_gap=0))
        out.update(iterations=out['iterations']+1,solver_status=int(result.status),solver_message=result.message)
        if result.x is None or any(abs(x-round(x))>1e-5 for x in result.x):break
        selected=[c for c in range(Cn) if result.x[c]>.5];chosen=[(b,c) for e,(b,c) in enumerate(edges) if result.x[Cn+e]>.5]
        if len(selected)!=n or len(chosen)!=2*n:break
        index={c:j for j,c in enumerate(selected)};es=[(b,index[c]) for b,c in chosen]
        parts,bo,co=canonical_orders(n,es);L=[A,[B[b] for b in bo],[Cs[selected[c]] for c in co],D]
        if not verify(2,K,parts,sum(L,[])):break
        cert=dict(parts=parts,m0=2,B_step=2,B_order=bo,D_start=delta,D_fixed=[d0],C_affine=[[0,c] if c<delta else [n,c-n*K] for c in L[2]]);proof=certify(cert)
        if proof is not None:
            cert['proof']=proof
            for k in [proof['k_min'],proof['k_min']+1,proof['k_min']+29]:assert verify(10,k,parts,sum(construct(cert,10,k),[]))
            key=tuple(parts)
            if key not in seen:seen.add(key);out['incidental_certificates'].append(cert)
        if parts==[n]:
            out['seed_labels']=L;out['status']='CERTIFIED_PARAMETER_FAMILY' if proof else 'VERIFIED_FINITE_WITNESS'
            if proof:out['certificate']=cert
            break
        off=0
        for size in parts:
            bs=set(bo[off:off+size]);cs={selected[c] for c in co[off:off+size]};off+=size
            terms=[(Cn+e,1) for e,(b,c) in enumerate(edges) if b in bs and c in cs]+[(c,-1) for c in cs]
            add(terms,-np.inf,len(bs)-1);out['subtour_cuts']+=1
    out.update(seconds=time.monotonic()-start,variables=V,constraints=len(lo),candidate_C=Cn,possible_edges=En)
    return out

if __name__=='__main__':
    rows=[]
    for n in [5,7,9,13,15,17,19]:
        for delta,d in [(2*n+1,1),(2*n+3,3),(2*n+3,5),(2*n+3,7)]:
            row=solve(n,delta,d,seconds=3);rows.append(row)
            print({k:v for k,v in row.items() if k not in ['certificate','incidental_certificates','seed_labels']},'new_parts',[c['parts'] for c in row['incidental_certificates']],flush=True)
            (ROOT/'results'/'milp_periodic_cuts_discovery.json').write_text(json.dumps(rows,indent=2),encoding='utf-8')
