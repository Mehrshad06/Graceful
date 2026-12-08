"""Direct finite-certificate synthesis: no discovery value of k is used.
Mixed-integer optimization proposes data; periodic_prefix.certify and the
integer graph verifier decide whether a proposed positive witness is valid.
The model supports prescribed unions of cycles through component colors.
"""
from pathlib import Path
from collections import Counter,defaultdict
import json,time
import numpy as np
from scipy.optimize import milp,Bounds,LinearConstraint
from scipy.sparse import coo_matrix
from periodic_prefix import certify,construct
from periodic_multi import certify as multi_certify,construct as multi_construct
from trade_formulas import canonical_orders
from general_t2 import verify,partitions
ROOT=Path(__file__).resolve().parent

def solve(parts,delta,prefix,m0=2,g=2,seconds=3,free_A=False,offsets=None,allowed_C=None,low_C_count=None):
    started=time.monotonic();parts=list(parts);n=sum(parts);E=len(prefix);p=n if offsets is None else n*len(offsets);Q=n*(m0+2) if offsets is None else n*(m0+E+2);B=[g*i for i in range(n)];AB=Counter(Q-a-b for a in range(m0) for b in B)
    check,build=(certify,construct) if offsets is None else (multi_certify,multi_construct)
    out=dict(parts=parts,n=n,m0=m0,B_step=g,D_start=delta,D_affine=prefix,status='NO_VERIFIED_CERTIFICATE',incidental_certificates=[],iterations=0,cuts=0,scope='Restricted symbolic certificate search; no graph-negative conclusion')
    out['free_A']=free_A
    if offsets is not None:out['D_offsets']=offsets
    if any(a not in [0,p] for a,c in prefix) or (not free_A and any(v>1 for v in AB.values())):return out
    if len({tuple(x) for x in prefix})!=len(prefix) or any(a==0 and c in B for a,c in prefix):
        out['rejection']='permanent vertex collision in the fixed prefix';return out
    if free_A:AB=Counter()
    candidates=[]
    for slope in [0,p]:
        domain=range(delta) if slope==0 else range(delta-n*(E+1)+1,Q+1)
        if offsets is not None:domain=range(min(offsets)) if slope==0 else range(max(offsets)-p+1,Q+1)
        for c in domain:
            if allowed_C is not None and (slope,c) not in allowed_C:continue
            if slope==0 and (c in B or [0,c] in prefix):continue
            if slope==p and ((not free_A and c in [Q-a for a in range(m0)]) or [p,c] in prefix):continue
            starts=[delta-c if slope==0 else n*(E+1)+c-delta] if offsets is None else [d-c if slope==0 else p+c-d for d in offsets]
            if min(starts)<1:continue
            residues=[(a-1)%p+1 for a in starts]
            if len(set(residues))!=len(residues):continue
            us=[(a-r)//p for a,r in zip(starts,residues)]
            if offsets is None:
                if not 0<=us[0]<=m0+E+2:continue
            elif any(not 0<=u<=(Q-r)//p+1 for r,u in zip(residues,us)):continue
            F=Counter();H=Counter()
            for ds,d in prefix:
                if ds==slope:F[abs(c-d)]+=1
                else:H[c-d if slope>ds else d-c]+=1
            if F.get(0,0) or any(x>1 for x in list(F.values())+list(H.values())):continue
            tf=Counter(r+p*j for r,u in zip(residues,us) for j in range(u))
            th=Counter(r+p*j for r,u in zip(residues,us) for j in (range(u-E,m0+2) if offsets is None else range(u,(Q-r)//p+1)))
            # Exact presolve: AB already occupies these affine resources.
            # Each strip residue is assigned to exactly one selected C vertex.
            if any(H[v] for v in AB):continue
            if any((v-1)%p+1 in residues and th[v]<count for v,count in AB.items()):continue
            candidates.append(dict(slope=slope,c=c,residues=residues,F=F,H=H,targetF=tf,targetH=th))
    edges=[]
    possibleF=set().union(*(set(c['targetF']) for c in candidates));possibleH=set().union(*(set(c['targetH']) for c in candidates))
    for ci,c in enumerate(candidates):
        for b,label in enumerate(B):
            kind='H' if c['slope'] else 'F';value=c['c']-label if c['slope'] else abs(c['c']-label)
            if kind=='H' and AB.get(value,0):continue
            if value not in (possibleH if kind=='H' else possibleF) or c[kind].get(value,0):continue
            edges.append((b,ci,kind,value))
    Achoices=[]
    if free_A:
        for slope in [0,p]:
            for c in (range(Q+1) if slope==0 else range(-2*p,Q+1)):
                if [slope,c] in prefix or (slope==0 and c in B):continue
                ds=[delta] if offsets is None else offsets
                if any(slope==0 and c>=d and (c-d)%p==0 for d in ds):continue
                if any(slope==p and (c-d)%p==0 and (c-d)//p<=(-E-1 if offsets is None else -1) for d in ds):continue
                vals=Counter(c-b if slope else abs(c-b) for b in B)
                if vals.get(0,0) or max(vals.values())>1:continue
                Achoices.append(dict(slope=slope,c=c,F=vals if slope==0 else Counter(),H=vals if slope else Counter()))
    Cn=len(candidates);En=len(edges);colors=len(parts);block=n+Cn+En;Av=colors*block;V=Av+len(Achoices);ri=[];ci=[];va=[];lo=[];hi=[]
    def bv(j,b):return j*block+b
    def zv(j,c):return j*block+n+c
    def xv(j,e):return j*block+n+Cn+e
    def av(a):return Av+a
    def add(terms,l,u=None):
        r=len(lo);lo.append(l);hi.append(l if u is None else u)
        for c,v in terms:
            if v:ri.append(r);ci.append(c);va.append(v)
    for b in range(n):add([(bv(j,b),1) for j in range(colors)],1)
    for c in range(Cn):add([(zv(j,c),1) for j in range(colors)],0,1)
    for residue in range(1,p+1):add([(zv(j,c),1) for j in range(colors) for c,d in enumerate(candidates) if residue in d['residues']],1)
    if low_C_count is not None:add([(zv(j,c),1) for j in range(colors) for c,d in enumerate(candidates) if d['slope']==0],low_C_count)
    for j,size in enumerate(parts):
        add([(bv(j,b),1) for b in range(n)],size);add([(zv(j,c),1) for c in range(Cn)],size)
        for b in range(n):add([(xv(j,e),1) for e,(bb,c,kind,v) in enumerate(edges) if bb==b]+[(bv(j,b),-2)],0)
        for c in range(Cn):add([(xv(j,e),1) for e,(b,cc,kind,v) in enumerate(edges) if cc==c]+[(zv(j,c),-2)],0)
    if colors>1 and len(set(parts))==1:add([(bv(0,0),1)],1)
    if free_A:
        add([(av(a),1) for a in range(len(Achoices))],m0)
        for a,d in enumerate(Achoices):
            for c,cc in enumerate(candidates):
                if (d['slope'],d['c'])==(cc['slope'],cc['c']):add([(av(a),1)]+[(zv(j,c),1) for j in range(colors)],0,1)
    for kind in ['F','H']:
        resources=set(AB) if kind=='H' else set()
        for c in candidates:resources.update(c[kind]);resources.update(c['target'+kind])
        for d in Achoices:resources.update(d[kind])
        resources.update(v for b,c,k,v in edges if k==kind)
        for value in sorted(resources):
            terms=[]
            for j in range(colors):
                terms.extend((xv(j,e),1) for e,(b,c,k,v) in enumerate(edges) if k==kind and v==value)
                terms.extend((zv(j,c),d[kind].get(value,0)-d['target'+kind].get(value,0)) for c,d in enumerate(candidates))
            terms.extend((av(a),d[kind].get(value,0)) for a,d in enumerate(Achoices))
            add(terms,-AB.get(value,0) if kind=='H' else 0)
    seen=set()
    while time.monotonic()-started<seconds and V:
        matrix=coo_matrix((va,(ri,ci)),shape=(len(lo),V),dtype=float).tocsc()
        result=milp(np.zeros(V),integrality=np.ones(V),bounds=Bounds(np.zeros(V),np.ones(V)),constraints=LinearConstraint(matrix,np.array(lo),np.array(hi)),options=dict(time_limit=max(.01,seconds-(time.monotonic()-started)),mip_rel_gap=0))
        out.update(iterations=out['iterations']+1,solver_status=int(result.status),solver_message=result.message)
        if result.x is None or any(abs(x-round(x))>1e-5 for x in result.x):break
        selected=sorted(c for c in range(Cn) if sum(result.x[zv(j,c)] for j in range(colors))>.5)
        chosen=[(b,c) for j in range(colors) for e,(b,c,k,v) in enumerate(edges) if result.x[xv(j,e)]>.5]
        if len(selected)!=n or len(chosen)!=2*n:break
        index={c:i for i,c in enumerate(selected)};actual,bo,co=canonical_orders(n,[(b,index[c]) for b,c in chosen])
        cert=dict(parts=actual,m0=m0,B_step=g,B_order=bo,D_start=delta,D_affine=prefix,C_affine=[[candidates[selected[c]]['slope'],candidates[selected[c]]['c']] for c in co])
        if free_A:cert['A_affine']=[[a['slope'],a['c']] for i,a in enumerate(Achoices) if result.x[av(i)]>.5]
        if offsets is not None:cert['D_offsets']=offsets
        proof=check(cert)
        if proof is None:out['rejected_candidate']=cert;break
        cert['proof']=proof
        step=1 if offsets is None else len(offsets)
        for kk in [proof['k_min'],proof['k_min']+step,proof['k_min']+37*step]:
            for mm in [m0,m0+3*g]:assert verify(mm,kk,actual,sum(build(cert,mm,kk),[]))
        if tuple(actual) not in seen:seen.add(tuple(actual));out['incidental_certificates'].append(cert)
        if actual==sorted(parts):out['status']='CERTIFIED_PARAMETER_FAMILY';out['certificate']=cert;break
        for j,size in enumerate(parts):
            adj=defaultdict(list)
            for e,(b,c,k,v) in enumerate(edges):
                if result.x[xv(j,e)]>.5:adj[b].append(n+c);adj[n+c].append(b)
            visited=set()
            for start in list(adj):
                if start in visited:continue
                stack=[start];visited.add(start);bs=set();cs=set()
                while stack:
                    v=stack.pop()
                    if v<n:bs.add(v)
                    else:cs.add(v-n)
                    for w in adj[v]:
                        if w not in visited:visited.add(w);stack.append(w)
                if len(bs)>=size:continue
                anchor=min(bs)
                terms=[(xv(j,e),1) for e,(b,c,k,v) in enumerate(edges) if b in bs and c in cs]
                terms.extend((zv(j,c),-1) for c in cs);terms.extend((bv(j,b),-1) for b in bs);terms.append((bv(j,anchor),1))
                add(terms,-np.inf,0);out['cuts']+=1
    out.update(seconds=time.monotonic()-started,candidate_C=Cn,possible_edges=En,variables=V,constraints=len(lo))
    return out

if __name__=='__main__':
    records=[]
    for n in [5,7,9]:
        for parts in partitions(n):
            if parts==tuple([n]):continue
            for delta,d in [(2*n+1,1),(2*n+3,3),(2*n+3,5),(2*n+3,7)]:
                row=solve(parts,delta,[[0,d]],seconds=3);records.append(row)
                print({k:v for k,v in row.items() if k not in ['certificate','incidental_certificates','rejected_candidate']},'other_parts',[c['parts'] for c in row['incidental_certificates']],flush=True)
                (ROOT/'results'/'symbolic_multicore_discovery.json').write_text(json.dumps(records,indent=2),encoding='utf-8')
                if row['status']=='CERTIFIED_PARAMETER_FAMILY':break
