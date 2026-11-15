from pathlib import Path
from itertools import permutations,product
from collections import Counter
import json,time
ROOT=Path(__file__).resolve().parent

def admissible(s):
 h=(s-1)//2;psi=[a//2 if a%2==0 else (a+s)//2 for a in range(s)];out=[];p=[-1]*s;used=set();delta=set()
 def dfs(a):
  if a==s:out.append(tuple(p));return
  for x in range(max(0,psi[a]-h),min(s-1,psi[a]+h)+1):
   d=x-psi[a]
   if x not in used and d not in delta:
    used.add(x);delta.add(d);p[a]=x;dfs(a+1);used.remove(x);delta.remove(d)
 dfs(0);return out

def comp(a,b):return tuple(a[b[i]] for i in range(len(a)))
def inv(a):
 b=[0]*len(a)
 for i,j in enumerate(a):b[j]=i
 return tuple(b)
def shape(a):
 seen=set();p=[]
 for i in range(len(a)):
  if i in seen:continue
  x=i;n=0
  while x not in seen:seen.add(x);n+=1;x=a[x]
  p.append(n)
 return tuple(sorted(p))

def main():
 rows=[]
 for s in [3,5,7,9]:
  start=time.monotonic();A=admissible(s);h=Counter(shape(p) for p in A)
  result={'s':s,'admissible_count':len(A),'admissible_shapes':{'+'.join(map(str,p)):c for p,c in h.items()},'seconds':time.monotonic()-start}
  if s<=7:
   # A base four-cycle lift has two forward and two backward traversals.
   # Products A^-1 A A^-1 A characterize its monodromies.
   pairs={comp(inv(b),a):(a,b) for a in A for b in A}
   four={comp(x,y) for x in pairs for y in pairs};hh=Counter(shape(p) for p in four)
   result.update(pair_product_count=len(pairs),four_product_count=len(four),four_shapes={'+'.join(map(str,p)):c for p,c in hh.items()})
  rows.append(result);print(json.dumps(result),flush=True)
 (ROOT/'results'/'admissible_lift_permutations.json').write_text(json.dumps(rows,indent=2),encoding='utf-8')
if __name__=='__main__':main()
