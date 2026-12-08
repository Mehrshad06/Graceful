"""Positive proof controls with intermediate C slopes and crossed streams."""
from pathlib import Path
import json
from affine_strip_certificate import certify,construct
from general_t2 import verify
ROOT=Path(__file__).resolve().parent
def main():
    # n=6, two C6: slopes 3 and 6, D step 3. Previous prefix checker
    # cannot express the intermediate slope 3; this checker proves it.
    c=dict(parts=[3,3],step=3,A=[[6,18]],B=[[0,b] for b in [0,2,4,1,3,5]],C=[[3,7],[6,12],[6,10],[3,6],[3,5],[6,14]],D=[],streams=[dict(start=[0,7],length=[1,0])])
    proof=certify(c);assert proof['all_residues'];checks=0
    for case in proof['cases']:
        for u in list(range(case['u_min'],case['u_min']+60))+[case['u_min']+1000]:
            r=3*u+case['parameter_residue'];L=construct(c,r);assert verify(1,len(L[3]),c['parts'],sum(L,[]));checks+=1
    # A known one-outer formula whose C can lie inside a D progression.
    # Convert an existing proved periodic certificate automatically.
    from odd_cycle_even_outer import seeds
    seed=seeds()[5]
    d=dict(parts=[5],step=5,A=[[5,20],[5,19]],B=[[0,2*b] for b in seed['B_order']],C=seed['C_affine'],D=[[0,1]],streams=[dict(start=[0,11],length=[1,-1])])
    p=certify(d);assert p['all_residues']
    for case in p['cases']:
        for u in range(case['u_min'],case['u_min']+20):
            r=5*u+case['parameter_residue'];L=construct(d,r);assert verify(2,len(L[3]),[5],sum(L,[]));checks+=1
    # This explicit seed has a C inside its D AP. A constant-parameter
    # certificate controls the crossing split as well as the endpoint identity.
    crossed=dict(parts=[5],step=16,A=[[0,a] for a in [40,39,30]],B=[[0,b] for b in [0,2,4,6,8]],C=[[0,c] for c in [16,29,25,24,1]],D=[[0,12]],streams=[dict(start=[0,10],length=[0,2])])
    pc=certify(crossed);assert pc['all_residues']
    bad=json.loads(json.dumps(c));bad['C'][0][1]+=1
    assert not certify(bad)['cases']
    out=dict(checks=checks,failures=0,intermediate_slope_proof=proof,periodic_control=p,crossed_stream_control=pc,corrupted_formula_rejected=True,scope='Exact affine endpoint proof; accepted residue classes are infinite. Rejected templates do not prove graph nongracefulness.')
    (ROOT/'results'/'affine_strip_certificate_validation.json').write_text(json.dumps(out,indent=2),encoding='utf-8');print({'checks':checks,'failures':0,'all_positive_controls':True})
if __name__=='__main__':main()
