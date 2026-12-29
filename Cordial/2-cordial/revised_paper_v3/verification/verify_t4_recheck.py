"""Independent constructive test for the new degree-four theorem."""
from pathlib import Path
from itertools import combinations
from collections import Counter
import json,random
import networkx as nx
P=Path(__file__).resolve().parent
rng=random.Random(7412026)
counts=Counter()
records=[]
def matrix(n,t):
 rows=[set((i+j)%n for j in range(t)) for i in range(n)]
 for _ in range(60*n):
  a,b=rng.sample(range(n),2)
  u=rng.choice(tuple(rows[a]));v=rng.choice(tuple(rows[b]))
  if u!=v and v not in rows[a] and u not in rows[b]:
   rows[a].remove(u);rows[b].remove(v);rows[a].add(v);rows[b].add(u)
 return rows
def check(R,A,B,C,D):
 n=len(R);assert all(len(row)==4 for row in R)
 assert all(sum(j in row for row in R)==4 for j in range(n))
 edges=[sum(a!=b for a in A for b in B),
  sum(B[i]!=C[j] for i,row in enumerate(R) for j in row),
  sum(c!=d for c in C for d in D)]
 q=4*n+n*(len(A)+len(D))
 ones=sum(A+B+C+D);N=len(A+B+C+D)
 assert abs(2*ones-N)<=1 and abs(2*sum(edges)-q)<=1,(n,A,B,C,D,edges)
 counts['witnesses']+=1
 return dict(V0=N-ones,V1=ones,E0=q-sum(edges),E1=sum(edges))
def sparse(R,h,d,e):
 n=len(R)
 if e==0:
  S=set(range(h));occupied=set().union(*(R[i] for i in S)) if S else set()
  zeros=sorted(set(range(n))-occupied);assert len(zeros)>=h+d
  T=set(zeros[:h+d])
 else:
  c=0;neighbors=[i for i in range(n) if c in R[i]]
  nonneighbors=[i for i in range(n) if c not in R[i]]
  S=set(neighbors[:e]+nonneighbors[:h-e])
  assert len(S)==h and sum(c in R[i] for i in S)==e
  occupied=set().union(*(R[i] for i in S))
  zeros=sorted(set(range(n))-occupied);assert len(zeros)>=h+d-1
  T={c,*zeros[:h+d-1]}
 assert len(S)==h and len(T)==h+d
 assert sum(len(R[i]&T) for i in S)==e
 return [int(i not in S) for i in range(n)],[int(j in T) for j in range(n)]
def mixed(R):
 n=len(R)
 if n==8:
  for a,b in combinations(range(n),2):
   for c,d in combinations(range(n),2):
    if sum(j in R[i] for i in [a,b] for j in [c,d])==3:
     B=[int(i not in [a,b]) for i in range(n)]
     C=[int(j in [c,d]) for j in range(n)]
     return [1],B,C,[0,0]
  G=nx.Graph()
  G.add_nodes_from(range(2*n))
  G.add_edges_from((i,n+j) for i,row in enumerate(R) for j in row)
  comps=list(nx.connected_components(G))
  assert len(comps)==2 and all(len(c)==8 for c in comps)
  B=[0]*n;C=[0]*n
  for comp in comps:
   bs=sorted(i for i in comp if i<n);cs=sorted(i-n for i in comp if i>=n)
   assert len(bs)==len(cs)==4 and all(R[i]==set(cs) for i in bs)
   for i in bs[:2]:B[i]=1
   for j in cs[:2]:C[j]=1
  counts['mixed_K44_exception']+=1
  return [1],B,C,[0,1]
 q,r=divmod(n,10)
 h,d,e,delta=[
  (q,0,0,0),(q,0,0,1),(q+1,0,2,0),(q,1,0,-1),(q,1,0,0),
  (q,1,0,1),(q+1,0,1,0),(q+1,0,1,1),(q+2,0,3,0),(q+1,0,0,-1)
 ][r]
 B,C=sparse(R,h,d,e)
 assert n-10*h-4*d+4*e==delta
 return [1],B,C,[0,0]
def odd_outer(R):
 n=len(R);assert n%2==0
 if n==8:
  U,V=R[0],R[1];common=U&V
  T={min(common),min(set(range(n))-U-V)} if common else set(sorted(U)[:2])
  S={0,1}
  assert sum(len(R[i]&T) for i in S)==2
  B=[int(i not in S) for i in range(n)];C=[int(j in T) for j in range(n)]
 else:
  h=(n+5)//6;e=3*h-n//2;B,C=sparse(R,h,0,e)
 return [1],B,C,[0]
def test(R,name):
 n=len(R)
 witnesses={}
 words=[[1,1],[1]*n,[0]*n,[0,0]]
 witnesses['22']=check(R,*words)
 words=mixed(R);witnesses['12']=check(R,*words)
 RT=[{i for i,row in enumerate(R) if j in row} for j in range(n)]
 a,b,c,d=mixed(RT);witnesses['21']=check(R,d,c,b,a)
 if n%2==0:witnesses['11']=check(R,*odd_outer(R))
 for words in [mixed(R),([1,1],[1]*n,[0]*n,[0,0])]+([odd_outer(R)] if n%2==0 else []):
  a,b,c,d=words;check(R,[0,1]+a,b,c,d+[0,1])
 counts['graphs']+=1
 records.append(dict(name=name,n=n,witnesses=witnesses))
# Every labeled 4-regular matrix for n=4,5.
for n in [4,5]:
 if n==4:test([set(range(n)) for i in range(n)],'K44')
 else:
  from itertools import permutations
  for perm in permutations(range(n)):test([set(range(n))-{perm[i]} for i in range(n)],'K55_missing_matching')
# Connected and potentially disconnected regular switched samples.
for n in list(range(6,81))+[97,98,99,100,127,128,191,192,257,300]:
 for rep in range(6):test(matrix(n,4),f'switched_{n}_{rep}')
# Deliberately disconnected graphs for every admissible large order.
for n in range(8,101):
 sizes=[4]*(n//4-1)+[n%4+4]
 rows=[];offset=0
 for size in sizes:
  rows += [{offset+j for j in row} for row in matrix(size,4)]
  offset+=size
 test(rows,f'disconnected_{n}')
# Mathematical parameter bounds, independently verified over a large finite range.
for n in range(4,100001):
 if n!=8:
  q,r=divmod(n,10)
  h,d,e,delta=[(q,0,0,0),(q,0,0,1),(q+1,0,2,0),(q,1,0,-1),(q,1,0,0),(q,1,0,1),(q+1,0,1,0),(q+1,0,1,1),(q+2,0,3,0),(q+1,0,0,-1)][r]
  assert 0<=e<=min(4,h) and h-e<=n-4
  assert n-4*h>=h+d-(e>0)
  assert abs(n-10*h-4*d+4*e)<=1
 if n%2==0 and n!=8:
  h=(n+5)//6;e=3*h-n//2
  assert 0<=e<=min(4,h) and h-e<=n-4 and n-4*h>=h-(e>0)
 counts['parameter_orders']+=1
report=dict(status='PASS',seed=7412026,counts=dict(counts),records=records)
(P/'t4_verification.json').write_text(json.dumps(report,indent=2)+'\n')
print(dict(counts),flush=True)
