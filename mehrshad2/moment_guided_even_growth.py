"""Use a proved first-moment constraint to reduce all-outer discovery."""
import json
from symbolic_periodic_milp import solve,ROOT
def main():
 rows=[]
 for n in [16,20,28,32]:
  L=n//4;low=[n+(8*j+2)//3 for j in range(L)]
  allowed=[(0,c) for c in low]+[(n,c) for c in range(2,3*n+1)]
  r=solve([n],2*n+1,[[0,n+1]],m0=1,g=1,seconds=5,allowed_C=allowed,low_C_count=L);rows.append(r)
  (ROOT/'results'/'moment_guided_even_growth.json').write_text(json.dumps(rows,indent=2))
  print(n,r['status'],[(c['parts'],c['proof']['k_min']) for c in r['incidental_certificates']],flush=True)
if __name__=='__main__':main()
