from pathlib import Path
from itertools import permutations,combinations
import subprocess,json
from general_t2 import verify
ROOT=Path(__file__).resolve().parent

def certify(n,m,g,order,delta,C):
    # C entries are [slope,constant], slope either zero or n.
    starts=[delta-c if slope==0 else n+c-delta for slope,c in C]
    if min(starts)<1 or len({(a-1)%n for a in starts})!=n:return False
    low=[];high=[]
    for a in starts:
        r=(a-1)%n+1;t=(a-r)//n
        if not 0<=t<=m+2:return False
        low.extend(r+n*j for j in range(t));high.extend(r+n*j for j in range(t,m+2))
    fixed=[];affine=[];B=[g*i for i in order];off=0
    for size in certify.parts:
        for i in range(size):
            for j in [i,(i+1)%size]:
                slope,c=C[off+j];b=B[off+i]
                (affine if slope else fixed).append(c-b if slope else abs(c-b))
        off+=size
    affine.extend(n*(m+2)-a-b for a in range(m) for b in B)
    return sorted(fixed)==sorted(low) and sorted(affine)==sorted(high)

if __name__=='__main__':
    rows=[];n=5;K=20
    for parts in [(5,),(2,3)]:
        if len(parts)==1:orders=[[0]+list(p) for p in permutations(range(1,5)) if p[0]<p[-1]]
        else:orders=[list(pair)+[i for i in range(5) if i not in pair] for pair in combinations(range(5),2)]
        for g,m in [(1,1),(2,1),(2,2),(3,1),(3,2),(3,3),(4,1),(4,2),(4,3),(4,4)]:
            found=None;trials=0
            for delta in range(g*(n-1)+1,n*(m+3)-m+1):
                for order in orders:
                    result=json.loads(subprocess.check_output([str(ROOT/'solvers/periodic_AP_D_exact.exe'),str(m),str(K),','.join(map(str,parts)),'0.15','1',str(g),','.join(map(str,order)),str(delta)],text=True));trials+=1
                    if result['status']!='FOUND':continue
                    assert verify(m,K,parts,result['labels'])
                    values=result['labels'][m+n:m+2*n];C=[[0,c] if c<delta else [n,c-n*K] for c in values]
                    certify.parts=parts
                    if not certify(n,m,g,order,delta,C):continue
                    found=dict(parts=parts,m0=m,B_step=g,B_order=order,D_start=delta,C_affine=C,verified_affine_edge_identity=True,discovery_k=K,discovery_labels=result['labels']);break
                if found:break
            row=dict(parts=parts,m0=m,B_step=g,trials=trials,status='CERTIFICATE' if found else 'NO_CERTIFICATE_IN_RESTRICTED_SEARCH',certificate=found);rows.append(row);print(row,flush=True)
            (ROOT/'results'/'n5_periodic_synthesis.json').write_text(json.dumps(rows,indent=2),encoding='utf-8')
