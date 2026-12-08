from pathlib import Path
from itertools import permutations,combinations
import subprocess,json,time
from general_t2 import verify
from periodic_prefix import certify,construct
ROOT=Path(__file__).resolve().parent
if __name__=='__main__':
    rows=[];n=5;K=20;started=time.monotonic()
    for parts in [(5,),(2,3)]:
        orders=[[0]+list(p) for p in permutations(range(1,5)) if p[0]<p[-1]] if len(parts)==1 else [list(pair)+[i for i in range(5) if i not in pair] for pair in combinations(range(5),2)]
        for g,m in [(2,1),(2,2),(3,1),(3,2),(3,3),(4,1),(4,2),(4,3),(4,4)]:
            found=None;trials=0;counts={}
            for d in [1,3,5,7,9,11]:
                if d in [g*i for i in range(n)]:continue
                for delta in range(max(g*(n-1)+1,d+1),n*(m+4)-m+1):
                    for order in orders:
                        row=json.loads(subprocess.check_output([str(ROOT/'solvers/prefix_AP_D_exact.exe'),str(m),str(K),','.join(map(str,parts)),'0.1','1',str(g),','.join(map(str,order)),str(delta),str(d)],text=True));trials+=1;counts[row['status']]=counts.get(row['status'],0)+1
                        if row['status']!='FOUND':continue
                        assert verify(m,K,parts,row['labels'])
                        values=row['labels'][m+n:m+2*n];C=[[0,c] if c<delta else [n,c-n*K] for c in values]
                        cert=dict(parts=parts,m0=m,B_step=g,B_order=order,D_start=delta,D_fixed=[d],C_affine=C)
                        proof=certify(cert)
                        if proof is None:continue
                        cert['proof']=proof
                        for kk in [proof['k_min'],proof['k_min']+1,proof['k_min']+17]:
                            for mm in [m,m+3*g]:assert verify(mm,kk,parts,sum(construct(cert,mm,kk),[]))
                        found=cert;break
                    if found:break
                if found:break
            result=dict(parts=parts,m0=m,step=g,trials=trials,search_counts=counts,certificate=found,elapsed=time.monotonic()-started);rows.append(result);print(result,flush=True)
            (ROOT/'results'/'n5_prefix_synthesis.json').write_text(json.dumps(rows,indent=2),encoding='utf-8')
