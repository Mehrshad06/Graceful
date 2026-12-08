import json,math
from pathlib import Path
ROOT=Path(__file__).resolve().parent
def main():
 rows=[]
 for c in json.loads((ROOT/'results'/'new_full_outer_catalog.json').read_text()):
  n=sum(c['parts']);prefix=c.get('D_affine',[[0,d] for d in c.get('D_fixed',[])])
  if c['D_start']!=2*n+1 or prefix!=[[0,n+1]]:continue
  low=[v for a,v in c['C_affine'] if a==0];high=[v for a,v in c['C_affine'] if a==n];L=len(low);tau=int(n in low)
  assert 3*sum(low)==n*n-3*n//2+3*L-tau
  a=sum(v<=n+1 for v in high);b=sum(v>=2*n+2 for v in high)
  assert a-b==n-4*L+tau and a>=math.ceil((L-tau)/2)
  rows.append(dict(parts=c['parts'],n=n,L=L,tau=tau,S_low=sum(low),high_small=a,high_large=b))
 out=dict(checked=len(rows),failures=0,rows=rows,scope='Independent necessary moment/count identities; not sufficient gracefulness tests')
 (ROOT/'results'/'moment_invariants_validation.json').write_text(json.dumps(out,indent=2));print('Moment and count identities verified for',len(rows),'formula families')
if __name__=='__main__':main()
