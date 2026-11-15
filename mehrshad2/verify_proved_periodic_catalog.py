"""Independent integer checks, source-free construction, full per-core reversal."""
import json,time
from pathlib import Path
from collections import Counter
from general_t2 import verify,partitions
from periodic_prefix import certify,construct
from proved_periodic_formulas import catalog,reverse_components,construct as dispatch,UnprovedCase
ROOT=Path(__file__).resolve().parent
def main():
    start=time.monotonic();checks=0;rows=[]
    for c in catalog():
        proof=certify(c);assert proof==c['proof']
        km=proof['k_min'];m0=c['m0'];g=c['B_step'];parts=c['parts']
        for m in [m0+i*g for i in range(12)]:
            for k in list(range(km,km+24))+[km+83,km+1000]:
                L=construct(c,m,k);assert verify(m,k,parts,sum(L,[]))
                assert verify(k,m,parts,sum(reverse_components(L,parts),[]));checks+=2
        bad=json.loads(json.dumps(c));bad['C_affine'][0][1]+=1
        assert certify(bad) is None
        rows.append(dict(parts=parts,m0=m0,m_step=g,k_min=km,checks=12*26*2))
    # Include the m=1/k=1 fallback and mixed-core reversal in dispatch checks.
    for n in [5,7,9,11,13,15,17,19]:
        for parts in partitions(n):
            for m,k in [(1,1),(1,9),(9,1),(2,1),(1,2),(2,2),(2,7),(7,2),(10,13),(13,10),(3,3)]:
                try:L=dispatch(m,k,parts)
                except UnprovedCase:continue
                assert verify(m,k,parts,sum(L,[]));checks+=1
    result=dict(certificates=len(rows),checks=checks,corruptions_rejected=len(rows),failures=0,seconds=time.monotonic()-start,ranges=rows,scope='Infinite ranges proved by exact finite identities in PROOFS_periodic_certificates.md; numerical checks are additional. No graph-negative classification.')
    (ROOT/'results'/'proved_periodic_catalog_validation.json').write_text(json.dumps(result,indent=2),encoding='utf-8');print({k:v for k,v in result.items() if k!='ranges'})
if __name__=='__main__':main()
