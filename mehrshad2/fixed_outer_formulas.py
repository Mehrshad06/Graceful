"""Fixed-k seeds imply explicit formulas for infinitely many m."""
from pathlib import Path
import json,gzip
from general_t2 import verify
from proved_periodic_formulas import reverse_components,UnprovedCase
ROOT=Path(__file__).resolve().parent
PATH=ROOT/'results'/'proved_fixed_outer_catalog.json'
def freeze():
    best={}
    for name in ['n5_outer_strip_seeds.json.gz','n5_free_A_outer_seeds.json.gz','odd_outer_fixed_seeds.json','custom_outer_n5_seeds.json','fixed_frontier_seeds.json','multicore_fixed_frontier_seeds.json','frontier_nov15.json','pysr_stage_frontier_seeds.json']:
        p=ROOT/'results'/name
        if not p.exists():continue
        rows=json.loads(gzip.open(p,'rt').read() if name.endswith('.gz') else p.read_text())
        for r in rows:
            if not r.get('seed'):continue
            s=r['seed'];m=r['m0'];k=r['k'];parts=r['parts'];n=sum(parts);g=r['B_step'];flat=s['labels']
            assert verify(m,k,parts,flat)
            L=[flat[:m],flat[m:m+n],flat[m+n:m+2*n],flat[m+2*n:]]
            assert sorted(L[1])==list(range(0,g*n,g))
            c=dict(parts=parts,m0=m,k=k,B_step=g,layers=L,source=name)
            key=(tuple(parts),k,g,m%g)
            if key not in best or m<best[key]['m0']:best[key]=c
    cs=sorted(best.values(),key=lambda c:(c['parts'],c['k'],c['B_step'],c['m0']))
    PATH.write_text(json.dumps(cs,indent=2),encoding='utf-8');return cs
def construct_seed(c,m):
    g=c['B_step'];m0=c['m0'];n=sum(c['parts']);k=c['k'];q0=n*(m0+k+2)
    if m<m0 or (m-m0)%g:raise ValueError('outer size outside this seed range')
    A,B,C,D=[list(x) for x in c['layers']]
    A.extend(q0+v*g*n-e for v in range(1,(m-m0)//g+1) for e in range(g))
    return [A,B,C,D]
def construct(m,k,parts):
    for c in json.loads(PATH.read_text()):
        if c['parts']!=list(parts):continue
        if k==c['k']:
            try:return construct_seed(c,m)
            except ValueError:pass
        if m==c['k']:
            try:return reverse_components(construct_seed(c,k),parts)
            except ValueError:pass
    raise UnprovedCase('No fixed-outer certificate covers this case.')
def main():
    cs=freeze();checks=0
    for c in cs:
        for a in list(range(25))+[100,1000]:
            m=c['m0']+a*c['B_step'];k=c['k'];L=construct_seed(c,m)
            assert verify(m,k,c['parts'],sum(L,[]))
            assert verify(k,m,c['parts'],sum(reverse_components(L,c['parts']),[]));checks+=2
    out=dict(certificates=len(cs),checks=checks,failures=0,all_m_proof='PROOFS_periodic_certificates.md Section 4',scope='One fixed outer size per seed, infinitely many values of the other size; no graph-negative claims.')
    (ROOT/'results'/'fixed_outer_catalog_validation.json').write_text(json.dumps(out,indent=2),encoding='utf-8');print(out)
if __name__=='__main__':main()
