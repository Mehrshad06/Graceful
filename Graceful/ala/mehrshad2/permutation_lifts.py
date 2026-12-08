"""General odd permutation lifts and a finite seven-fold splitting catalogue."""
from pathlib import Path
from itertools import product
from collections import defaultdict
import json,random
from general_t2 import verify,partitions
from replication import is_alpha
from audit_t2 import R
from trade_formulas import construct
from lift_permutations import admissible,comp,inv,shape
ROOT=Path(__file__).resolve().parent

def integer_partitions(n,lo=1):
 if n==0:yield ()
 for i in range(lo,n+1):
  for tail in integer_partitions(n-i,i):yield (i,)+tail

def representative(parts):
 p=[];o=0
 for r in parts:p.extend(list(range(o+1,o+r))+[o]);o+=r
 return tuple(p)

def catalogue():
 A=admissible(7);pairs={comp(inv(b),a):(a,b) for a in A for b in A};rows=[]
 for parts in integer_partitions(7):
  rho=representative(parts)
  for p,(a3,b0) in pairs.items():
   q=comp(inv(p),rho)
   if q in pairs:
    a1,b2=pairs[q];perms=[b0,a1,b2,a3]
    assert comp(comp(inv(b0),a3),comp(inv(b2),a1))==rho
    rows.append({'partition':parts,'pi0_B0':b0,'pi1_B0':a1,'pi0_B1':b2,'pi1_last_B':a3,'monodromy':rho});break
  else:raise AssertionError(('missing',parts))
 return rows

def lift(seed,parts,s,edge_perms):
 A,B,C,D=seed;n=len(B);h=(s-1)//2;q=n*(len(A)+len(D)+2);identity=tuple(range(s));psi=tuple(a//2 if a%2==0 else (a+s)//2 for a in range(s))
 if s<1 or s%2==0 or len(edge_perms)!=n:raise ValueError('lift size')
 if not verify(len(A),len(D),parts,sum(seed,[])) or not is_alpha(seed) or max(A)!=q or min(C)-max(B)<2:raise ValueError('seed hypotheses')
 for pair in edge_perms:
  if len(pair)!=2:raise ValueError('edge permutations')
  for p in pair:
   if tuple(sorted(p))!=identity or sorted(p[a]-psi[a] for a in range(s))!=list(range(-h,h+1)):raise ValueError('inadmissible permutation')
 Bs=[s*B[i]+psi[a] for a in range(s) for i in range(n)];Cs=[s*C[i]+a-h for a in range(s) for i in range(n)];es=[];offset=0;expected=[];monodromies=[]
 for r in parts:
  p0inv=[inv(edge_perms[offset+i][0]) for i in range(r)];rho=[]
  for a in range(s):
   x=a
   for i in range(r):x=p0inv[(i+1)%r][edge_perms[offset+i][1][x]]
   rho.append(x)
  expected.extend(r*x for x in shape(rho));monodromies.append(rho)
  for i in range(r):
   p0,p1=edge_perms[offset+i]
   for a in range(s):
    es.append((a*n+offset+i,p0[a]*n+offset+i));es.append((a*n+offset+i,p1[a]*n+offset+(i+1)%r))
  offset+=r
 adjB=defaultdict(list);adjC=defaultdict(list)
 for b,c in es:adjB[b].append(c);adjC[c].append(b)
 seen=set();blocks=[]
 for start in range(s*n):
  if start in seen:continue
  bb=[];cc=[];b=start;prev=None
  while True:
   seen.add(b);bb.append(b);c=next(x for x in adjB[b] if x!=prev);cc.append(c);nb=next(x for x in adjC[c] if x!=b)
   if nb==start:break
   prev=c;b=nb
  blocks.append((bb,[cc[-1]]+cc[:-1]))
 blocks.sort(key=lambda z:(len(z[0]),z[0]));newparts=[len(b) for b,c in blocks]
 assert newparts==sorted(expected)
 L=[[s*x for x in A],[Bs[i] for b,c in blocks for i in b],[Cs[i] for b,c in blocks for i in c],[s*x+h for x in D]]
 assert verify(len(A),len(D),newparts,sum(L,[]));return L,newparts

def split_with_catalogue(seed,parts,s,choices,cat):
 identity=tuple(range(s));edge_perms=[]
 for r,choice in zip(parts,choices):
  row=cat[tuple(choice)];local=[[identity,identity] for _ in range(r)]
  local[0][0]=row['pi0_B0'];local[0][1]=row['pi1_B0'];local[1][0]=row['pi0_B1'];local[-1][1]=row['pi1_last_B'];edge_perms.extend(local)
 if len(choices)!=len(parts):raise ValueError('one partition of seven per base component')
 return lift(seed,parts,s,edge_perms)

def split_seven(seed,parts,choices,cat):
 return split_with_catalogue(seed,parts,7,choices,cat)

if __name__=='__main__':
 rows=catalogue();cat={tuple(r['partition']):r for r in rows};(ROOT/'results'/'seven_fold_catalogue.json').write_text(json.dumps(rows,indent=2),encoding='utf-8')
 tests=0;examples=[]
 for r,m,k,choice in product([2,6,10,14,18],[1,2,5],[1,3,4],cat):
  L,p=split_seven(R(m,r,k),[r],[choice],cat);assert p==sorted(r*x for x in choice);tests+=1
  if r==6 and m==k==1 and choice in [(1,2,4),(3,4)]:examples.append({'m':m,'k':k,'base_half_length':r,'partition_of_7':choice,'parts':p,'labels':L})
 rng=random.Random(20261112);certs=json.loads((ROOT/'results'/'R_trade_formula_certificates.json').read_text())
 for _ in range(100):
  cert=rng.choice(certs);m=rng.randrange(1,7);k=rng.randrange(1,7);choices=[rng.choice(list(cat)) for r in cert['parts']];L,p=split_seven(construct(m,k,cert),cert['parts'],choices,cat);tests+=1
  if len(examples)<5:examples.append({'m':m,'k':k,'base_parts':cert['parts'],'partitions_of_7':choices,'parts':p,'labels':L})
 result={'catalogue_rows':len(rows),'graph_checks':tests,'failures':0,'scope':'For every base cycle half-length r>=2 in an eligible seed and every partition of 7, replace it by half-lengths r times that partition. Different base cycles choose independently. m,k unchanged; n multiplied by7.'}
 (ROOT/'results'/'seven_fold_validation.json').write_text(json.dumps(result,indent=2),encoding='utf-8');(ROOT/'results'/'seven_fold_examples.json').write_text(json.dumps(examples,indent=2),encoding='utf-8');print(json.dumps(result,indent=2))

