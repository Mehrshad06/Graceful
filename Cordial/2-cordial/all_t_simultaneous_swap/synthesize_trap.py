"""MILP search for deliberately constructed traps; every candidate is recounted exactly."""
from collections import Counter
from pathlib import Path
import json
import time
import numpy as np
from scipy.optimize import Bounds,LinearConstraint,milp
from scipy.sparse import lil_matrix
from local_search import neighbors
from stress import row_target

ROOT=Path(__file__).resolve().parent

def solve(n,t,sign,distance=1,seconds=8):
    row,p,r,target=row_target(n,t)
    h=target-sign*distance
    S=(1<<p)-1;T=(1<<r)-1
    expressions=[]
    def add_expr(entries):
        value=Counter()
        for i,j,coefficient in entries:value[i*n+j]+=sign*coefficient
        expressions.append({key:value for key,value in value.items() if value})
    for b in range(p):
        for b0 in range(p,n):
            add_expr([(b0,c,1) for c in range(r)]+[(b,c,-1) for c in range(r)])
    for c in range(r):
        for c0 in range(r,n):
            add_expr([(b,c0,1) for b in range(p)]+[(b,c,-1) for b in range(p)])
    for b in range(p):
        for b0 in range(p,n):
            for c in range(r):
                for c0 in range(r,n):
                    add_expr([(b0,j,1) for j in range(r)]+[(b,j,-1) for j in range(r)]+
                             [(i,c0,1) for i in range(p)]+[(i,c,-1) for i in range(p)]+
                             [(b0,c0,1),(b,c,1),(b0,c,-1),(b,c0,-1)])
    variables=n*n+len(expressions)
    size=2*n+1+2*len(expressions)
    matrix=lil_matrix((size,variables),dtype=float)
    lower=np.full(size,-np.inf);upper=np.full(size,np.inf)
    for i in range(n):
        for j in range(n):matrix[i,i*n+j]=1;matrix[n+j,i*n+j]=1
        lower[i]=upper[i]=lower[n+i]=upper[n+i]=t
    for i in range(p):
        for j in range(r):matrix[2*n,i*n+j]=1
    lower[2*n]=upper[2*n]=h
    big=4*t+4+2*distance
    for index,expression in enumerate(expressions):
        a=2*n+1+2*index;b=a+1
        for key,value in expression.items():matrix[a,key]=matrix[b,key]=value
        matrix[a,n*n+index]=matrix[b,n*n+index]=-big
        upper[a]=0;lower[b]=2*distance-big
    start=time.time()
    result=milp(np.zeros(variables),integrality=np.ones(variables),bounds=Bounds(0,1),
                constraints=LinearConstraint(matrix.tocsr(),lower,upper),
                options={'time_limit':seconds,'mip_rel_gap':0.0})
    record={'n':n,'t':t,'row':row,'p':p,'r':r,'hstar':target,'h':h,'sign':sign,
            'distance':distance,'solver_status':int(result.status),'message':result.message,'seconds':time.time()-start}
    if result.x is not None:
        bits=np.rint(result.x[:n*n]).astype(int)
        rows=[sum(int(bits[i*n+j])<<j for j in range(n)) for i in range(n)]
        assert all(x.bit_count()==t for x in rows)
        assert all(sum(x>>j&1 for x in rows)==t for j in range(n))
        assert sum((rows[i]&T).bit_count() for i in range(p))==h
        assert all(abs(h+change-target)>=distance for _,_,change,_ in neighbors(rows,S,T))
        record.update({'rows':rows,'S':S,'T':T,'exact_local_check':'PASS'})
    return record

def main():
    records=[]
    for n in range(6,15):
        for t in range(2,n//2+1):
            for sign in (1,-1):
                record=solve(n,t,sign)
                records.append(record)
                print(json.dumps(record),flush=True)
                (ROOT/'synthesis_results.json').write_text(json.dumps({'records':records},indent=2),encoding='utf-8')
                if 'rows' in record:return

if __name__=='__main__':main()
