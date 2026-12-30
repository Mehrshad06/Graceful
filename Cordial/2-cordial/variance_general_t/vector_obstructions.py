"""Search numeric implications of the moment bound, without assuming graph realization."""
from fractions import Fraction
from pathlib import Path
import json
import sys

ROOT=Path(__file__).resolve().parent
sys.path.insert(0,str(ROOT.parent/'general_t_attack'))
from verify import row_target

def histogram_vectors(n,t,r):
    total=r*t
    def visit(value,left,remaining,phi,frequencies):
        if value==t:
            if remaining==t*left:
                yield frequencies+[left],phi+t*t*left
            return
        for count in range(left+1):
            remaining0=remaining-value*count
            left0=left-count
            if not (value+1)*left0<=remaining0<=t*left0:continue
            yield from visit(value+1,left0,remaining0,phi+value*value*count,frequencies+[count])
    return visit(0,n,total,0,[])

def reachable(hist,p,h):
    states=[1]+[0]*p
    used=0
    for value,count in enumerate(hist):
        for _ in range(count):
            used+=1
            for size in range(min(p,used),0,-1):
                states[size]|=states[size-1]<<value
    return states[p]>>h&1

def main():
    checks=0
    failures=[]
    for t,maximum in ((5,40),(6,26),(7,22),(8,20)):
        for n in range(t,maximum+1):
            label,p,r,h=row_target(n,t)
            max_phi=Fraction((r*t)**2,n)+Fraction(r*t*(n-r)*(n-t),n*(n-1))
            for hist,phi in histogram_vectors(n,t,r):
                if phi>max_phi:continue
                checks+=1
                if not reachable(hist,p,h):
                    failures.append({'n':n,'t':t,'row':label,'p':p,'r':r,'h':h,
                                     'histogram':hist,'phi':phi,'bound_phi':str(max_phi)})
                    break
    result={'status':'PASS','moment_admissible_vectors_checked':checks,'obstructions':failures,
            'warning':'Numeric obstructions are not asserted to be realizable global graph minimizers.'}
    (ROOT/'vector_results.json').write_text(json.dumps(result,indent=2),encoding='utf-8')
    print(json.dumps(result),flush=True)

if __name__=='__main__':main()
