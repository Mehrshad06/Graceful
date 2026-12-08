"""Odd interleaving of possibly different cores sharing the same seed label sets."""
from pathlib import Path
from itertools import product
import random,json
from audit_t2 import R
from general_t2 import verify
from replication import is_alpha
from trade_formulas import construct
ROOT=Path(__file__).resolve().parent

def mix_odd(seeds,partitions):
 s=len(seeds)
 if s<1 or s%2==0 or len(partitions)!=s:raise ValueError('odd number of seeds required')
 A,B,C,D=seeds[0];n=len(B);h=(s-1)//2;q=n*(len(A)+len(D)+2)
 for L,p in zip(seeds,partitions):
  if sum(p)!=n or L[0]!=A or L[3]!=D or sorted(L[1])!=sorted(B) or sorted(L[2])!=sorted(C):raise ValueError('seed label sets must agree')
  if not is_alpha(L) or max(A)!=q or min(L[2])-max(L[1])<2:raise ValueError('seed alpha/max/gap premise')
  if not verify(len(A),len(D),p,sum(L,[])):raise ValueError('seed is not graceful')
 psi=lambda a:a//2 if a%2==0 else (a+s)//2
 BB=[];CC=[];parts=[]
 for a,(L,p) in enumerate(zip(seeds,partitions)):
  BB.extend(s*x+psi(a) for x in L[1]);CC.extend(s*x+a-h for x in L[2]);parts.extend(p)
 return [[s*x for x in A],BB,CC,[s*x+h for x in D]],parts

def c4_odd(m,k,s):
 if s<3 or s%2==0:raise ValueError('odd s>=3, to keep original n>2')
 return mix_odd([R(m,2,k) for _ in range(s)],[[2] for _ in range(s)])

def main():
 certs=json.loads((ROOT/'results'/'R_trade_formula_certificates.json').read_text());rng=random.Random(20261112);counts={'odd_C4':0,'heterogeneous_cores':0};examples=[]
 for s,m,k in product(range(3,32,2),range(1,9),range(1,9)):
  L,p=c4_odd(m,k,s);assert verify(m,k,p,sum(L,[]));counts['odd_C4']+=1
 for n in [10,14]:
  cs=[c for c in certs if c['n']==n]
  for s in [1,3,5,7,9]:
   for trial in range(30):
    chosen=[rng.choice(cs) for _ in range(s)];m=rng.randrange(1,10);k=rng.randrange(1,10)
    L,p=mix_odd([construct(m,k,c) for c in chosen],[c['parts'] for c in chosen]);assert verify(m,k,p,sum(L,[]));counts['heterogeneous_cores']+=1
    if s==3 and trial==0:examples.append({'m':m,'k':k,'n':n*s,'parts':p,'seed_parts':[c['parts'] for c in chosen],'labels':L})
 result={'counts':counts,'failures':0,'seed':20261112,'proof':'documents/proofs/PROOFS_mixed_replication.md','claim':'Any odd number of arbitrary half-size-10 cores, or any odd number of arbitrary half-size-14 cores, all m,k. Also odd numbers of C4 cores, all m,k.'}
 (ROOT/'results'/'mixed_replication_validation.json').write_text(json.dumps(result,indent=2),encoding='utf-8');(ROOT/'results'/'mixed_replication_examples.json').write_text(json.dumps(examples,indent=2),encoding='utf-8');print(json.dumps(result,indent=2))
if __name__=='__main__':main()

