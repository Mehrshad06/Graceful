"""Replay all recorded trades independently before accepting their formulas."""
import json
from pathlib import Path
from collections import Counter
from three_edge_core_trades import initial_edges,export
from periodic_prefix import construct,certify
from general_t2 import verify
ROOT=Path(__file__).resolve().parent
def main(source='three_edge_core_trade_discovery.json',destination='three_edge_core_trade_validation.json'):
 path=ROOT/'results'/source;rows=json.loads(path.read_text());bases=json.loads((ROOT/'results'/'new_full_outer_catalog.json').read_text());checks=0;moves=0
 for row in rows:
  base=row.get('base_certificate') or next(c for c in bases if c['parts']==row['base_parts']);B=base['B_order'];C=base['C_affine'];es=set(initial_edges(base['parts']))
  assert min(a+c for a,c in C)>max(B)
  for move in row['trade_chain']:
   old=[tuple(e) for e in move['removed']];new=[tuple(e) for e in move['added']]
   assert set(old)<=es and len({b for b,c in old})==len({c for b,c in old})==3
   assert not(set(new)&(es-set(old)))
   assert Counter((C[c][0],C[c][1]-B[b]) for b,c in old)==Counter((C[c][0],C[c][1]-B[b]) for b,c in new)
   es=(es-set(old))|set(new);moves+=1
  replay=export(base,tuple(sorted(es)),row['trade_chain'])
  for key in ['parts','B_order','C_affine']:assert replay['certificate'][key]==row['certificate'][key]
  c=row['certificate'];assert certify(c)['k_min']==1
  for m,k in [(1,1),(3,5),(17,19),(1000,997)]:assert verify(m,k,c['parts'],sum(construct(c,m,k),[]));checks+=1
  row['base_certificate']=base
 path.write_text(json.dumps(rows,indent=2))
 out=dict(certificates=len(rows),replayed_moves=moves,graph_checks=checks,failures=0,scope='Exact affine-difference preservation for every m,k; graph checks supplement the proof')
 (ROOT/'results'/destination).write_text(json.dumps(out,indent=2));print(out)
if __name__=='__main__':main()
