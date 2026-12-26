from collections import Counter
from itertools import combinations
def sig(r):
 return tuple(sorted(sum(1<<(3*(x.bit_count()-1))for x in r if x>>j&1)for j in range(6)))
def remove(r,j):
 return tuple(sorted(y for x in r if (y:=(x&((1<<j)-1))|((x>>(j+1))<<j))))
def extensions(r,k):
 ids=[i for i,x in enumerate(r)if x.bit_count()<5]
 for size in range(6):
  seen=set()
  for subset in combinations(ids,size):
   s=tuple(r[i]for i in subset)
   if s in seen:continue
   seen.add(s)
   if size==5 and s[0]&s[1]&s[2]&s[3]&s[4]:continue
   yield tuple(sorted([x+(1<<k if i in subset else 0) for i,x in enumerate(r)]+[1<<k]*(5-size)))
def read(name):
 return [tuple(map(int,l.split())) for l in open(name)]
