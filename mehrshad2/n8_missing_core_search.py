import json
from symbolic_periodic_milp import solve,ROOT
def main():
 rows=[]
 for parts in [[2,2,2,2],[2,2,4]]:
  found=False
  for m in [2,3,4,1]:
   for delta,prefix in [(17,[[0,9]]),(9,[]),(11,[]),(17,[]),(19,[[0,1]]),(25,[[0,9]]),(19,[[0,9]]),(17,[[0,1],[0,9]])]:
    r=solve(parts,delta,prefix,m0=m,g=1,seconds=1.5,free_A=True);rows.append(r)
    (ROOT/'results'/'n8_missing_core_discovery.json').write_text(json.dumps(rows,indent=2))
    if r['status']=='CERTIFIED_PARAMETER_FAMILY':print('FOUND',r['certificate'],flush=True);found=True;break
   if found:break
  print('DONE',parts,found,flush=True)
if __name__=='__main__':main()
