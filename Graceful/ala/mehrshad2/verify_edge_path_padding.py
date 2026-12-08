from pathlib import Path
import json
from trade_formulas import canonical_orders
from general_t2 import verify
ROOT=Path(__file__).resolve().parent
if __name__=='__main__':
    rows=json.loads((ROOT/'results'/'edge_path_padding_split.json').read_text());certificates=0;checks=0
    for row in rows:
        if row['status']!='FOUND':continue
        seed=row['seed'];n=len(seed['B']);r=n//2;K=(3*r+1)//2;h=(r-1)//2
        assert sorted(seed['B'])==list(range(n))
        for col in [0,1]:
            assert sorted(u for c,u in seed['C'] if c==col)==list(range(r))
            assert sorted(K+seed['C'][c][1]-seed['B'][b] for b,c in seed['edges'] if seed['C'][c][0]==col)==list(range(1,n+1))
        parts,bo,co=canonical_orders(n,seed['edges']);assert parts==sorted(seed['parts'])
        expected=list(row['parts']);expected[row['component']]+=4;assert parts==sorted(expected)
        for m,k in [(1,1),(2,3),(7,8)]:
            C=[r*k+K+u if col==0 else 2*r*k+(7*r+1)//2+u for col,u in seed['C']]
            L=[[(k+3+j)*n for j in range(m)],[seed['B'][b] for b in bo],[C[c] for c in co],[n+h+r*l for l in range(k)]]
            assert verify(m,k,parts,sum(L,[]));checks+=1
        certificates+=1
    result=dict(input_cases=len(rows),verified_extension_certificates=certificates,full_graph_checks=checks,remaining_template_cases=sum(row['status']!='FOUND' for row in rows),full_goal_complete=False,proof='documents/proofs/PROOFS_edge_path_padding.md')
    (ROOT/'results'/'edge_path_padding_verified.json').write_text(json.dumps(result,indent=2),encoding='utf-8');print(json.dumps(result,indent=2))
