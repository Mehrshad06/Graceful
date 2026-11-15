"""Prove the synthesis method can recover different known infinite families."""
import json
from affine_lift_milp import solve,ROOT
from affine_strip_certificate import construct
from general_t2 import verify
def main():
    tasks=[([3,3],[[24],[0,2,4,1,3,5],[10,18,16,9,8,20],[7]],[(7,1)],3,True),([5],[[15],[8,16,17,12,6],[0,4,3,2,1],[20]],[(20,1)],5,False)]
    rows=[];checks=0
    for parts,L,sp,s,fix_A in tasks:
        r=solve(parts,L,sp,s,seconds=3,fix_A=fix_A)
        assert r['status']=='CERTIFIED_AFFINE_LIFT' and r['proof']['all_residues']
        for case in r['proof']['cases']:
            for j in list(range(30))+[1000]:
                t=case['parameter_min']+s*j;new=construct(r['candidate'],t)
                assert verify(len(new[0]),len(new[3]),parts,sum(new,[]));checks+=1
        rows.append(r)
    out=dict(checks=checks,failures=0,controls=rows)
    (ROOT/'results'/'affine_lift_controls_validation.json').write_text(json.dumps(out,indent=2),encoding='utf-8');print(dict(checks=checks,failures=0,variables=[r['variables'] for r in rows]))
if __name__=='__main__':main()
