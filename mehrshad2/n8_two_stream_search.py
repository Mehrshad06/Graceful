"""Parity-dependent all-m certificates for the remaining n=8 cores."""
import json
from symbolic_periodic_milp import solve,ROOT
def main():
 rows=[];solved=set()
 for parts in [[2,2,2,2],[2,2,4]]:
  for m in [1,2,3]:
   for offsets in [[17,18],[17,24],[17,26],[9,18],[9,16],[17,25],[25,26],[9,10]]:
    for prefix in [[],[[0,9]],[[0,11]],[[0,9],[0,11]],[[16,23]]]:
     residue=len(prefix)%2
     if (tuple(parts),residue) in solved:continue
     r=solve(parts,offsets[0],prefix,m0=m,g=1,seconds=.5,offsets=offsets,free_A=m>1);rows.append(r)
     if r['status']=='CERTIFIED_PARAMETER_FAMILY':
      c=r['certificate'];print('FOUND',c,flush=True)
      if c['proof']['k_min']<=5:solved.add((tuple(parts),residue))
    (ROOT/'results'/'n8_two_stream_discovery.json').write_text(json.dumps(rows,indent=2))
   if all((tuple(parts),r) in solved for r in [0,1]):break
  print('DONE',parts,'parities',[r for r in [0,1] if (tuple(parts),r) in solved],flush=True)
if __name__=='__main__':main()
