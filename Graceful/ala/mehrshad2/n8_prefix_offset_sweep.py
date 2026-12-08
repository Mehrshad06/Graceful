"""Vary the exceptional D label, previously fixed too narrowly."""
import json
from symbolic_periodic_milp import solve,ROOT
def main(high=False):
 rows=[]
 for parts in [[2,2,2,2],[2,2,4]]:
  found=False
  for delta in ([17,19,25,13,9] if high else [17,19,15,21,13,23,11,25,9]):
   for d in ([23,21,19,17,15,13,9,7,1,-1] if high else [8,10,11,12,13,14,15,16,9]):
    r=solve(parts,delta,[[8 if high else 0,d]],m0=1,g=1,seconds=.3);rows.append(r)
    if r['status']=='CERTIFIED_PARAMETER_FAMILY':print('FOUND',r['certificate'],flush=True);found=True;break
   name='n8_high_prefix_discovery.json' if high else 'n8_prefix_offset_discovery.json'
   (ROOT/'results'/name).write_text(json.dumps(rows,indent=2))
   if found:break
  print('DONE',parts,found,flush=True)
if __name__=='__main__':
 import sys
 main('--high' in sys.argv)
