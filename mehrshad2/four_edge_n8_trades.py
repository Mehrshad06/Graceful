"""Try four-edge affine-preserving exchanges on the remaining n=8 cores."""
import json,itertools,time
from collections import deque
from three_edge_core_trades import initial_edges,export
from new_full_outer_formulas import ROOT
PERMS=[p for p in itertools.permutations(range(4)) if all(p[j]!=j for j in range(4))]
def neighbors(es,B,C):
 used=set(es)
 for old in itertools.combinations(es,4):
  bs=[b for b,c in old];cs=[c for b,c in old]
  if len(set(bs))<4 or len(set(cs))<4 or len({C[c][0] for c in cs})!=1:continue
  before=sorted(C[c][1]-B[b] for b,c in old)
  for p in PERMS:
   new=[(bs[j],cs[p[j]]) for j in range(4)]
   if sorted(C[c][1]-B[b] for b,c in new)!=before or any(e in used and e not in old for e in new):continue
   yield tuple(sorted((used-set(old))|set(new))),dict(removed=old,added=new)
def main():
 bases=[c for c in json.loads((ROOT/'results'/'new_full_outer_catalog.json').read_text()) if sum(c['parts'])==8];known={tuple(c['parts']) for c in bases};rows=[];stats=[]
 for base in bases:
  es=initial_edges(base['parts']);queue=deque([(es,[])]);seen={es};started=time.monotonic()
  while queue and len(seen)<1000 and time.monotonic()-started<3:
   es,chain=queue.popleft()
   for new,move in neighbors(es,base['B_order'],base['C_affine']):
    if new in seen:continue
    seen.add(new);r=export(base,new,chain+[move]);parts=tuple(r['certificate']['parts'])
    if parts not in known:known.add(parts);rows.append(r);print('NEW',parts,flush=True)
    queue.append((new,chain+[move]))
  stats.append(dict(parts=base['parts'],states=len(seen),seconds=time.monotonic()-started,queue_remaining=len(queue)))
 (ROOT/'results'/'four_edge_n8_trade_discovery.json').write_text(json.dumps(dict(certificates=rows,searches=stats,scope='Restricted finite label-set trades; no graph-negative verdict'),indent=2));print(stats)
if __name__=='__main__':main()
