"""Proved construction candidates and independent verification for replication lemmas.
Formulas are documented in PROOFS_replication.md. All labels use Python integers.
"""
from pathlib import Path
from itertools import product
import json,random
from audit_t2 import R,S
from general_t2 import build_edges,verify
ROOT=Path(__file__).resolve().parent

def is_alpha(L):
 A,B,C,D=L
 return max(B+D)<min(A+C)

def odd_replicate(L,parts,s):
 if s<1 or s%2!=1:raise ValueError('positive odd replication required')
 A,B,C,D=L;n=len(B);h=(s-1)//2;q=n*(len(A)+len(D)+2)
 if max(A)!=q or not is_alpha(L) or min(C)-max(B)<2:raise ValueError('seed hypotheses fail')
 psi=lambda a:a//2 if a%2==0 else (a+s)//2
 BB=[];CC=[];newparts=[];offset=0
 for r in parts:
  for a in range(s):
   BB.extend(s*B[offset+i]+psi(a) for i in range(r))
   CC.extend(s*C[offset+i]+a-h for i in range(r))
   newparts.append(r)
  offset+=r
 return [[s*x for x in A],BB,CC,[s*x+h for x in D]],newparts

def pair_even_cycle(r):
 if r<2 or r%2:raise ValueError('r must be positive even >=2')
 if r%4==0:
  beta=S(1,r,2)[1];gamma=list(range(r))
 else:
  rr=r//2;psi=lambda a:a//2 if a%2==0 else (a+rr)//2
  old=[rr*(i%2)+psi(i//2) for i in range(r)]
  beta=[(-i)%r for i in range(r)];gamma=[old[(-j)%r] for j in range(r)]
 return beta,gamma

def repeat_pair(beta,gamma,s):
 r=len(beta)
 return ([s*beta[i]+a for a in range(s) for i in range(r)],
         [s*gamma[i]+a for a in range(s) for i in range(r)])

def pair_construct(m,k,r,s):
 if m<1 or k<1 or k%2:raise ValueError('m>=1 and k positive even')
 beta,gamma=repeat_pair(*pair_even_cycle(r),s);n=r*s;X=k*n+1+n//2;q=n*(m+k+2)
 return [[(k+3+j)*n for j in range(m)],beta,[X+2*x for x in gamma],
         [X-1-e-2*n*l for l in range(k//2) for e in range(2)]]

def reverse(L,parts):
 A,B,C,D=L; BB=[];CC=[];o=0
 for r in parts:
  BB.extend(C[o+(-i)%r] for i in range(r));CC.extend(B[o+(-i)%r] for i in range(r));o+=r
 return [D,BB,CC,A]

def core_pair_check(beta,gamma,parts):
 n=len(beta);values=[];o=0
 if sorted(beta)!=list(range(n)) or sorted(gamma)!=list(range(n)):return False
 for r in parts:
  for i in range(r):
   for j in [i,(i+1)%r]:values.append(2*gamma[o+j]-beta[o+i])
  o+=r
 return sorted(values)==list(range(-n//2,3*n//2))

def main():
 counts={'local_pairs':0,'replicated_pairs':0,'pair_labelings':0,'odd_R':0,'odd_S':0,'random_large':0};fails=[]
 for r in range(2,81,2):
  bg=pair_even_cycle(r);assert core_pair_check(*bg,[r]);counts['local_pairs']+=1
  for s in range(1,13):
   b,g=repeat_pair(*bg,s);assert core_pair_check(b,g,[r]*s);counts['replicated_pairs']+=1
   if r*s<3:continue
   for m in range(1,7):
    for k in [2,4,6]:
     L=pair_construct(m,k,r,s);assert verify(m,k,[r]*s,sum(L,[]));counts['pair_labelings']+=1
     LL=reverse(L,[r]*s);assert verify(k,m,[r]*s,sum(LL,[]));counts['pair_labelings']+=1
 for r in range(3,51):
  for m,k in product(range(1,6),repeat=2):
   if r%4==2:seed=R(m,r,k);tag='odd_R'
   elif r%4==0 and k%2==0:seed=S(m,r,k);tag='odd_S'
   else:continue
   assert verify(m,k,[r],sum(seed,[]))
   for s in [1,3,5,7,9]:
    L,parts=odd_replicate(seed,[r],s);assert verify(m,k,parts,sum(L,[]));assert is_alpha(L);assert min(L[2])-max(L[1])>=2;counts[tag]+=1
 rng=random.Random(20261112)
 for _ in range(100):
  r=2*rng.randrange(1,70);s=rng.randrange(1,30);m=rng.randrange(1,20);k=2*rng.randrange(1,12)
  if r*s<3:continue
  L=pair_construct(m,k,r,s);assert verify(m,k,[r]*s,sum(L,[]));counts['random_large']+=1
 result={'counts':counts,'failures':fails,'status':'finite checks passed; proofs in PROOFS_replication.md','families':['s identical cycles of length 2r, r even, any s>=1, m or k even','s identical cycles of length 2r, r=2 mod4 >=6, odd s, every m,k>=1']}
 (ROOT/'results'/'replication_validation.json').write_text(json.dumps(result,indent=2),encoding='utf-8')
 examples=[]
 for m,k,r,s in [(1,1,6,3),(3,5,10,5),(3,2,2,4),(3,4,8,2)]:
  if k%2==0:L=pair_construct(m,k,r,s);parts=[r]*s;tag='core_pair'
  else:L,parts=odd_replicate(R(m,r,k),[r],s);tag='odd_R'
  examples.append({'m':m,'n':r*s,'k':k,'parts':parts,'construction':tag,'A':L[0],'B':L[1],'C':L[2],'D':L[3],'verified':verify(m,k,parts,sum(L,[]))})
 (ROOT/'results'/'replication_examples.json').write_text(json.dumps(examples,indent=2),encoding='utf-8');print(json.dumps(result,indent=2))
if __name__=='__main__':main()
