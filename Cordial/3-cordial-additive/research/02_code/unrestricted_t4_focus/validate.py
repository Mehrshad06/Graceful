from solve import *
from small import small
import random
def graphs():
 for a,rows in small():
  yield [[j for i in row for j in range(sum(a[:i]),sum(a[:i+1]))]for row in rows]
 yield [[j for j in range(5) if i!=j]for i in range(5)]+[list(range(5,9))for _ in range(4)]
def flip(g):return [sorted(set(range(len(g)))-set(r))for r in g]
def check(g):
 n,t=validate(g,1,1)
 B,C=build(g)
 assert all(tuple(v.count(i)for i in range(3))==canonical(n)for v in (B,C))
 e=[0]*3
 for i,r in enumerate(g):
  for j in r:e[(B[i]+C[j])%3]+=1
 assert e==[n*t//3+(n*t%3)*(j==0) for j in range(3)]
 for m,k in product((1,2,3),repeat=2):verify(g,complete(n,t,B,C,m,k))
 return [B,C]
if __name__=='__main__':
 data=[]
 for g in graphs():data.append([g,check(g),check(flip(g))])
 print('Small',len(data))
 assert [a[0]for a in data]==[a[0]for a in json.loads((cert/'small.json').read_text())]
 rng=random.Random(789)
 def shuffle(g):
  p=list(range(len(g)));rng.shuffle(p)
  h=[[p[j]for j in r]for r in g];rng.shuffle(h)
  return h
 for g in graphs():
  h=shuffle(g);check(h);check(flip(h))
 def make(n,d):
  g=[set((i+a)%n for a in range(d)) for i in range(n)]
  for _ in range(n*10):
   i,j=rng.sample(range(n),2);x=rng.choice(sorted(g[i]));y=rng.choice(sorted(g[j]))
   if x not in g[j] and y not in g[i]:
    g[i]^={x,y};g[j]^={x,y}
  return shuffle(g)
 for n in range(8,71):
  for _ in range(3):
   g=make(n,4);check(g);check(flip(g))
   if n==11:
    print('n11',g,solve(g,1,1))
 for d in (5,6):
  for n in range((6*d-1)*(d*d-d+1)+1,(6*d-1)*(d*d-d+1)+4):
   g=make(n,d);check(g);check(flip(g))
 for n in range(4,8):
  g=make(n,4)
  for h in ([g,flip(g)]if n>4 else [g]):
   for m,k in product(range(1,4),repeat=2):
    result=solve(h,m,k)
    verify(h,result['witness'])
 from core_completion import patch
 for t,m,s,k in product(range(3),repeat=4):
  n=12+s;nt=n*t;A,D,b,c=patch(t,m,s,k)
  B=[(i+b)%3 for i,x in enumerate(canonical(n))for _ in range(x)]
  C=[(i+c)%3 for i,x in enumerate(canonical(n))for _ in range(x)]
  V=B+C;E=[nt//3+(nt%3)*(i==(b+c)%3)for i in range(3)]
  for X,Y in [(A,B),(D,C)]:
   for i,x in enumerate(X):
    V+=[i]*x
    for y in Y:E[(i+y)%3]+=x
  assert max(E)-min(E)<=1 and max(V.count(i)for i in range(3))-min(V.count(i)for i in range(3))<=1
 print('PASS 81 patches, 189 small x 4, 378 shuffled quartic/complement, 12 general, 63 earlier bases')
