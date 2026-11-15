"""Search all-m/all-k certificates rather than more fixed outer sizes."""
import json
from symbolic_periodic_milp import solve,ROOT
def main():
 rows=[]
 tasks=[([8],8,False),([2,2,2,2],8,False),([4,4],8,False),([5],5,True),([2,3],5,True)]
 for parts,n,free in tasks:
  found=False
  for delta in [n+1,n+3,2*n+1,2*n+3,3*n+1]:
   for pref in [[],[[0,1]],[[0,n+1]],[[n,n+1]]]:
    r=solve(parts,delta,pref,m0=1,g=1,seconds=1.5,free_A=free);rows.append(r)
    if r['status']=='CERTIFIED_PARAMETER_FAMILY':print('FOUND',r['certificate'],flush=True);found=True;break
   (ROOT/'results'/'single_stream_full_outer_discovery.json').write_text(json.dumps(rows,indent=2))
   if found:break
  print('DONE',parts,found,flush=True)
if __name__=='__main__':main()
