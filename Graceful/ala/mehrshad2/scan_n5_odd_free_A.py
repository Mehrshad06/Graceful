from pathlib import Path
from itertools import permutations,combinations
import subprocess,json,time,gzip
from periodic_multi import certify,construct
from general_t2 import verify
ROOT=Path(__file__).resolve().parent
if __name__=='__main__':
    groups=[];T=20;n=5;m=1;g=2;E=1;k=41;Q=20;start=time.monotonic()
    for parts in [(5,),(2,3)]:
        orders=[[0]+list(p) for p in permutations(range(1,5)) if p[0]<p[-1]] if len(parts)==1 else [list(pair)+[i for i in range(5) if i not in pair] for pair in combinations(range(5),2)]
        cases=[];lines=[]
        for gap in [1,3,7,9]:
            for delta in range(9,Q+10-gap):
                for d in range(1,min(delta,16),2):
                    for slope in [0,10]:
                        for a in (range(9,30,2) if slope==0 else range(-9,20,2)):
                            if slope==0 and a==d:continue
                            for order in orders:
                                cert=dict(parts=parts,m0=m,B_step=g,B_order=order,D_offsets=[delta,delta+gap],D_fixed=[d],A_affine=[[slope,a]]);cases.append(cert)
                                lines.append(' '.join(['1','41',','.join(map(str,parts)),'0.02','1','2',','.join(map(str,order)),f'{delta},{delta+gap}',str(d),str(slope*T+a),'20']))
        result=subprocess.run([str(ROOT/'solvers/multi_D_batch.exe')],input='\n'.join(lines)+'\n',capture_output=True,text=True,check=True);outputs=result.stdout.splitlines();assert len(outputs)==len(cases)
        name='n5_odd_free_A_parts'+('-'.join(map(str,parts)))
        (ROOT/'results'/(name+'_raw.jsonl.gz')).write_bytes(gzip.compress(result.stdout.encode()));(ROOT/'results'/(name+'_inputs.json.gz')).write_bytes(gzip.compress(json.dumps(cases,separators=(',',':')).encode()))
        found=[];counts={}
        for cert,line in zip(cases,outputs):
            row=json.loads(line);counts[row['status']]=counts.get(row['status'],0)+1
            if row['status']!='FOUND':continue
            assert verify(m,k,parts,row['labels']);C=row['labels'][m+n:m+2*n];cert['C_affine']=[[0,c] if c<min(cert['D_offsets']) else [10,c-10*T] for c in C];proof=certify(cert)
            if proof is None:continue
            cert['proof']=proof
            for tt in [proof['t_min'],proof['t_min']+1,proof['t_min']+31]:
                for mm in [1,9]:assert verify(mm,1+2*tt,parts,sum(construct(cert,mm,1+2*tt),[]))
            found.append(cert)
        group=dict(parts=parts,m0=m,step=g,cases=len(cases),statuses=counts,certificates=found,elapsed=time.monotonic()-start);groups.append(group)
        print({key:val for key,val in group.items() if key!='certificates'},'first_certificate',found[:1],flush=True)
        (ROOT/'results'/'n5_odd_free_A_synthesis.json').write_text(json.dumps(groups,indent=2),encoding='utf-8')
