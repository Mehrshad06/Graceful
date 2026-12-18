"""Quartic cores and their complements. Also sparse or co-sparse general degrees."""
from pathlib import Path
from itertools import permutations,product,combinations
from functools import lru_cache
import sys,json
from verify_six import read_cert,norm,count,words,cert
root=Path(__file__).resolve().parent
sys.path.insert(0,str(root.parent/'continuation_20261216_unrestricted_outer'))
from core_completion import canonical
from finish_core import complete
from exact_ala import verify,validate,decide

@lru_cache(None)
def records():return dict(read_cert())

def profile(B,col):
 h=[0,0,0]
 for i in col:h[B[i]]+=1
 return tuple(h)

def six(cols):
 reps=list({tuple(v):j for j,v in enumerate(cols)}.values())
 # First six, or replace one member of an isolated crown by a seventh.
 for J in combinations(reps[:7],6):
  masks={}
  for j,c in enumerate(J):
   for i in cols[c]:masks[i]=masks.get(i,0)+(1<<j)
  if sorted(x.bit_count()for x in masks.values())==[1]*4+[4]*5:
   if any(all(masks[i].bit_count()==1 for i in cols[c])for c in J):continue
  def score(p):
   return tuple(len(set(cols[p[i]])&set(cols[p[j]]))for j in range(6)for i in range(j))
  p=max(permutations(J),key=score)
  rows=sorted((sum(1<<j for j,c in enumerate(p)if i in cols[c]),i)for i in masks)
  b=records()[tuple(x for x,i in rows)]
  B=[None]*len(cols)
  for (_,i),a in zip(rows,b):B[i]=a
  return list(p),B
 return None

def fill(B):
 cap=list(canonical(len(B)))
 sizes=[B.count(i)for i in range(3)]
 sigma=next(p for p in permutations(range(3))if all(sizes[i]<=cap[p[i]]for i in range(3)))
 free=iter([sigma[i]for i in range(3)for _ in range(cap[sigma[i]]-sizes[i])])
 return [sigma[x] if x is not None else next(free) for x in B]

@lru_cache(None)
def tiny_table():
 def key(g):return tuple(tuple(sorted(r))for r in g)
 return {key(g):(pos,neg) for g,pos,neg in json.loads((cert/'small.json').read_text())}

def small_core(cols,comp):
 n=len(cols)
 groups={}
 for j,col in enumerate(cols):groups.setdefault(tuple(col),[]).append(j)
 if len(groups)==6:
  # The isolated five-by-five crown followed by K4,4.
  J=[js[0]for js in groups.values()if len(js)==1]
  K=next(js for js in groups.values()if len(js)==4)
  union=set().union(*(cols[j]for j in J))
  I=[next(iter(union-set(cols[j])))for j in J]+cols[K[0]]
  J+=K
 else:
  J=[j for js in sorted(groups.values(),key=len)for j in js]
  I=sorted(range(n),key=lambda i:sum(1<<a for a,j in enumerate(J)if i in cols[j]))
 key=tuple(tuple(a for a,j in enumerate(J)if i in cols[j])for i in I)
 b,c=tiny_table()[key][int(comp)]
 B=[0]*n;C=[0]*n
 for i,x in zip(I,b):B[i]=x
 for j,x in zip(J,c):C[j]=x
 return B,C

def build(adj):
 n,t=validate(adj,1,1)
 comp=t!=4 and (n-t==4 or t>n-t)
 d=n-t if comp else t
 if d==0 or n<8 or (d!=4 and (d<5 or n<=(6*d-1)*(d*d-d+1))):return None
 cols=[[] for _ in adj]
 for i,row in enumerate(adj):
  for j in (sorted(set(range(n))-set(row))if comp else row):cols[j].append(i)
 a=int(n%3!=0)-n*t%3 if comp else n*t%3
 target=tuple((n*d-a)//3+(i==0)*a for i in range(3))
 if d==4:
  result=six(cols)
  if not result:return small_core(cols,comp)
  J,B=result
 else:
  J=[];B=[None]*n
  for j,col in enumerate(cols):
   if all(B[i] is None for i in col):
    for i in col:B[i]=0
    if len(J)>=3*d:B[col[0]]=1
    J.append(j)
    if len(J)==6*d:break
  assert len(J)==6*d
  # Keep the two reserved colours fixed.
  cap=canonical(n)
  free=iter([i for i in range(3)for _ in range(cap[i]-B.count(i))])
  B=[next(free) if x is None else x for x in B]
 if d==4:B=fill(B)
 H=[profile(B,h)for h in cols]
 C=[None]*n
 R=set(J);rest=[i for i in range(n)if i not in R]
 s=n%3
 tail=[(),(0,),(1,2)][s]
 E=[x-d*((n-s)//3)for x in target]
 def attempt(ids,w):
  val=count([H[i]for i in ids],w)
  return [x-y for x,y in zip(E,val)]
 w=min(permutations(tail),key=lambda p:norm(attempt(rest[:s],p)))
 E=attempt(rest[:s],w)
 for i,x in zip(rest,w):C[i]=x
 for j in range(s,len(rest),3):
  ids=rest[j:j+3]
  E=[x+d for x in E]
  w=min(permutations(range(3)),key=lambda p:norm(attempt(ids,p)))
  E=attempt(ids,w)
  for i,x in zip(ids,w):C[i]=x
 if d==4:
  assert norm(E)<=32
  w=next(p for p in sorted(words)if count([H[i]for i in J],p)==tuple(x+8 for x in E))
 else:
  # E_i = x_{i-1}-x_i, sum x = 0.
  x0,rem=divmod(E[1]-E[0],3)
  assert rem==0
  X=[x0,x0-E[1],x0+E[0]]
  assert max(map(abs,X))<=d
  w=[i for sign in (-1,1)for i in range(3)for _ in range(d+sign*X[i])]
 for i,x in zip(J,w):C[i]=x
 assert count(H,C)==target
 return B,C

def solve(adj,m,k):
 n,t=validate(adj,m,k)
 if n<8 and 4 in (t,n-t):
  labels=sorted(set(permutations([i for i,q in enumerate(canonical(n))for _ in range(q)])))
  target=tuple(n*t//3+(i==0)*(n*t%3)for i in range(3))
  for b in labels:
   H=[profile(b,r)for r in adj]
   for c in labels:
    if count(H,c)==target:
     w=complete(n,t,list(c),list(b),m,k)
     return dict(status='YES',witness=w,verification=verify(adj,w))
  return lifted(adj,m,k)
 pair=build(adj)
 if pair is None:return {'status':'UNKNOWN'}
 w=complete(n,t,*pair,m,k)
 return dict(status='YES',witness=w,verification=verify(adj,w))

def lifted(adj,m,k):
 out=decide(adj,(m-1)%3+1,(k-1)%3+1)
 assert out['status']=='YES'
 w=out['witness']
 for key,size in [('A',m),('D',k)]:w[key]+=[0,1,2]*(size//3-int(size%3==0))
 w.update(m=m,k=k)
 return dict(status='YES',witness=w,verification=verify(adj,w))
if __name__=='__main__':
 src,m,k,out=sys.argv[1:]
 adj=json.loads(Path(src).read_text(encoding='utf-8-sig'))['adjacency']
 Path(out).write_text(json.dumps(solve(adj,int(m),int(k)),indent=2),encoding='utf8')
