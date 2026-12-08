"""Complete n=6 family, including the former fixed-R exception 2C6."""
from pathlib import Path
import json
from general_t2 import verify,partitions
from trade_formulas import construct as trade_construct
from replication import is_alpha
ROOT=Path(__file__).resolve().parent

def two_C6(m,k):
    if m<1 or k<1:raise ValueError('positive outer parameters')
    return [[6*(k+3+j) for j in range(m)],[0,2,4,1,3,5],
            [3*k+7,6*k+12,6*k+10,3*k+6,3*k+5,6*k+14],
            [7+3*l for l in range(k)]]

def construct(m,k,parts):
    parts=tuple(sorted(parts))
    if parts==(3,3):return two_C6(m,k)
    certs=json.loads((ROOT/'results'/'R_trade_formula_certificates.json').read_text())
    for cert in certs:
        if cert['n']==6 and tuple(cert['parts'])==parts:return trade_construct(m,k,cert)
    raise ValueError('not an n=6 core partition')

if __name__=='__main__':
    checks=0;examples=[]
    for parts in partitions(6):
        for m in range(1,51):
            for k in range(1,71):
                L=construct(m,k,parts);assert verify(m,k,parts,sum(L,[]));checks+=1
                assert is_alpha(L) and max(L[0])==6*(m+k+2) and min(L[2])-max(L[1])>=2
                if m in [1,3] and k in [1,3]:examples.append(dict(m=m,n=6,k=k,parts=parts,labels=L))
    result=dict(checks=checks,failures=0,all_seeds_eligible_for_odd_lifts=True,theorem='For n=6 all four simple 2-regular bipartite core types and every positive m,k have explicit graceful labelings.',proof='documents/proofs/PROOFS_n6_all_cores.md')
    (ROOT/'results'/'n6_all_cores_validation.json').write_text(json.dumps(result,indent=2),encoding='utf-8')
    (ROOT/'results'/'n6_all_cores_examples.json').write_text(json.dumps(examples,indent=2),encoding='utf-8')
    print(json.dumps(result,indent=2))
