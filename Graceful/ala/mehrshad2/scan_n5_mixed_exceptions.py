"""Mix low constants and high affine exceptional D vertices.
This is suggested by actual fixed-B witnesses, not interpolation alone.
"""
from pathlib import Path
from itertools import permutations,combinations
import subprocess,json,time,gzip
from periodic_prefix import certify,construct
from general_t2 import verify
ROOT=Path(__file__).resolve().parent
if __name__=='__main__':
    groups=[];n=5;K=21;E=3;m=1;start=time.monotonic()
    for parts in [(5,),(2,3)]:
        orders=[[0]+list(p) for p in permutations(range(1,5)) if p[0]<p[-1]] if len(parts)==1 else [list(pair)+[i for i in range(5) if i not in pair] for pair in combinations(range(5),2)]
        for highcount in [1,2]:
            cases=[];lines=[]
            for lows in combinations(range(10,25,2),E-highcount):
                for highs in combinations(range(-5,15,2),highcount):
                    prefix=[[0,d] for d in lows]+[[n,c] for c in highs];values=[a*K+c for a,c in prefix]
                    for delta in range(9,n*(m+E+3)-m+1):
                        for order in orders:
                            cert=dict(parts=parts,m0=m,B_step=2,B_order=order,D_start=delta,D_affine=prefix);cases.append(cert)
                            lines.append(' '.join([str(m),str(K),','.join(map(str,parts)),'0.03','1','2',','.join(map(str,order)),str(delta),','.join(map(str,values))]))
            result=subprocess.run([str(ROOT/'solvers/prefix_batch.exe')],input='\n'.join(lines)+'\n',capture_output=True,text=True,check=True);outputs=result.stdout.splitlines();assert len(outputs)==len(cases)
            name=f'n5_mixed_exceptions_high{highcount}_parts'+('-'.join(map(str,parts)))
            (ROOT/'results'/(name+'_raw.jsonl.gz')).write_bytes(gzip.compress(result.stdout.encode()));(ROOT/'results'/(name+'_inputs.json.gz')).write_bytes(gzip.compress(json.dumps(cases,separators=(',',':')).encode()))
            found=[];counts={}
            for cert,line in zip(cases,outputs):
                row=json.loads(line);counts[row['status']]=counts.get(row['status'],0)+1
                if row['status']!='FOUND':continue
                assert verify(m,K,parts,row['labels']);C=row['labels'][m+n:m+2*n];cert['C_affine']=[[0,c] if c<cert['D_start'] else [n,c-n*K] for c in C];proof=certify(cert)
                if proof is None:continue
                cert['proof']=proof
                for k in [proof['k_min'],proof['k_min']+1,proof['k_min']+19]:
                    for mm in [m,m+8]:assert verify(mm,k,parts,sum(construct(cert,mm,k),[]))
                found.append(cert)
            group=dict(parts=parts,m0=m,high_exceptions=highcount,cases=len(cases),statuses=counts,certificates=found,elapsed=time.monotonic()-start);groups.append(group)
            print({key:val for key,val in group.items() if key!='certificates'},'first_certificate',found[:1],flush=True)
            (ROOT/'results'/'n5_mixed_exceptions_synthesis.json').write_text(json.dumps(groups,indent=2),encoding='utf-8')
