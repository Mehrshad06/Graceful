"""Exact checks of the proposed mean gaps, sign convention and epsilon identity."""
from fractions import Fraction
from pathlib import Path
from itertools import product
import json
import sys

ROOT=Path(__file__).resolve().parent
sys.path.insert(0,str(ROOT.parent/'general_t_attack'))
from verify import row_target

def main():
    cases=[]
    for n in range(6,151):
        for t in range(n//2+1):
            name,p,r,hstar=row_target(n,t)
            for d in (1,2):
                for sign in (1,-1):
                    h=hstar-sign*d
                    if not 0<=h<=min(p*t,r*t,p*r):continue
                    gapB=Fraction(p*r*t-n*h,p*(n-p))
                    gapC=Fraction(p*r*t-n*h,r*(n-r))
                    if sign==1 and d==1:
                        assert 0<gapB<1 and 0<gapC<1,(n,t,name,h,gapB,gapC)
                    cases.append({'n':n,'t':t,'row':name,'d':d,'sign':sign,'gapB':str(gapB),'gapC':str(gapC)})
    for a00,a01,a10,a11 in product((0,1),repeat=4):
        epsilon=a00+a11-a01-a10
        u=a11-a01
        v=a10-a00
        assert epsilon==u-v and -2<=epsilon<=2
    # Exact parity-row expressions for the low-side d=1 average gaps.
    formulas={
        'P':'4/n for both sides',
        'R':'4/n on B; 4n/(n^2-4) on C',
        'Q_eta_plus':'(5n-t)/(n^2-1) for both sides',
        'Q_eta_minus':'(3n-t)/(n^2-1) for both sides',
        'S':'(2n+t)/(n^2-1) for both sides',
        'T':'(4n-t)/(n^2-1) for both sides'}
    for item in cases:
        if item['d']!=1 or item['sign']!=1:continue
        n,t,name=item['n'],item['t'],item['row']
        if name=='P':expected=Fraction(4,n)
        elif name=='R':
            assert Fraction(item['gapB'])==Fraction(4,n)
            assert Fraction(item['gapC'])==Fraction(4*n,n*n-4)
            continue
        elif name=='Q':
            eta=1 if n*t%4==1 else -1
            expected=Fraction(4*n+eta*n-t,n*n-1)
        elif name=='S':expected=Fraction(2*n+t,n*n-1)
        else:expected=Fraction(4*n-t,n*n-1)
        assert Fraction(item['gapB'])==Fraction(item['gapC'])==expected
    result={'status':'PASS','parameter_cases_checked':len(cases),'mean_gap_formulas':formulas,
            'scope':'These formulas concern the low side h=hstar-1 only; larger d changes the numerator.'}
    (ROOT/'mean_gap_checks.json').write_text(json.dumps(result,indent=2),encoding='utf-8')
    print(json.dumps(result))

if __name__=='__main__':main()
