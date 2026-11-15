import json
from pathlib import Path
from audit_t2 import S
from general_t2 import verify
from relaxed_outer_extension import extend
ROOT=Path(__file__).resolve().parent
def main():
    checks=0
    for n in [4,8,12,20]:
        seed=S(1,n,2)
        for a in range(11):
            for b in range(13):
                assert verify(1+a,2+2*b,[n],sum(extend(seed,1,2,a,b),[]));checks+=1
    out=dict(checks=checks,failures=0,scope='Exact extension theorem plus independent full-graph checks; seed existence for odd n remains open.')
    (ROOT/'results'/'relaxed_outer_extension_validation.json').write_text(json.dumps(out,indent=2));print(out)
if __name__=='__main__':main()
