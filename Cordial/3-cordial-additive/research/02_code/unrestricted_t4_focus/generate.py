from pathlib import Path
import gzip, json,patterns as p
from itertools import combinations_with_replacement as comb
from collections import Counter
exception=(15,23,27,29,30,32,32,32,32)
stats=Counter()
def certify(r):
 if r==exception:
  stats['exception']+=1
  return True
 n=max(8,len(r))
 b=[i%3 for i in range(n)]
 cols=[[i for i,x in enumerate(r)if x>>j&1]for j in range(6)]
 for z in range(500):
  p.rng.shuffle(b)
  T=[]
  for col in cols:
   h=[0,0,0]
   for i in col:h[b[i]]+=1
   T.append(tuple(h))
  if p.good(tuple(sorted(T))):
   stream.write(bytes([len(r),*r,*b[:len(r)]]))
   stats[len(r)]+=1
   return True
 raise ValueError(r)
if __name__=='__main__':

 with gzip.open('eight.bin.gz','wb')as stream:p.gen(certify)
 print(stats)
