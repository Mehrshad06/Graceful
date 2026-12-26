from extend import *
from itertools import combinations_with_replacement as comb
def weights(r,k):
 a=[0]*k
 rows=sorted(set(r),key=int.bit_count)
 def rec(i):
  if i==k:
   if sum(a)>=11:yield tuple(a)
   return
  for v in range(1,6):
   a[i]=v
   for x in rows:
    if not x>>i&1:continue
    b=x>>(i+1)
    s=sum(a[j]for j in range(i+1)if x>>j&1)
    if s+b.bit_count()>5 or (not b and s!=5):break
   else:yield from rec(i+1)
  a[i]=0
 yield from rec(0)
