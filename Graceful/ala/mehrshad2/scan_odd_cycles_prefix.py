from pathlib import Path
import json,subprocess,gzip,time
from periodic_prefix import certify,construct
from general_t2 import verify
ROOT=Path(__file__).resolve().parent
if __name__=='__main__':
    rows=[];start=time.monotonic()
    for n in range(3,32,2):
        K=20;m=2;orders=[list(range(n)),[(2*i)%n for i in range(n)]];found=[];trials=[]
        for delta in [2*n+1,2*n-1,2*n+3]:
            for d in range(1,min(2*n,10),2):
                for order in orders:
                    args=[str(ROOT/'solvers/prefix_AP_D_exact.exe'),'2',str(K),str(n),'0.05','1','2',','.join(map(str,order)),str(delta),str(d)]
                    row=json.loads(subprocess.check_output(args,text=True));trials.append(dict(D_start=delta,D_fixed=[d],B_order=order,result=row))
                    if row['status']!='FOUND':continue
                    assert verify(m,K,[n],row['labels']);vals=row['labels'][m+n:m+2*n]
                    cert=dict(parts=[n],m0=m,B_step=2,B_order=order,D_start=delta,D_fixed=[d],C_affine=[[0,c] if c<delta else [n,c-n*K] for c in vals]);proof=certify(cert)
                    if proof:
                        cert['proof']=proof
                        for kk in [proof['k_min'],proof['k_min']+17]:assert verify(6,kk,[n],sum(construct(cert,6,kk),[]))
                        found.append(cert)
        record=dict(n=n,certificates=found,trials=trials,elapsed=time.monotonic()-start);rows.append(record)
        print(dict(n=n,certificate_count=len(found),first=found[:1],elapsed=record['elapsed']),flush=True)
        (ROOT/'results'/'odd_cycles_prefix_scan.json.gz').write_bytes(gzip.compress(json.dumps(rows).encode()))
