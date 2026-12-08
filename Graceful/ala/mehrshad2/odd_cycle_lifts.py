"""Odd edge-dependent lifts; unlike disjoint replication they can lengthen cycles."""
from pathlib import Path
from itertools import product
from collections import defaultdict
import json,math,random
from audit_t2 import R
from general_t2 import verify
from replication import is_alpha
from trade_formulas import construct
ROOT=Path(__file__).resolve().parent

def lift(seed,parts,s,voltages):
 if s<1 or s%2==0:raise ValueError('s positive odd')
 A,B,C,D=seed;n=len(B);h=(s-1)//2;q=n*(len(A)+len(D)+2)
 if not verify(len(A),len(D),parts,sum(seed,[])) or not is_alpha(seed) or max(A)!=q or min(C)-max(B)<2:raise ValueError('seed premises')
 if len(voltages)!=n or any(len(v)!=2 or any(z not in (0,1) for z in v) for v in voltages):raise ValueError('each base B edge has a 0/1 voltage')
 psi=lambda a:a//2 if a%2==0 else (a+s)//2
 Bs=[s*B[i]+psi(a) for a in range(s) for i in range(n)];Cs=[s*C[i]+a-h for a in range(s) for i in range(n)]
 es=[];offset=0;expected=[]
 for r in parts:
  net=0
  for i in range(r):
   v0,v1=voltages[offset+i];net+=v1-v0
   for a in range(s):
    es.append((a*n+offset+i,((a+v0)%s)*n+offset+i))
    es.append((a*n+offset+i,((a+v1)%s)*n+offset+(i+1)%r))
  d=math.gcd(s,net);expected.extend([r*s//d]*d);offset+=r
 # Canonicalize the lifted core and transport the labels.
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
 blocks.sort(key=lambda p:(len(p[0]),p[0]));actual=[len(b) for b,c in blocks]
 assert actual==sorted(expected)
 L=[[s*x for x in A],[Bs[i] for b,c in blocks for i in b],[Cs[j] for b,c in blocks for j in c],[s*x+h for x in D]]
 assert verify(len(A),len(D),actual,sum(L,[]))
 return L,actual

def mode_voltages(parts,modes):
 vs=[]
 for r,mode in zip(parts,modes):
  # mode=0 leaves s copies; mode=1 joins them into one longer cycle.
  vs.extend([[0,int(i<mode)] for i in range(r)])
 return vs

if __name__=='__main__':
 checks=0;examples=[]
 for m,k,s in product([1,2,5],[1,3,6],[1,3,5,7,9,15]):
  for t in [0,1,2]:
   L,p=lift(R(m,2,k),[2],s,mode_voltages([2],[t]));checks+=1
   if m==k==1 and s in [3,5] and t==1:examples.append({'m':m,'k':k,'s':s,'parts':p,'labels':L})
 certs=json.loads((ROOT/'results'/'R_trade_formula_certificates.json').read_text());rng=random.Random(20261112)
 for _ in range(200):
  cert=rng.choice(certs);m=rng.randrange(1,8);k=rng.randrange(1,8);s=rng.choice([3,5,7,9,15,21]);modes=[rng.randrange(min(r,s)+1) for r in cert['parts']]
  L,p=lift(construct(m,k,cert),cert['parts'],s,mode_voltages(cert['parts'],modes));checks+=1
  if len(examples)<8:examples.append({'m':m,'k':k,'s':s,'base_parts':cert['parts'],'modes':modes,'parts':p,'labels':L})
 result={'checks':checks,'failures':0,'proof':'documents/proofs/PROOFS_odd_cycle_lifts.md','claim':'A base cycle of half-length r with net 0/1 voltage v lifts to gcd(s,v) cycles of half-length rs/gcd(s,v), and the explicit Ala labeling remains graceful.'}
 (ROOT/'results'/'odd_cycle_lift_validation.json').write_text(json.dumps(result,indent=2),encoding='utf-8');(ROOT/'results'/'odd_cycle_lift_examples.json').write_text(json.dumps(examples,indent=2),encoding='utf-8');print(json.dumps(result,indent=2))
