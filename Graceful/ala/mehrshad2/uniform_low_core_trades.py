"""Attempt exact difference-preserving exchanges on uniform-low-set seeds."""
import json,time
from collections import deque
from three_edge_core_trades import initial_edges,neighbors,export,ROOT
def main(source='uniform_low_set_discovery.json',destination='uniform_low_core_trades.json'):
 data=json.loads((ROOT/'results'/source).read_text())
 rows=data['records'] if isinstance(data,dict) else data
 out=[];known=set()
 for row in rows:
  for base in row['incidental_certificates']:
   n=sum(base['parts']);known.add(tuple(base['parts']))
   if len(base['parts'])==1:continue
   es=initial_edges(base['parts']);seen={es};todo=deque([(es,[])]);start=time.monotonic()
   while todo and len(seen)<300 and time.monotonic()-start<4:
    es,chain=todo.popleft()
    for new,trade in neighbors(es,base['B_order'],base['C_affine']):
     if new in seen:continue
     seen.add(new);r=export(base,new,chain+[trade]);parts=tuple(r['certificate']['parts'])
     if parts not in known:known.add(parts);out.append(r);print('NEW',parts,'steps',len(chain)+1,flush=True)
     if parts==(n,):todo.clear();break
     if len(parts)<=len(base['parts']):todo.append((new,chain+[trade]))
    if (n,) in known:break
   (ROOT/'results'/destination).write_text(json.dumps(out,indent=2))
   print('DONE',base['parts'],len(seen),flush=True)
if __name__=='__main__':main()
