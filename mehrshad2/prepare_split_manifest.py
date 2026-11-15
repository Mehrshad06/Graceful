"""Residue-stratified examples; UNKNOWN is never a nongracefulness label."""
import csv,json
from collections import Counter
from pathlib import Path
from n5_frontier_formulas import construct,UnprovedCase
from general_t2 import verify
ROOT=Path(__file__).resolve().parent
def main():
 rows=[];counts=Counter()
 for parts in [(5,),(2,3)]:
  for m in range(1,18):
   for k in range(1,18):
    try:
     L=construct(m,k,parts);assert verify(m,k,parts,sum(L,[]));status='PROVED_FORMULA'
    except UnprovedCase:status='UNRESOLVED_BY_CURRENT_FORMULAS'
    row=dict(m=m,k=k,n=5,t=2,parts='+'.join(map(str,parts)),m_mod2=m%2,k_mod2=k%2,n_mod4=1,status=status);rows.append(row)
    counts[(row['parts'],m%2,k%2,status)]+=1
 with (ROOT/'results'/'parameter_split_manifest.csv').open('w',newline='') as f:
  w=csv.DictWriter(f,fieldnames=list(rows[0]));w.writeheader();w.writerows(rows)
 out=dict(rows=len(rows),counts=[dict(parts=p,m_mod2=m,k_mod2=k,status=st,count=count) for (p,m,k,st),count in sorted(counts.items())],scope='Coverage of current proved formulas, not a binary gracefulness classification; no negative samples.')
 (ROOT/'results'/'parameter_split_manifest.json').write_text(json.dumps(out,indent=2));print('Saved',len(rows),'stratified cases')
if __name__=='__main__':main()
