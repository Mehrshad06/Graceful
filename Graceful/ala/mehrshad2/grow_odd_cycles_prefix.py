"""Search larger odd cycles with an AP B SET, not a fixed B order.
B_0=0 is justified only for these connected, B-transitive cycle cores.
Every accepted infinite family requires the finite algebraic certificate.
"""
from pathlib import Path
from collections import Counter
import subprocess,json,gzip,time
from periodic_prefix import certify,construct
from general_t2 import verify
ROOT=Path(__file__).resolve().parent
if __name__=='__main__':
    records=[];K=20;start=time.monotonic()
    for n in [7,9,13,15,17,19,21,23,25,27,29,31]:
        cases=[];lines=[]
        for delta in [2*n+1,2*n+3,2*n-1]:
            for d in sorted(set([1,3,5,n-2])):
                cases.append(dict(D_start=delta,D_fixed=[d]))
                lines.append(' '.join(['2',str(K),str(n),'0.4','1','2',','.join(map(str,range(n))),str(delta),str(d)]))
        output=subprocess.run([str(ROOT/'solvers/variable_B_prefix_batch.exe')],input='\n'.join(lines)+'\n',capture_output=True,text=True,check=True).stdout
        trials=[json.loads(x) for x in output.splitlines()];assert len(trials)==len(cases);certs=[]
        for case,row in zip(cases,trials):
            if row['status']!='FOUND':continue
            assert verify(2,K,[n],row['labels']);B=row['labels'][2:2+n];C=row['labels'][2+n:2+2*n]
            cert=dict(parts=[n],m0=2,B_step=2,B_order=[x//2 for x in B],D_start=case['D_start'],D_fixed=case['D_fixed'],C_affine=[[0,x] if x<case['D_start'] else [n,x-n*K] for x in C]);proof=certify(cert)
            if proof is None:continue
            cert['proof']=proof
            for kk in [proof['k_min'],proof['k_min']+1,proof['k_min']+49]:
                for mm in [2,8,30]:assert verify(mm,kk,[n],sum(construct(cert,mm,kk),[]))
            certs.append(cert)
        record=dict(n=n,parameters=cases,trials=trials,certificates=certs,elapsed=time.monotonic()-start);records.append(record)
        print(dict(n=n,statuses=dict(Counter(x['status'] for x in trials)),certificate_count=len(certs),first_certificate=certs[:1],elapsed=record['elapsed']),flush=True)
        (ROOT/'results'/'larger_odd_cycles_variable_B.json.gz').write_bytes(gzip.compress(json.dumps(records,separators=(',',':')).encode()))
