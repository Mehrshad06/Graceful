"""Lift a finite graceful seed by matching affine interval boundaries.

This discovers arbitrary intermediate slopes and streams crossing C labels.
The MILP is only a proposer; affine_strip_certificate supplies exact proof.
"""
import json,time
from collections import defaultdict
import numpy as np
from scipy.optimize import milp,Bounds,LinearConstraint
from scipy.sparse import coo_matrix
from affine_strip_certificate import certify,construct,core_spec
from general_t2 import verify
from pathlib import Path
ROOT=Path(__file__).resolve().parent

def solve(parts,layers,stream_specs,step,seconds=3,fix_A=True,fix_B=True,geometry=None,circulant_degree=None):
    A,B,C,D=layers;n=sum(parts);m=len(A);k0=len(D);degree,edges=core_spec(parts,circulant_degree);q0=n*(m+k0+degree);s=step
    def valid(L):
        if circulant_degree is None:return verify(m,len(L[3]),parts,sum(L,[]))
        from divisibility_T import verify as verify_circulant
        verify_circulant(m,n,degree,len(L[3]),L)
        return True
    assert valid(layers)
    # Every listed stream grows by one D vertex per parameter increment.
    qs=n*len(stream_specs);values=A+B+C;acount=len(A);b0=acount;c0=b0+n
    streams=[];covered=set()
    for spec in stream_specs:
        start,length=spec
        ds=[start+s*j for j in range(length)]
        assert set(ds)<=set(D) and not(set(ds)&covered)
        covered.update(ds);streams.append((len(values),start,length));values.append(start)
    extra=[d for d in D if d not in covered];e0=len(values);values.extend(extra);N=len(values)
    lb=[0.]*N;ub=[float(qs)]*N
    if fix_B:
        for i in range(b0,c0):ub[i]=0
    for i,v in enumerate(values):
        if v==0:ub[i]=0
    if fix_A:
        for i in range(m):lb[i]=ub[i]=qs
    for index,_,_ in streams:ub[index]=max(-1,qs-s)
    if any(l>u for l,u in zip(lb,ub)):return dict(status='NO_SLOPE_DOMAIN',scope='template only')
    ri=[];ci=[];va=[];lo=[];hi=[];endpoints=defaultdict(lambda:[[],[]]);constraints=[]
    def vec(terms=(),constant=0):
        v=np.zeros(N+1);v[-1]=constant
        for i,x in terms:v[i]+=x
        return v
    def addrow(v,l=0,u=0):constraints.append((v,l,u))
    def boundary(base,v,sign):endpoints[base][0 if sign>0 else 1].append(v)
    def interval(base1,v1,base2,v2):boundary(base1,v1,1);boundary(base2,v2,-1)
    def single(i,j):
        diff=values[i]-values[j];sign=1 if diff>0 else -1
        v=vec([(i,s*sign),(j,-s*sign)]);addrow(v,0,np.inf)
        interval(abs(diff),v,abs(diff)+s,v)
    for a in range(m):
        for b in range(b0,c0):single(a,b)
    for i,j in edges:single(b0+i,c0+j)
    pair_index=0
    for c in range(c0,c0+n):
        for j in range(e0,N):single(c,j)
        for d,start,L in streams:
            z=values[c]-start;v=vec([(c,s),(d,-s)]);growth=vec(constant=s*s)
            h=-((-z)//s)
            mode=(0 if h<=0 else 2 if h>=L else 1) if geometry is None else geometry[pair_index]
            pair_index+=1
            if mode==0:
                addrow(-v,0,np.inf);interval(-z,-v,s*L-z,growth-v)
            elif mode==2:
                addrow(v-growth,0,np.inf);interval(z-s*(L-1),v-growth,z+s,v)
            else:
                addrow(v,0,s*s)
                interval(z-s*(h-1),vec(),z+s,v)
                interval(s*h-z,vec(),s*L-z,growth-v)
    for i in range(1,s+1):boundary(i,vec(),-1);boundary(q0+i,vec(constant=s*qs),1)
    for base,(pos,negative) in endpoints.items():
        if len(pos)!=len(negative):return dict(status='INCOMPATIBLE_ENDPOINT_CONSTANTS',scope='this chosen eventual stream geometry only')
    # Direct equalities dominate. Only ambiguous boundary matches need binaries.
    variables=N;matches=[];big=4*s*(qs+s)
    for base,(pos,negative) in endpoints.items():
        if len(pos)==1:addrow(pos[0]-negative[0])
        elif len(pos)>1:
            indices=[]
            for i,p in enumerate(pos):
                row=[]
                for j,nv in enumerate(negative):row.append(variables);matches.append((variables,p-nv));variables+=1
                indices.append(row)
            for row in indices:
                constraints.append((dict.fromkeys(row,1),1,1))
            for j in range(len(pos)):constraints.append(({row[j]:1 for row in indices},1,1))
    def emit(v,l,u,extra=None):
        r=len(lo)
        if isinstance(v,dict):terms=v;const=0
        else:terms={i:x for i,x in enumerate(v[:-1]) if x};const=v[-1]
        lo.append(l-const);hi.append(u-const)
        for i,x in terms.items():ri.append(r);ci.append(i);va.append(x)
        if extra:
            for i,x in extra:ri.append(r);ci.append(i);va.append(x)
    for v,l,u in constraints:emit(v,l,u)
    for j,v in matches:
        emit(v,-np.inf,big,[(j,big)]);emit(v,-big,np.inf,[(j,-big)])
    matrix=coo_matrix((va,(ri,ci)),shape=(len(lo),variables),dtype=float).tocsc()
    result=milp(np.zeros(variables),integrality=np.ones(variables),bounds=Bounds(np.array(lb+[0.]*(variables-N)),np.array(ub+[1.]*(variables-N))),constraints=LinearConstraint(matrix,np.array(lo),np.array(hi)),options=dict(time_limit=seconds,mip_rel_gap=0))
    out=dict(status='NO_CERTIFIED_LIFT',solver_status=int(result.status),solver_message=result.message,vertices=N,variables=variables,constraints=len(lo),scope='Rejected affine templates never prove graph nongracefulness')
    if result.x is None or any(abs(x-round(x))>1e-5 for x in result.x):return out
    slopes=[int(round(x)) for x in result.x[:N]]
    cert=dict(parts=parts,step=s,A=[[slopes[i],values[i]] for i in range(m)],B=[[slopes[i],values[i]] for i in range(b0,c0)],C=[[slopes[i],values[i]] for i in range(c0,c0+n)],D=[[slopes[i],values[i]] for i in range(e0,N)],streams=[dict(start=[slopes[d],st],length=[1,L]) for d,st,L in streams])
    if circulant_degree is not None:cert['circulant_degree']=circulant_degree
    proof=certify(cert);out.update(candidate=cert,proof=proof)
    if proof['cases']:
        for case in proof['cases']:
            for j in [0,1,7,51]:
                t=case['parameter_min']+s*j;L=construct(cert,t)
                assert valid(L)
        out['status']='CERTIFIED_AFFINE_LIFT'
    return out

def main():
    rows=[]
    # Seed k=5 with two step-4 streams; the old 0/n slope ansatz cannot
    # represent it. Also test k=7 and step-3 multicore seeds.
    tasks=[([5],[[50,49,40],[0,2,4,6,8],[30,39,28,15,41],[10,43,14,18,22]],[(10,4),(43,1)],4),([5],[[60,59,50],[0,2,4,6,8],[38,49,36,17,51],[10,57,14,53,18,22,26]],[(10,5),(53,2)],4),([2,3],[[36],[0,2,1,3,4],[40,39,27,32,5],[35,12,15,18,21]],[(12,4)],3)]
    for parts,L,specs,s in tasks:
        for fix in [True,False]:
            r=solve(parts,L,specs,s,seconds=4,fix_A=fix);r.update(parts=parts,seed_layers=L,stream_specs=specs,step=s,fix_A=fix);rows.append(r)
            (ROOT/'results'/'affine_lift_discovery.json').write_text(json.dumps(rows,indent=2),encoding='utf-8');print(parts,s,fix,r['status'],r.get('proof'),flush=True)
if __name__=='__main__':main()
