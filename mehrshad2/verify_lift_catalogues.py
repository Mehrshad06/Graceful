"""Check finite lift catalogues directly, without any permutation search."""
from pathlib import Path
from itertools import product
import json
from lift_permutations import comp,inv,shape
from permutation_lifts import integer_partitions,representative,split_with_catalogue
from audit_t2 import R
from general_t2 import verify
ROOT=Path(__file__).resolve().parent

def normalize_nine():
 raw=json.loads((ROOT/'results'/'nine_fold_catalogue_experiment.json').read_text())['rows']
 return [dict(partition=row['partition'],monodromy=representative(row['partition']),**row['permutations']) for row in raw if row['found']]

if __name__=='__main__':
 counts=[];tables={7:json.loads((ROOT/'results'/'seven_fold_catalogue.json').read_text()),9:normalize_nine()}
 (ROOT/'results'/'nine_fold_catalogue.json').write_text(json.dumps(tables[9],indent=2),encoding='utf-8')
 for s,rows in tables.items():
  h=(s-1)//2;psi=[a//2 if a%2==0 else (a+s)//2 for a in range(s)];keys=['pi0_B0','pi1_B0','pi0_B1','pi1_last_B'];actual=[];checks=0
  for row in rows:
   part=tuple(row['partition']);actual.append(part)
   for key in keys:
    p=row[key];assert sorted(p)==list(range(s));assert sorted(p[a]-psi[a] for a in range(s))==list(range(-h,h+1))
   p0,p1,p2,p3=[row[key] for key in keys];rho=comp(comp(inv(p0),p3),comp(inv(p2),p1));assert rho==representative(part);assert shape(rho)==part
  assert len(set(actual))==len(actual) and set(actual)==set(integer_partitions(s))
  cat={tuple(row['partition']):row for row in rows}
  for r,m,k,choice in product([2,6,10],[1,3],[1,4],cat):
   L,parts=split_with_catalogue(R(m,r,k),[r],s,[choice],cat);assert verify(m,k,parts,sum(L,[]));checks+=1
  # The r=3 seed is independent of R and gives an odd total n after lifting.
  seed=[[12],[0,1,2],[4,6,10],[3]]
  for choice in cat:
   L,parts=split_with_catalogue(seed,[3],s,[choice],cat);assert verify(1,1,parts,sum(L,[]));checks+=1
   n=3*s
   LL=[[4*n+j*n for j in range(5)],L[1],L[2],L[3]];assert verify(5,1,parts,sum(LL,[]));checks+=1
  counts.append({'s':s,'catalogue_rows_verified':len(rows),'complete_partition_coverage':True,'full_graph_checks':checks})
  lines=[f'# {s}-fold cycle-splitting catalogue','', 'Permutation lists use indices 0 through '+str(s-1)+'. Each row is independently checked by verify_lift_catalogues.py.','', '| Partition | pi0(B0) | pi1(B0) | pi0(B1) | pi1(last B) |','|---|---|---|---|---|']
  for row in rows:lines.append('| '+'+'.join(map(str,row['partition']))+' | '+' | '.join(' '.join(map(str,row[key])) for key in keys)+' |')
  (ROOT/f'LIFT_CATALOGUE_{s}.md').write_text('\n'.join(lines),encoding='utf-8')
 result={'catalogues':counts,'search_performed':False,'full_goal_complete':False}
 (ROOT/'results'/'lift_catalogue_verification.json').write_text(json.dumps(result,indent=2),encoding='utf-8');print(json.dumps(result,indent=2))
