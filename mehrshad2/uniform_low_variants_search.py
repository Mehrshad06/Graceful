"""Keep the proved moment equation while perturbing explicit low labels."""
import itertools,json
from uniform_low_set import low_set
from symbolic_periodic_milp import solve,ROOT
def main():
 rows=[]
 for n in [40,48,52,56,60]:
  base=low_set(n);t=int(n%3!=0);variants=[base]
  for i,j in itertools.permutations(range(len(base)),2):
   if t and (base[i]==n or base[j]==n):continue
   v=base.copy();v[i]-=1;v[j]+=1;v=sorted(v)
   if len(set(v))<len(v) or min(x-n for x in v if x!=n)<(3 if t else 2) or max(v)>n+n//2:continue
   if v not in variants:variants.append(v)
   if len(variants)>=5:break
  for low in variants:
   row=solve([n],2*n+1,[[0,n+1]],m0=1,g=1,seconds=4,allowed_C=[(0,c) for c in low]+[(n,c) for c in range(2,3*n)],low_C_count=n//4)
   row['guided_low_set']=low;rows.append(row)
   (ROOT/'results'/'uniform_low_variants_discovery.json').write_text(json.dumps(rows,indent=2))
   print(n,low,row['status'],[c['parts'] for c in row['incidental_certificates']],flush=True)
   if row.get('certificate'):break
if __name__=='__main__':main()
