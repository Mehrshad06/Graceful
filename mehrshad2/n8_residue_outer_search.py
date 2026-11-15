"""Search different outer residues and B spacings, exact certification last."""
import json,time
from symbolic_periodic_milp import solve,ROOT
def main():
 rows=[];start=time.monotonic()
 for g,m0 in [(2,1),(2,2),(2,3),(1,2),(1,3),(1,4),(3,1),(3,2),(3,3)]:
  for delta in [17,21,25,29,33,37,41,45]:
   for d in [1,3,7,9,11,13,15,17]:
    if d in range(0,8*g,g):continue
    row=solve([2,2,2,2],delta,[[0,d]],m0=m0,g=g,seconds=1,free_A=True)
    rows.append(row)
    if row.get('certificate'):print('FOUND',json.dumps(row['certificate']),flush=True)
   (ROOT/'results'/'n8_residue_outer_discovery.json').write_text(json.dumps(dict(records=rows,seconds=time.monotonic()-start),indent=2))
   print('progress',g,m0,delta,len(rows),flush=True)
if __name__=='__main__':main()
