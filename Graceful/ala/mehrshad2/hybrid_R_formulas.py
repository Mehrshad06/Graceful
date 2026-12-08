"""Parameter-uniform formulas from the second normalized core template."""
from pathlib import Path
import json
from hybrid_R_core import data
from trade_formulas import canonical_orders
from general_t2 import verify
ROOT=Path(__file__).resolve().parent

def construct(m,k,cert):
    r=cert['r'];n=2*r;h=(r-1)//2;K,H,T,low,high=data(r)
    C=[r*k+K+u for u in range(r)]+[2*r*k+H+2*u for u in range(r)]
    return [[(k+3+j)*n for j in range(m)],list(cert['B_indices']),[C[i] for i in cert['C_indices']],[n+h+r*l for l in range(k)]]

def verify_certificate(cert):
    r=cert['r'];n=2*r;K,H,T,low,high=data(r);bo=cert['B_indices'];co=cert['C_indices']
    assert sorted(bo)==sorted(co)==list(range(n))
    sets=[[],[]];off=0
    for size in cert['parts']:
        for i in range(size):
            for j in [i,(i+1)%size]:
                c=co[off+j];color=c//r;u=c%r
                sets[color].append((K+u if color==0 else H+2*u)-bo[off+i])
        off+=size
    assert off==n and sorted(sets[0])==sorted(low) and sorted(sets[1])==sorted(high)

if __name__=='__main__':
    rows=json.loads((ROOT/'results'/'hybrid_R_core_scan.json').read_text());certs=[];checks=0
    for row in rows:
        for key,es in row['examples'].items():
            parts,bo,co=canonical_orders(row['n'],es);cert=dict(r=row['r'],n=row['n'],parts=parts,B_indices=bo,C_indices=co)
            verify_certificate(cert)
            for m in [1,2,5,17]:
                for k in [1,2,3,7,16,53]:
                    assert verify(m,k,parts,sum(construct(m,k,cert),[]));checks+=1
            certs.append(cert)
    (ROOT/'results'/'hybrid_R_formula_certificates.json').write_text(json.dumps(certs,indent=2),encoding='utf-8')
    result=dict(certificates=len(certs),parameter_checks=checks,all_passed=True,proof='documents/proofs/PROOFS_hybrid_R.md',scope='Each certificate proves every m,k for its fixed core partition. No arbitrary-n existence theorem claimed.')
    (ROOT/'results'/'hybrid_R_formula_validation.json').write_text(json.dumps(result,indent=2),encoding='utf-8')
    print(json.dumps(result,indent=2))
