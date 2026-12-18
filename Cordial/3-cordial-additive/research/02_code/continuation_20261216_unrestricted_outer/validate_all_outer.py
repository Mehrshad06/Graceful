from pathlib import Path
import json,random
from certify_all_outer import certify,lift
from validate_universal import random_core
from exact_ala import verify

def run():
    rng=random.Random(2026121602);results=[];certificates=[];all_certificates=[];walks=0
    parameters=[(11,t)for t in[4,5,6,7]for _ in range(12)]+[(12,t)for t in[4,5,6,7,8]for _ in range(4)]+[(13,t)for t in[4,5,6,7,8,9]for _ in range(3)]+[(n,t)for n,t in[(18,4),(18,9),(24,7),(24,12),(30,8),(30,15),(45,20),(60,27)]]
    for n,t in parameters:
        inp={'adjacency':random_core(n,t,rng)};out=certify(inp,2000000,0)
        results.append({'n':n,'t':t,'status':out['status'],'core_nodes':out['core_search'].get('nodes',0)})
        if out['status']=='ALL_OUTER_CERTIFIED':
            all_certificates.append(out)
            for seed in out['seeds']:verify(inp['adjacency'],seed['witness']);walks+=1
            for m,k in[(4,7),(10,11),(23,17)]:assert lift(out,m,k)['status']=='YES';walks+=1
            if n==11 and not any(x['t']==t for x in certificates):certificates.append(out)
    # Prove the exact fallback is exercised, independently of fast criteria.
    tiny=certify({'adjacency':[[0,1],[0,1]]},0,None,True);assert tiny['status']=='ALL_OUTER_CERTIFIED';assert all(s['method']=='COMPLETE_FINITE_DECISION'for s in tiny['seeds'])
    # Direct fallback on a tiny input is independently checked in exact_ala tests;
    # here disabling all computation must leave generic unsolved input UNKNOWN.
    unknown=certify({'adjacency':[[(i+j)%11 for j in range(4)]for i in range(11)]},0,0)
    assert unknown['status']=='UNKNOWN'and unknown['missing_bases']
    out={'status':'PASS','cores':len(results),'all_outer_certified':sum(r['status']=='ALL_OUTER_CERTIFIED'for r in results),'unknown':sum(r['status']=='UNKNOWN'for r in results),'independent_seed_and_lift_walks':walks,'seed':2026121602,'cases':results}
    here=Path(__file__).parent;(here/'all_outer_validation.json').write_text(json.dumps(out,indent=2));(here/'all_outer_n11_certificates.json').write_text(json.dumps(certificates,indent=2));(here/'all_outer_certificates.json').write_text(json.dumps(all_certificates,indent=2));print(json.dumps({k:v for k,v in out.items()if k!='cases'}))
if __name__=='__main__':run()
