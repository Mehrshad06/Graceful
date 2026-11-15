"""Explicit solution of the first-moment low-C subproblem for every n=4L.
This is not by itself a graceful labeling or an existence theorem for edges.
"""
def low_set(n):
 if type(n)!=int or n<4 or n%4:raise ValueError('n must be a positive multiple of four')
 L=n//4;t=int(L%3!=0)
 if L==1:return [n]
 h=L-t;V=(4*L*L-3*L-t)//3
 a=(5*L-3+11*t)//6
 r=V-h*a-h*(h-1)//2
 assert 0<=r<h
 v=([0] if t else [])+[a+i+int(i>=h-r) for i in range(h)]
 assert len(v)==L and len(set(v))==L and sum(v)==V
 assert all(x==0 or 2<=x<=2*L for x in v)
 assert 2*max(v)<n+2
 assert not t or (0 in v and 2 not in v and n not in v)
 return [n+x for x in v]

def main():
 import json,time
 from symbolic_periodic_milp import solve,ROOT
 rows=[];start=time.monotonic()
 # Formula identities are exact; these checks only guard implementation errors.
 for L in range(1,1001):low_set(4*L)
 for n in range(8,49,4):
  low=low_set(n)
  allowed=[(0,c) for c in low]+[(n,c) for c in range(2,3*n)]
  row=solve([n],2*n+1,[[0,n+1]],m0=1,g=1,seconds=3,allowed_C=allowed,low_C_count=n//4)
  row['uniform_low_set']=low;rows.append(row)
  (ROOT/'results'/'uniform_low_set_discovery.json').write_text(json.dumps(dict(low_formula_checks=1000,seconds=time.monotonic()-start,records=rows),indent=2))
  print(n,low,row['status'],[c['parts'] for c in row['incidental_certificates']],flush=True)
if __name__=='__main__':main()
