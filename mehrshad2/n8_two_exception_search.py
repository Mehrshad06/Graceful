import json
from symbolic_periodic_milp import solve,ROOT
def main():
 rows=[]
 for parts in [[2,2,2,2],[2,2,4]]:
  found=False
  for delta in [17,25,19,21,13,9]:
   for prefix in [[[0,8],[0,9]],[[0,9],[0,11]],[[0,9],[0,13]],[[0,11],[0,13]],[[0,8],[0,11]],[[0,9],[8,23]],[[0,11],[8,23]],[[8,21],[8,23]]]:
    r=solve(parts,delta,prefix,m0=1,g=1,seconds=.5);rows.append(r)
    if r['status']=='CERTIFIED_PARAMETER_FAMILY':print('FOUND',r['certificate'],flush=True);found=True;break
   (ROOT/'results'/'n8_two_exception_discovery.json').write_text(json.dumps(rows,indent=2))
   if found:break
  print('DONE',parts,found,flush=True)
if __name__=='__main__':main()
