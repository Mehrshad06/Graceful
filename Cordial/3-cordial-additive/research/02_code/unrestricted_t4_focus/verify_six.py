"""Independent replay of the six-column certificate. Run with Python 3.12."""
from itertools import permutations, product, combinations_with_replacement
from functools import lru_cache
from pathlib import Path
import gzip,sys,json
if not __debug__: raise RuntimeError('Do not use -O')
root=Path(__file__).resolve().parent
cert=root if (root/'eight.bin.gz').exists() else root.parent.parent/'03_certificates'/root.name
def norm(x):return sum(v*v for v in x)
def mom(x):return (x[1]+2*x[2])%3
errors=[(a,b,-a-b)for a,b in product(range(-6,7),repeat=2) if norm((a,b,-a-b))<=32]
assert len(errors)==61
def count(T,L):
 return tuple(sum(h[(j-l)%3]for h,l in zip(T,L)) for j in range(3))
words=set(permutations((0,0,1,1,2,2)))
@lru_cache(None)
def covers(T):
 m=sum(map(mom,T))%3
 attainable={count(T,w) for w in words}
 return all(tuple(x+8 for x in e)in attainable for e in errors if mom(e)==m)
def read_cert():
 with gzip.open(cert/'eight.bin.gz','rb') as f:
  while b:=f.read(1):
   u=b[0]
   yield tuple(f.read(u)),tuple(f.read(u))
def check_records():
 S=set()
 for r,b in read_cert():
  assert r not in S and len(r)==len(b) and set(b)<={0,1,2}
  cap=sorted(len(range(i,max(8,len(r)),3)) for i in range(3))
  used=sorted(b.count(i) for i in range(3))
  assert all(x<=y for x,y in zip(used,cap))
  T=[]
  for j in range(6):
   col=[v for x,v in zip(r,b)if x&(1<<j)]
   assert len(col)==4
   T.append(tuple(col.count(i)for i in range(3)))
  assert covers(tuple(sorted(T)))
  S.add(r)
 return S
# Build incidence multisets by choosing how many rows of each type to extend.
from collections import Counter
@lru_cache(None)
def maximal(key,k):
 for p in permutations(range(k)):
  a=0
  for j in range(1,k):
   for i in range(j):
    x,y=sorted((p[i],p[j]))
    b=key[y*(y-1)//2+x]
    if b!=key[a]:break
    a+=1
   else:continue
   break
  if a<len(key) and b>key[a]:return False
 return True
def generate(r=(),k=0,key=()):
 if k==6:
  yield r
  return
 items=list(Counter(r).items())
 def select(i,left,rows,v):
  if i==len(items):
   if 4 in v:return
   m=key+tuple(v)
   if maximal(m,k+1):
    yield from generate(tuple(sorted(rows+[1<<k]*left)),k+1,m)
   return
  x,n=items[i]
  for h in range(1+(min(left,n) if x.bit_count()<4 else 0)):
   yield from select(i+1,left-h,rows+[x]*(n-h)+[x+(1<<k)]*h,
                     [y+h*((x>>j)&1)for j,y in enumerate(v)])
 yield from select(0,4,[],[0]*k)
def bounds():
 H=[h for h in product(range(5),repeat=3)if sum(h)==4]
 ans=[]
 for w,a in [((0,),1),((1,2),2),((1,2),-1),((0,1,2),0)]:
  target=[(4*len(w)-a)//3+a*(j==0)for j in range(3)]
  ans.append(max(min(norm([x-y for x,y in zip(count(T,p),target)]) for p in permutations(w)) for T in combinations_with_replacement(H,len(w))))
 assert ans==[14,24,18,32]
 return ans
if __name__=='__main__':
 S=check_records()
 print('Validated records',len(S),flush=True)
 S.add((15,23,27,29,30,32,32,32,32))
 n=len(S)
 for r in generate():S.remove(r)
 assert not S and n==183412
 print(json.dumps(dict(patterns=n,certified=n-1,exception=1,bounds=bounds(),status='PASS')))
