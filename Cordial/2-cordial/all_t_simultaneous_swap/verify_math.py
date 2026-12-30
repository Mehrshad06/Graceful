"""Independent exact formula, congruence and complement-target checks."""
from collections import Counter
from fractions import Fraction
from itertools import combinations
from pathlib import Path
import json
import random
from local_search import neighbors,mask,row_target

ROOT=Path(__file__).resolve().parent
RNG=random.Random(2026123104)

def hcount(rows,S,T):return sum((row&T).bit_count() for i,row in enumerate(rows) if S>>i&1)

def main():
    inputs=json.loads((ROOT/'inputs.json').read_text(encoding='utf-8'))['records']
    counts=Counter()
    for item in inputs:
        rows=item['rows'];n=item['n'];t=item['t'];p=item['p'];r=item['r']
        S=mask(RNG.sample(range(n),p));T=mask(RNG.sample(range(n),r));h=hcount(rows,S,T)
        rb=[(row&T).bit_count() for row in rows]
        sc=[sum(row>>j&1 for i,row in enumerate(rows) if S>>i&1) for j in range(n)]
        assert sum(rb)==r*t and sum(sc)==p*t
        sumB=sum(rb[b0]-rb[b1] for b1 in range(n) if S>>b1&1 for b0 in range(n) if not S>>b0&1)
        sumC=sum(sc[c0]-sc[c1] for c1 in range(n) if T>>c1&1 for c0 in range(n) if not T>>c0&1)
        assert sumB==sumC==p*r*t-n*h
        options=list(neighbors(rows,S,T))
        for newS,newT,change,kind in RNG.sample(options,min(24,len(options))):
            assert hcount(rows,newS,newT)-h==change
            counts['direct_move_formula_checks']+=1
        for modulus in range(2,t+1):
            if len({value%modulus for value in rb})!=1:continue
            columns=[mask(i for i,row in enumerate(rows) if row>>j&1) for j in range(n)]
            for c in range(n):
                if not T>>c&1:continue
                for d in range(n):
                    if T>>d&1 or columns[c]==columns[d]:continue
                    nextT=T^(1<<c)^(1<<d)
                    residues={(row&nextT).bit_count()%modulus for row in rows}
                    if 2*t<n:
                        assert len(residues)>1
                        counts['strict_congruence_break_checks']+=1
        counts['row_column_average_identities']+=1
    # The strict inequality 2t<n cannot be weakened to 2t<=n for modulus two.
    rows=[15]*4+[240]*4;T=15;Tnew=T^1^16
    assert {((row&T).bit_count()%2) for row in rows}=={0}
    assert {((row&Tnew).bit_count()%2) for row in rows}=={1}
    boundary={'n':8,'t':4,'rows':rows,'T':T,'T_after':Tnew,'modulus':2}
    # Check the sufficient row transformation for every possible parameter parity.
    for n in range(2,81):
        for t in range(n+1):
            name,p,r,h=row_target(n,t)
            u,v,g=2*p-n,2*r-n,2*t*(p+r)-4*h-n*t
            flip=name=='S' or (name=='Q' and g==-1)
            if flip:u,g=-u,-g
            gc=-u*v-g
            expected={'P':'P','R':'R','S':'Q','T':'Q'}.get(name,'T' if not flip else 'S')
            targets={'P':[(0,0,0)],'R':[(0,-2,0)],'Q':[(1,-1,1),(1,-1,-1)],
                     'S':[(-1,-1,-2)],'T':[(1,-1,0)]}
            assert (u,v,gc) in targets[expected]
            counts['complement_row_checks']+=1
    # Verify the corrected quintic variance inequalities with exact fractions.
    bound_table=[]
    for n in range(5,101):
        for r in sorted({n//2,max(0,n//2-1)}):
            average_phi=Fraction(5*r,1)+Fraction(20*r*(r-1),n-1)
            expected_w2=4*average_phi-100*r+25*n
            lower=Fraction(5*n-expected_w2,4)
            if r==n//2:
                assert lower==(Fraction(5*n,n-1) if n%2==0 else Fraction(5))
            elif n%2==0:
                assert lower==5-Fraction(15,n-1)
            if n<=20:bound_table.append({'n':n,'r':r,'lower_C_minus_B_minus_5A':str(lower)})
            counts['quintic_variance_bound_checks']+=1
    # Explicit moment-admissible counterexample with gcd one and a missing target.
    vector=[2]*11+[3,5];n=13;p=7;r=6;t=5
    sums={sum(vector[i] for i in indices) for indices in combinations(range(n),p)}
    assert sums=={14,15,17,18} and 16 not in sums
    average_phi=Fraction(5*r,1)+Fraction(20*r*(r-1),n-1)
    assert sum(x*x for x in vector)==78<=average_phi==80
    vector_obstruction={'n':n,'t':t,'p':p,'r':r,'vector':vector,'target':16,'sums':sorted(sums),
                        'phi':78,'average_phi':80,'graph_global_minimizer_claimed':False}
    report={'status':'PASS','counts':dict(counts),'boundary_counterexample':boundary,
            'gcd_one_numeric_obstruction':vector_obstruction,'quintic_bound_table':bound_table}
    (ROOT/'math_checks.json').write_text(json.dumps(report,indent=2),encoding='utf-8')
    print(json.dumps({'status':'PASS','counts':dict(counts)}),flush=True)

if __name__=='__main__':main()
