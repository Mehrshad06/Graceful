from extend import *
from functools import lru_cache
def signature(r,k):
 return tuple(sorted((sum(1<<(3*(x.bit_count()-1))for x in r if x>>j&1),tuple(sorted(sum(x>>i&x>>j&1 for x in r)for i in range(k)if i!=j)))for j in range(k)))
def nextlevel(L,k):
 S=set(signature(r,k)for r in L)
 out=[]
 for r in L:
  for y in extensions(r,k):
   if all(signature(remove(y,j),k)in S for j in range(k)):out.append(y)
 return out
