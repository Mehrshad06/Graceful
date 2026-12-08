"""Verify the finite certificate hypotheses used for the unbounded m,k theorem.
This performs no search and needs only the standard Python library.
"""
from pathlib import Path
from collections import Counter
import json
from itertools import product
from audit_t2 import R
from general_t2 import partitions,verify,build_edges
from replication import odd_replicate
ROOT=Path(__file__).resolve().parent

def check(c):
 n=c['n'];parts=c['parts'];b=c['B_indices'];cp=c['C_indices'];h=(n-2)//4;r=n//2
 assert sum(parts)==n and n%4==2
 assert sorted(b)==sorted(cp)==list(range(n))
 A,oldB,oldC,D=R(1,n,1);C=[oldC[i] for i in cp]
 low=set(range(h+1,h+r+1));vlow=[];vhigh=[];offset=0
 for length in parts:
  for i in range(length):
   for j in [i,(i+1)%length]:
    d=C[offset+j]-b[offset+i]
    (vlow if cp[offset+j] in low else vhigh).append(d)
  offset+=length
 assert sorted(vlow)==list(range(r+1,r+n+1))
 assert sorted(vhigh)==list(range(2*n+1,3*n+1))
 assert verify(1,1,parts,A+b+C+D)
 checks=0
 for m,k,s in product([1,3,8],[1,2,9],[1,3,5]):
  A,BB,CC,D=R(m,n,k);L=[A,[BB[i] for i in b],[CC[i] for i in cp],D]
  lab,rep_parts=odd_replicate(L,parts,s)
  assert verify(m,k,rep_parts,sum(lab,[]));checks+=1
 return checks

if __name__=='__main__':
 cs=json.loads((ROOT/'results'/'R_trade_formula_certificates.json').read_text());checks=sum(check(c) for c in cs);coverage={}
 for n in [10,14]:
  actual=[tuple(c['parts']) for c in cs if c['n']==n];required=list(partitions(n))
  assert len(actual)==len(set(actual)) and set(actual)==set(required)
  coverage[n]={'required_partitions':len(required),'verified_certificates':len(actual),'complete':True}
 result={'certificates_verified':len(cs),'complete_core_coverage':coverage,'odd_replication_parameter_checks':checks,'search_performed':False,'proof_scope':'For n=10 and n=14 every 2-regular bipartite core and all positive m,k; also odd replicated cores via proved replication lemma.'}
 (ROOT/'results'/'trade_certificate_verification.json').write_text(json.dumps(result,indent=2),encoding='utf-8');print(json.dumps(result,indent=2))
