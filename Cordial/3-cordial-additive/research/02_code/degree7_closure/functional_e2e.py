"""Installed end-to-end tests, separately counted from exhaustive proof coverage."""
from pathlib import Path
from collections import Counter
import json,sys
HERE=Path(__file__).resolve().parent
ROOT=HERE.parents[1]
CERT=ROOT/'03_certificates/degree7_closure'
OUT=Path(sys.argv[1]) if len(sys.argv)>1 else ROOT/'05_validation/degree7_closure'
from verify_bundle import direct
from solve import solve
from construct17 import solve as solve17
from construct import zero_pair_middle
from core_completion import complete
calls=0;inputs=0;methods=Counter();sizes=set()
def test(g,run,outer=True):
    global calls,inputs
    inputs+=1;sizes.add(len(g))
    pairs=[(m,k)for m in range(1,4)for k in range(1,4)]+[(34,47)] if outer else [(1,1)]
    for m,k in pairs:
        result=run(g,m,k);assert result['status']=='YES'
        direct(g,result['witness']);methods[result.get('method','GENERAL_THRESHOLD')]+=1;calls+=1
general=json.loads((CERT/'threshold_functional_certificates.json').read_text())
for row in general:
    if len(row['adjacency']) in (27,28,29,35,140):test(row['adjacency'],solve)
finite=json.loads((CERT/'functional17_certificates.json').read_text())
for row in finite[20:22]:test(row['adjacency'],solve)
for row in finite:
    if row.get('forced_terminal'):
        test(row['adjacency'],lambda g,m,k:solve17(g,m,k,frame=range(6)))
for row in json.loads((CERT/'special27_functional_certificates.json').read_text()):
    g=row['adjacency']
    B,C=zero_pair_middle(g,list(range(6)),list(range(21)),len(g[0])!=7)
    test(g,lambda g,m,k:dict(status='YES',method='ZERO_PAIR_27',witness=complete(27,len(g[0]),B,C,m,k)))
for row in json.loads((CERT/'functional16_comp_certificates.json').read_text())[:2]:
    test(row['adjacency'],solve)
out=dict(status='PASS',inputs=inputs,solver_calls=calls,n_values=sorted(sizes),methods=dict(methods),errors=0)
(OUT/'functional_e2e_summary.json').write_text(json.dumps(out,indent=2),encoding='utf8')
print(json.dumps(out,indent=2))
