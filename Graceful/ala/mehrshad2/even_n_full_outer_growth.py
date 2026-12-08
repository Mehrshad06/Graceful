"""Test an analytically normalized family; only exact certificates count."""
import json
from symbolic_periodic_milp import solve,ROOT
def sets(n):
 L=n//4
 if L%3:
  v=[(8*j+2)//3 for j in range(L)];d=n+1
 else:
  v=[0]+[(8*j+2)//3+1+(j%3==2) for j in range(1,L)];d=n+3
 low=[n+x for x in v];res=[(2*n-c)%n+1 for c in low]
 s=min((r for r in range(1,n+1) if r not in res),key=lambda r:(abs(r-n//2),r))
 C=[(0,c) for c in low]+[(n,s+1)]+[(n,n+r+1) for r in range(1,n+1) if r not in res+[s]]
 return d,C
def main():
 rows=[]
 for n in [12,16,20,24,28,32]:
  d,C=sets(n)
  r=solve([n],2*n+1,[[0,d]],m0=1,g=1,seconds=3,allowed_C=C);r['normalized_C']=C;rows.append(r)
  print(n,'fixed set',r['status'],[(c['parts'],c['proof']['k_min']) for c in r['incidental_certificates']],flush=True)
  if r['status']!='CERTIFIED_PARAMETER_FAMILY' and n<=20:
   r=solve([n],2*n+1,[[0,d]],m0=1,g=1,seconds=3);rows.append(r);print(n,'free set',r['status'],[(c['parts'],c['proof']['k_min']) for c in r['incidental_certificates']],flush=True)
  (ROOT/'results'/'even_n_full_outer_growth.json').write_text(json.dumps(rows,indent=2))
if __name__=='__main__':main()
