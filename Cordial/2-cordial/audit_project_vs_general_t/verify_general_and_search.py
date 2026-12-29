from pathlib import Path
from itertools import product
from collections import Counter
import json,random
P=Path(__file__).resolve().parent
rng=random.Random(7412027);counts=Counter()
def regular(n,t):
 R=[set((i+j)%n for j in range(t)) for i in range(n)]
 if 0<t<n:
  for _ in range(50*n):
   a,b=rng.sample(range(n),2);u=rng.choice(tuple(R[a]));v=rng.choice(tuple(R[b]))
   if u!=v and v not in R[a] and u not in R[b]:
    R[a].remove(u);R[b].remove(v);R[a].add(v);R[b].add(u)
 return R
def word(n,s):return [1]*((n+s)//2)+[0]*((n-s)//2)
def recount(R,A,B,C,D):
 v=A+B+C+D;n=len(R)
 e1=sum(a!=b for a in A for b in B)+sum(B[i]!=C[j] for i,row in enumerate(R) for j in row)+sum(c!=d for c in C for d in D)
 q=n*(len(A)+len(D))+sum(map(len,R))
 assert abs(2*sum(v)-len(v))<=1 and abs(2*e1-q)<=1
 counts['direct_recounts']+=1
 return dict(V0=len(v)-sum(v),V1=sum(v),E0=q-e1,E1=e1)
def constructionA(n,t,m,k):
 for eps in [-1,0,1]:
  if (t+eps)%2:continue
  x=(t+eps)//2;y=(eps-t)//2
  if abs(x)<=m and abs(y)<=k and (x-m)%2==0 and (y-k)%2==0:
   return word(m,x),[1]*n,[0]*n,word(k,y)
def constructionB(n,t,m,k):
 if m%2==0 and k%2==t%2 and k>=t:
  return word(m,0),[1]*n,[1]*(t//2)+[0]*(n-t//2),word(k,-t)
 if k%2==0 and m%2==t%2 and m>=t:
  d,c,b,a=constructionB(n,t,k,m)
  return a,b,c,d
for n in list(range(4,21))+[24,31,32]:
 for t in range(n+1):
  R=regular(n,t)
  for m,k in product(range(1,13),repeat=2):
   for name,f in [('A',constructionA),('B',constructionB)]:
    w=f(n,t,m,k)
    if w:
     recount(R,*w);counts['construction_'+name]+=1
def dp(R,m,k):
 n=len(R);t=len(R[0])
 for maskC in range(1<<n):
  C=[maskC>>j&1 for j in range(n)]
  v=2*sum(C)-n
  w=[2*sum(C[j] for j in row)-t for row in R];W=sum(w)
  states={(0,0):0}
  for i,val in enumerate(w):
   for (p,z),b in list(states.items()):states.setdefault((p+1,z+val),b|1<<i)
  for (p,z),b in states.items():
   u=2*p-n;g=W-2*z
   for x in range(-m,m+1,2):
    for eps in [-1,0,1]:
     y=eps-x-u-v
     if abs(y)<=k and (y-k)%2==0 and abs(g-x*u-v*y)<=1:
      B=[b>>i&1 for i in range(n)]
      result=recount(R,word(m,x),B,C,word(k,y))
      return dict(A_ones=(m+x)//2,B_mask=b,C_mask=maskC,D_ones=(k+y)//2,counts=result)
 return None
samples=[]
for n in range(8,15):
 for t in range(4,n-3):
  for rep in range(3):
   R=regular(n,t);results={}
   for m,k in [(2,2),(1,2),(1,1)]:
    forbidden=m%2 and k%2 and (t%2 and n%4==2 or t%4==0 and n%2)
    if forbidden:
     results[f'{m}{k}']='classical parity obstruction';counts['parity_obstructions']+=1
    else:
     witness=dp(R,m,k);assert witness is not None,(n,t,m,k)
     results[f'{m}{k}']=witness;counts['sampled_DP_cordial']+=1
   samples.append(dict(n=n,t=t,rows=[sorted(x) for x in R],results=results))
counts['sampled_connectors']=len(samples)
(P/'general_search_results.json').write_text(json.dumps(dict(status='PASS',seed=7412027,counts=dict(counts),samples=samples),indent=2))
print(dict(counts),flush=True)
