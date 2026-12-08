from pathlib import Path
from itertools import permutations,combinations
import subprocess,json,time,gzip
from periodic_prefix import certify,construct
from general_t2 import verify
ROOT=Path(__file__).resolve().parent
if __name__=='__main__':
    groups=[];K=20;n=5;start=time.monotonic()
    for E in [0,1]:
        for parts in [(5,),(2,3)]:
            orders=[[0]+list(p) for p in permutations(range(1,5)) if p[0]<p[-1]] if len(parts)==1 else [list(pair)+[i for i in range(5) if i not in pair] for pair in combinations(range(5),2)]
            for g,m in [(2,1),(2,2)]:
                cases=[];lines=[]
                for delta in range(g*(n-1)+1,n*(m+E+3)):
                    prefixes=[[]] if E==0 else [[d] for d in range(1,delta) if d not in [g*i for i in range(n)]]
                    for prefix in prefixes:
                        for slope in [0,n]:
                            for a in range(m-1,n*(m+E+2)+1):
                                A=[[slope,a-j] for j in range(m)];vals=[s*K+c for s,c in A]
                                if len(set(vals+prefix+[g*i for i in range(n)]))!=m+E+n:continue
                                for order in orders:
                                    cert=dict(parts=parts,m0=m,B_step=g,B_order=order,D_start=delta,D_fixed=prefix,A_affine=A);cases.append(cert)
                                    lines.append(' '.join([str(m),str(K),','.join(map(str,parts)),'0.03','1',str(g),','.join(map(str,order)),str(delta),','.join(map(str,prefix)) or '-',','.join(map(str,vals))]))
                result=subprocess.run([str(ROOT/'solvers/free_A_prefix_batch.exe')],input='\n'.join(lines)+'\n',capture_output=True,text=True,check=True);outputs=result.stdout.splitlines();assert len(outputs)==len(cases)
                name=f'n5_free_A_E{E}_m{m}_parts'+('-'.join(map(str,parts)))
                (ROOT/'results'/(name+'_raw.jsonl.gz')).write_bytes(gzip.compress(result.stdout.encode()));(ROOT/'results'/(name+'_inputs.json.gz')).write_bytes(gzip.compress(json.dumps(cases,separators=(',',':')).encode()))
                found=[];counts={}
                for cert,line in zip(cases,outputs):
                    row=json.loads(line);counts[row['status']]=counts.get(row['status'],0)+1
                    if row['status']!='FOUND':continue
                    assert verify(m,K,parts,row['labels']);C=row['labels'][m+n:m+2*n];cert['C_affine']=[[0,c] if c<cert['D_start'] else [n,c-n*K] for c in C]
                    proof=certify(cert)
                    if proof is None:continue
                    cert['proof']=proof
                    for k in [proof['k_min'],proof['k_min']+1,proof['k_min']+31]:
                        for mm in [m,m+4*g]:assert verify(mm,k,parts,sum(construct(cert,mm,k),[]))
                    found.append(cert)
                group=dict(exception_count=E,parts=parts,m0=m,step=g,cases=len(cases),statuses=counts,certificates=found,elapsed=time.monotonic()-start);groups.append(group)
                print({key:val for key,val in group.items() if key!='certificates'},'first_certificate',found[:1],flush=True)
                (ROOT/'results'/'n5_free_A_synthesis.json').write_text(json.dumps(groups,indent=2),encoding='utf-8')
