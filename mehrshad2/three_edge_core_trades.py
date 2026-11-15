"""Same-slope three-edge exchanges preserve the entire m,k formula."""
import json,itertools,time
from collections import deque
from periodic_prefix import certify
from trade_formulas import canonical_orders
from new_full_outer_formulas import freeze,ROOT
def initial_edges(parts):
 es=[];off=0
 for r in parts:
  for i in range(r):es.extend([(off+i,off+i),(off+i,off+(i+1)%r)])
  off+=r
 return tuple(sorted(es))
def neighbors(es,B,C):
 used=set(es)
 for triple in itertools.combinations(es,3):
  bs=[b for b,c in triple];cs=[c for b,c in triple]
  if len(set(bs))<3 or len(set(cs))<3 or len({C[c][0] for c in cs})!=1:continue
  before=sorted(C[c][1]-B[b] for b,c in triple)
  for perm in [(1,2,0),(2,0,1)]:
   new=[(bs[j],cs[perm[j]]) for j in range(3)]
   if sorted(C[c][1]-B[b] for b,c in new)!=before:continue
   if any(e in used and e not in triple for e in new):continue
   yield tuple(sorted((used-set(triple))|set(new))),dict(removed=triple,added=new)
def export(base,es,chain):
 n=sum(base['parts']);parts,bo,co=canonical_orders(n,es)
 c={k:v for k,v in base.items() if k not in ['parts','B_order','C_affine','proof','source']}
 c.update(parts=parts,B_order=[base['B_order'][i] for i in bo],C_affine=[base['C_affine'][i] for i in co]);p=certify(c);assert p and p['k_min']==1;c['proof']=p
 return dict(certificate=c,trade_chain=chain,base_parts=base['parts'],base_certificate=base)
def main():
 path=ROOT/'results'/'three_edge_core_trade_discovery.json'
 out=json.loads(path.read_text()) if path.exists() else []
 bases=freeze();known={tuple(c['parts']) for c in bases}
 for base in bases:
  n=sum(base['parts'])
  if n!=8 and len(base['parts'])==1:continue
  B=base['B_order'];C=base['C_affine']
  if min(a+c for a,c in C)<=max(B):continue
  es=initial_edges(base['parts']);queue=deque([(es,[])]);seen={es};started=time.monotonic();limit=300 if n==8 else 30
  while queue and len(seen)<=limit and time.monotonic()-started<3:
   es,chain=queue.popleft()
   for new,trade in neighbors(es,B,C):
    if new in seen:continue
    seen.add(new);result=export(base,new,chain+[trade]);parts=tuple(result['certificate']['parts'])
    if parts not in known:known.add(parts);out.append(result);print('NEW',n,parts,'trades',len(chain)+1,flush=True)
    if n==8 or len(parts)<=len(base['parts']):queue.append((new,chain+[trade]))
    if n!=8 and parts==(n,):queue.clear();break
   if n!=8 and (n,) in known:break
  (ROOT/'results'/'three_edge_core_trade_discovery.json').write_text(json.dumps(out,indent=2))
  print('DONE',n,base['parts'],'states',len(seen),flush=True)
if __name__=='__main__':main()
