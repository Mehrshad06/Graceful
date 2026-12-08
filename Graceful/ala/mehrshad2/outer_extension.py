from pathlib import Path
from itertools import product
import json
from audit_t2 import S
from general_t2 import verify
ROOT=Path(__file__).resolve().parent

def extend(L,g,h,a,b):
 A,B,C,D=L;n=len(B);q0=n*(len(A)+len(D)+2);X=min(C)
 if sorted(B)!=list(range(0,g*n,g)) or sorted(C)!=list(range(X,X+h*n,h)):raise ValueError('arithmetic sets required')
 if max(B+D)>=min(A+C) or min(A)<=max(C):raise ValueError('ordering premise')
 AA=[x+b*h*n for x in A]+[q0+b*h*n+t*g*n-e for t in range(1,a+1) for e in range(g)]
 CC=[x+b*h*n for x in C];DD=D+[X+t*h*n-1-e for t in range(1,b+1) for e in range(h)]
 return [AA,B,CC,DD]

if __name__=='__main__':
 checks=0
 for n in range(4,41,4):
  seed=S(1,n,2)
  for a,b in product(range(12),repeat=2):
   L=extend(seed,1,2,a,b);assert verify(1+a,2+2*b,[n],sum(L,[]));checks+=1
 result={'checks':checks,'failures':0,'seed_family':'S, n=4..40 divisible by4, m0=1,k0=2','extension':'g=1,h=2,a,b=0..11','proof':'documents/proofs/PROOFS_outer_extension.md'}
 (ROOT/'results'/'outer_extension_validation.json').write_text(json.dumps(result,indent=2),encoding='utf-8');print(json.dumps(result,indent=2))
