"""Recount the retained examples and exhaustive dataset; standard library only."""
from pathlib import Path
from itertools import product,combinations
from collections import Counter
import csv,json
assert __debug__
base=Path(__file__).resolve().parent
counts=Counter()
def bits(v):return list(map(int,v))
def labels(s,n):return [1]*((n+s)//2)+[0]*((n-s)//2)
def sign(x):return 2*sum(x)-len(x)
def check(G,A,B,C,D,expected=None,cord=True):
 n=len(G)
 assert n==len(B)==len(C)
 e=[sum(x!=y for x in A for y in B),sum(B[i]!=C[j] for i,row in enumerate(G) for j in row),sum(x!=y for x in C for y in D)]
 q=n*(len(A)+len(D))+sum(map(len,G))
 v=A+B+C+D
 result=(len(v)-sum(v),sum(v),q-sum(e),sum(e))
 if expected:assert result==expected,(result,expected)
 assert (abs(sign(v))<=1 and abs(2*sum(e)-q)<=1)==cord
 counts['direct_counts']+=1
 return 2*e[1]-sum(map(len,G))
def transpose(G):return [[i for i,R in enumerate(G) if j in R] for j in range(len(G))]
def complete(G,B,C,row):
 n=len(B)
 g=2*sum(B[i]!=C[j] for i,R in enumerate(G) for j in R)-sum(map(len,G))
 assert (sign(B),sign(C),g)==dict(P=(0,0,0),Q=(1,-1,g),R=(0,-2,0),S=(-1,-1,-2),T=(1,-1,0))[row]
 if row=='Q':assert abs(g)==1
 xy=dict(P=[(0,0),(1,0),(1,-1)],Q=[(0,0),(g,0),(g,-g)],R=[(2,0),(1,0)],S=[(2,0),(1,0),(1,1)],T=[(0,0),(1,0)])[row]
 pairs=dict(P=[(0,0),(1,0),(0,0)],Q=[(0,g),(g,0),(0,-g)],R=[(0,0),(-1,0)],S=[(0,0),(-1,-1),(0,0)],T=[(0,0),(1,-1)])[row]
 for (m,k),(x,y),goal in zip([(2,2),(1,2),(1,1)],xy,pairs):
  A,D=labels(x,m),labels(y,k)
  assert (sign(A+B+C+D),g-x*sign(B)-y*sign(C))==goal
  check(G,A,B,C,D)
  check(G,[0,1]+A,B,C,D+[0,1])
  if m!=k:check(transpose(G),D,C,B,A)
 if row=='R':check(transpose(G),[1,0],C,B,[1,1])
 counts['row_'+row]+=1
def matrix(n,kind):
 return [[j for j in range(n) if (False,True,i==j,i!=j)[kind]] for i in range(n)]
for n in range(1,101):
 for kind in range(4):
  G=matrix(n,kind)
  if kind<2:
   B=labels(n%2,n);C=labels(-(n%2),n)
   row='P' if n%2==0 else ('T','Q')[kind]
  else:
   s,j=divmod(n,4)
   tail=['','10','0010','001011' if kind==2 else '000110'][j]
   word=bits('00011011'*s+tail)
   B,C=word[::2],word[1::2]
   row=('PQRQ' if kind==2 else 'PTRS')[j]
  complete(G,B,C,row)
  counts['extreme_constructions']+=1
def partitions(n,a=2):
 if not n:yield []
 for i in range(a,n+1):
  for tail in partitions(n-i,i):yield [i]+tail
for n in range(2,19):
 for parts in partitions(n):
  G=[];B=[];C=[];odd=0
  for r in sorted(parts,reverse=True,key=lambda v:v%2):
   s=r//2
   if r%2==0:w='1100'*s;goal=(s,s,r)
   else:
    odd+=1
    if n%2 and odd==1:w='1100'*s+'00';goal=(s,s,r-1)
    elif (odd-n)%2:w='1100'*(s-1)+'111000';goal=(s+1,s,r-1)
    else:w=('1100'*s+'10').translate(str.maketrans('01','10'));goal=(s,s+1,r+1)
   assert (sum(bits(w[::2])),sum(bits(w[1::2])),sum(a!=b for a,b in zip(w,w[1:]+w[:1])))==goal
   z=len(G)
   G.extend([[z+i,z+(i-1)%r] for i in range(r)])
   B+=bits(w[::2]);C+=bits(w[1::2])
  complete(G,B,C,'S' if n%2 else 'P')
  counts['cycle_partitions']+=1
def cubic(G):
 n=len(G)
 if n==3:B=bits('110');C=bits('100')
 else:
  U=set(G[0]);V=next(set(x) for x in G if set(x)!=U)
  T={min(U&V),min(V-U)} if U&V else {min(U),*sorted(V)[:2]}
  T.update(sorted(set(range(n))-U-V)[:n//2-len(T)])
  assert len(T)==n//2 and len(U&T)==1 and len(V&T)==2
  C=[int(j in T) for j in range(n)]
  w=[2*len(set(R)&T)-3 for R in G]
  states={(0,0):[]}
  for i,t in enumerate(w):
   states.update({(a+1,b+t):I+[i] for (a,b),I in states.items()})
  I=states[n//2+ [0,1,-1,1][n%4],[0,-1,0,-2][n%4]]
  B=[int(i in I) for i in range(n)]
 if n%4==2:
  check(G,[1,0],B,C,[1,1])
  complete(transpose(G),C,B,'R')
 else:complete(G,B,C,'Q' if n%2 else 'P')
 counts['cubic_graphs']+=1
for n in range(4,101):
 for i in range(n+1):
  for j in range(1,n-i):
   # i,j,k,l are the multiplicities of -3,-1,1,3
   rem=n-i-j
   l,mod=divmod(-3*(n%2)+3*i+j-rem,2)
   if mod or l<0 or l>=rem:continue
   k=rem-l
   p=n//2+[0,1,-1,1][n%4];z=[0,-1,0,-2][n%4]
   # choose a negative threes, d positive threes, then recover positive units
   def possible():
    for a in range(min(i,p)+1):
     for d in range(min(l,p-a)+1):
      c,extra=divmod(z+3*a-3*d+p-a-d,2)
      if not extra and 0<=c<=k and 0<=p-a-d-c<=j:return True
    return False
   assert possible()
   counts['cubic_multisets']+=1
for F,I in [([3,-1,-1,-1],[1,-1,-1,-1]),([-3,1,1,1],[-3,-1,1,1])]:
 assert not (Counter(I)-Counter(F+[-3,-1,1])) and sum(I)==-2
for G,w,goal in [(matrix(5,3),'1 10000 01111 0',(6,6,10,20)),(matrix(5,1),'10 11100 11000 10',(7,7,22,23)),(matrix(3,1),'10 110 100 10',(5,5,10,11)),([[0,2],[1,0],[2,1]],'11 100 100 01',(5,5,9,9))]:
 check(G,*map(bits,w.split()),goal,goal[-1]!=20)
for n in [4,5,6]:
 check(matrix(n,1),[1],labels(n%2,n),labels(-(n%2),n),[0],(n+1,n+1,n*(n+2)//2+n%2,n*(n+2)//2))
F=[[int(x)-1 for x in w] for w in '123 145 167 246 257 347 356'.split()]
assert len(set(e for R in F for e in combinations(R,2)))==21
check(F,[1,0],bits('0101101'),bits('1001010'),[1,0],(9,9,24,25))
cubic(F)
cubic([list(range(i//3*3,i//3*3+3)) for i in range(6)])
def cores(n,t,rows=(),cols=None):
 if cols is None:cols=[0]*n
 if len(rows)==n:yield rows;return
 for J in combinations(range(n),t):
  c=[v+(j in J) for j,v in enumerate(cols)]
  if max(c)<=t<=min(c)+n-len(rows)-1:
   yield from cores(n,t,rows+(sum(1<<j for j in J),),c)
data={}
with (base/'../../review_2026-12-14/results/exhaustive_cases.csv').open() as f:
 for r in csv.DictReader(f):
  key=tuple(map(int,r['core_rows_bitmasks'].split())),int(r['m']),int(r['k'])
  assert key not in data
  data[key]=r
assert not any(sum(v)==2 and (v[0]!=v[1])+(v[2]!=v[3])==1 for v in product([0,1],repeat=4))
summary=[]
for n in range(1,6):
 L=7 if n<5 else 4
 successes=failures=matrices=0
 for t in range(n+1):
  for R in cores(n,t):
   G=[[j for j in range(n) if x>>j&1] for x in R]
   matrices+=1
   if t==3:cubic(G)
   # Compare every attainable state with explicit labelled cuts.
   for T in product([0,1],repeat=n):
    w=[sum(2*T[j]-1 for j in R0) for R0 in G]
    states={(0,0)}
    for x in w:states|={(a+1,b+x) for a,b in states}
    observed=set()
    for B in product([0,1],repeat=n):
     e=sum(B[i]!=T[j] for i,row in enumerate(G) for j in row)
     observed.add((sum(B),2*e-n*t))
    assert observed=={(a,sum(w)-2*b) for a,b in states}
    counts['fixed_T_sets']+=1
   for m,k in product(range(1,L+1),repeat=2):
    r=data.pop((R,m,k))
    assert int(r['t'])==t and int(r['n'])==n
    ok=r['exact_cordial']=='True'
    assert ok==(not(m%2 and k%2 and (t%2 and n%4==2 or t%4==0 and n%2)))
    if ok:
     a,b,c,d=[int(r[x]) for x in ['ones_A','mask_B','mask_C','ones_D']]
     check(G,labels(2*a-m,m),[(b>>j)&1 for j in range(n)],[(c>>j)&1 for j in range(n)],labels(2*d-k,k))
     successes+=1
    else:
     # Enumerate both middle words and all outer counts, with explicit crossing counts.
     q=n*(m+k+t)
     for b,c in product(range(1<<n),repeat=2):
      p=b.bit_count();u=c.bit_count()
      cut=sum(((b>>i)^(c>>j))&1 for i,row in enumerate(G) for j in row)
      for a in range(m+1):
       for total in {(m+k+2*n)//2,(m+k+2*n+1)//2}:
        d=total-a-p-u
        if 0<=d<=k:
         e=cut+a*(n-p)+(m-a)*p+d*(n-u)+(k-d)*u
         assert abs(2*e-q)>1
     failures+=1
 summary.append([matrices,successes+failures,successes,failures])
assert not data and summary==[[2,98,82,16],[4,196,164,32],[14,686,670,16],[140,6860,6860,0],[4322,69152,68668,484]]
report=dict(checks=counts,by_n=summary,total=[sum(x) for x in zip(*summary)],status='PASS')
print(report)
(base/'verification_results.json').write_text(json.dumps(report,indent=2)+'\n')
