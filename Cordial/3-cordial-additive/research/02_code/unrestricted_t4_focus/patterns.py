from itertools import permutations,combinations,groupby
from functools import lru_cache
import random,collections
rng=random.Random(123)
labels=sorted(set(permutations((0,0,1,1,2,2))))
@lru_cache(None)
def good(T):
 m=sum(y+2*z for x,y,z in T)%3
 S=set()
 for p in labels:
  i=sum(h[-a]for a,h in zip(p,T))-8
  j=sum(h[1-a]for a,h in zip(p,T))-8
  if i*i+j*j+(i+j)**2<=32:S.add((i,j))
 return len(S)==(21 if m else 19)
def pairs(k):return [(i,j)for j in range(k)for i in range(j)]
def orders(k):
 Q=pairs(k)
 return sorted(set(tuple(Q.index(tuple(sorted((p[i],p[j]))))for i,j in Q)for p in permutations(range(k))))
O=[orders(k)for k in range(7)]
@lru_cache(None)
def canonical(M,k):
 for p in O[k]:
  for i,j in enumerate(p):
   if M[j]>M[i]:return False
   if M[j]<M[i]:break
 return True
cnt=collections.Counter()
def gen(test,r=(),k=0,M=()):
 if k==6:
  cnt[len(r)]+=1
  if not test(r):print('FAIL',r,flush=True)
  
  return
 v=[i for i,x in enumerate(r)if x.bit_count()<4]
 for l in range(5):
  seen=set()
  for ids in combinations(v,l):
   u=tuple(r[i]for i in ids)
   if u in seen:continue
   seen.add(u)
   m=M+tuple(sum(x>>j&1 for x in u)for j in range(k))
   if 4 in m or not canonical(m,k+1):continue
   s=tuple(sorted([x+(1<<k if i in ids else 0)for i,x in enumerate(r)]+[1<<k]*(4-l)))
   gen(test,s,k+1,m)
