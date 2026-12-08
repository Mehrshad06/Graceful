from pathlib import Path
from collections import defaultdict
import json
from audit_t2 import R
from general_t2 import verify
ROOT=Path(__file__).resolve().parent

def canonical_orders(n,es):
 adjB=defaultdict(list);adjC=defaultdict(list)
 for b,c in es:adjB[b].append(c);adjC[c].append(b)
 seen=set();comps=[]
 for start in range(n):
  if start in seen:continue
  bs=[];cs=[];b=start;prev=None
  while True:
   seen.add(b);bs.append(b)
   choices=[c for c in adjB[b] if c!=prev];c=min(choices);cs.append(c)
   nb=next(x for x in adjC[c] if x!=b)
   if nb==start:break
   prev=c;b=nb
  comps.append((bs,[cs[-1]]+cs[:-1]))
 comps.sort(key=lambda bc:(len(bc[0]),bc[0]))
 return [len(b) for b,c in comps],sum((b for b,c in comps),[]),sum((c for b,c in comps),[])

def construct(m,k,cert):
 n=cert['n'];A,B,C,D=R(m,n,k)
 return [A,[B[i] for i in cert['B_indices']],[C[i] for i in cert['C_indices']],D]

def main():
 rows=json.loads((ROOT/'results'/'R_fixed_sets_core_trades.json').read_text());certs=[];tests=0
 for extra in json.loads((ROOT/'results'/'targeted_R_trades.json').read_text()):
  if extra['status']=='FOUND':
   row=next(x for x in rows if x['n']==extra['n']);row['examples']['+'.join(map(str,extra['parts']))]=extra['edges']
 for row in rows:
  n=row['n']
  for part,es in row['examples'].items():
   parts,bo,co=canonical_orders(n,es);cert={'n':n,'parts':parts,'B_indices':bo,'C_indices':co,'basis':'R fixed-label-set core trade at k=1'}
   for m in range(1,9):
    for k in range(1,17):
     L=construct(m,k,cert);assert verify(m,k,parts,sum(L,[]));tests+=1
   certs.append(cert)
 (ROOT/'results'/'R_trade_formula_certificates.json').write_text(json.dumps(certs,indent=2),encoding='utf-8')
 table=['# Core-trade formulas from the R label sets','', 'Every row is a formula valid for all positive m,k, with fixed n and core partition. It is NOT a formula for arbitrary n.','', '| n | cycle half-lengths | B index order | C index order |','|---|---|---|---|']
 for c in certs:
  table.append('|'+str(c['n'])+'|'+'+'.join(map(str,c['parts']))+'|'+' '.join(map(str,c['B_indices']))+'|'+' '.join(map(str,c['C_indices']))+'|')
 table.extend(['','Use f(A), f(D) from R, f(b_i)=B_indices[i], and f(c_i)=R_C(C_indices[i]; n,k). R_C is the three-branch formula in REVIEW_FA.md.','',f'Validation: {len(certs)} certificates, {tests} complete independent integer graph checks. The mathematical parameter extension is proved in PROOFS_R_trades.md.'])
 (ROOT/'documents/proofs/R_TRADE_FORMULAS.md').write_text('\n'.join(table),encoding='utf-8')
 print(json.dumps({'certificates':len(certs),'parameter_checks':tests,'n_counts':{n:sum(c['n']==n for c in certs) for n in [6,10,14]}},indent=2))
if __name__=='__main__':main()

