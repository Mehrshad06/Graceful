from pathlib import Path
from copy import deepcopy
import json
from periodic_prefix import certify,construct
from periodic_multi import certify as certify_multi,construct as construct_multi
from general_t2 import verify
from odd_cycle_even_outer import seeds,construct as even_outer,UnprovedCase
ROOT=Path(__file__).resolve().parent

def convert(cert):
    c=deepcopy(cert);n=sum(c['parts']);prefix=c.get('D_affine',[[0,d] for d in c.get('D_fixed',[])]);E=len(prefix)
    c['D_offsets']=[c.pop('D_start')];c['D_affine']=[[a,b+a*E] for a,b in prefix]
    c['C_affine']=[[a,b+a*E] for a,b in c['C_affine']]
    if 'A_affine' in c:c['A_affine']=[[a,b+a*E] for a,b in c['A_affine']]
    return c

if __name__=='__main__':
    certs=[dict(parts=[3],m0=1,B_step=2,B_order=[0,1,2],D_start=7,D_fixed=[],C_affine=[[0,1],[3,8],[3,6]]),dict(parts=[3],m0=2,B_step=2,B_order=[0,1,2],D_start=7,D_fixed=[3],C_affine=[[3,5],[3,6],[0,1]])]+list(seeds().values())
    checks=0;negative_checks=0;reports=[]
    for cert in certs:
        proof=certify(cert);assert proof is not None;multi=convert(cert);p2=certify_multi(multi);assert p2 is not None
        assert p2['k_min']==proof['k_min']
        for a in [0,1,4,13]:
            m=cert['m0']+a*cert['B_step']
            for k in [proof['k_min'],proof['k_min']+1,proof['k_min']+2,proof['k_min']+17,proof['k_min']+51]:
                L=construct(cert,m,k);assert L==construct_multi(multi,m,k);assert verify(m,k,cert['parts'],sum(L,[]));checks+=1
        for kind in ['duplicate_C','duplicate_B','outside_bound']:
            bad=deepcopy(cert)
            if kind=='duplicate_C':bad['C_affine'][1]=list(bad['C_affine'][0])
            elif kind=='duplicate_B':bad['B_order'][1]=bad['B_order'][0]
            else:bad['C_affine'][1]=[sum(cert['parts']),10000]
            assert certify(bad) is None;negative_checks+=1
        reports.append(dict(n=sum(cert['parts']),m0=cert['m0'],proof=proof))
    dispatch=0
    for n in [5,11]:
        for m in range(1,31):
            for k in range(1,31):
                if m%2 and k%2 and min(m,k)>1:
                    try:even_outer(m,n,k)
                    except UnprovedCase:pass
                    else:raise AssertionError('unproved case was classified')
                    continue
                assert verify(m,k,[n],sum(even_outer(m,n,k),[]));dispatch+=1
    out=dict(certificates=len(certs),parameter_checks=checks,corruption_checks=negative_checks,complete_dispatch_graph_checks=dispatch,certificates_summary=reports,all_passed=True,full_goal_complete=False,proof='documents/proofs/PROOFS_periodic_certificates.md')
    (ROOT/'results'/'periodic_certificate_verification.json').write_text(json.dumps(out,indent=2),encoding='utf-8');(ROOT/'results'/'odd_cycle_even_outer_certificates.json').write_text(json.dumps(seeds(),indent=2),encoding='utf-8');print(json.dumps(out,indent=2))
