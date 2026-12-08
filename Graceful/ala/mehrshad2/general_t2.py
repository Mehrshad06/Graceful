from pathlib import Path
from collections import Counter
import json,subprocess,csv
ROOT=Path(__file__).resolve().parent

def partitions(n,lo=2):
 if n==0: yield ()
 for x in range(lo,n+1):
  for rest in partitions(n-x,x): yield (x,)+rest

def build_edges(m,k,parts):
 n=sum(parts); es=[]
 for a in range(m):
  for b in range(n): es.append((a,m+b))
 off=0
 for r in parts:
  for i in range(r):
   es.extend([(m+off+i,m+n+off+i),(m+off+i,m+n+off+(i+1)%r)])
  off+=r
 for c in range(n):
  for d in range(k): es.append((m+n+c,m+2*n+d))
 return es

def verify(m,k,parts,lab):
 n=sum(parts);q=n*(m+k+2);es=build_edges(m,k,parts)
 if len(lab)!=m+2*n+k or len(set(lab))!=len(lab): return False
 if any(type(x)!=int or x<0 or x>q for x in lab): return False
 return sorted(abs(lab[u]-lab[v]) for u,v in es)==list(range(1,q+1))

def solve(m,k,parts,seconds=1,sym=1):
 r=subprocess.run([str(ROOT/'solvers/t2_exact.exe'),str(m),str(k),','.join(map(str,parts)),str(seconds),str(sym)],capture_output=True,text=True,check=True,timeout=seconds+5)
 row=json.loads(r.stdout)
 if row['status']=='FOUND':
  if not verify(m,k,parts,row['labels']): raise AssertionError(row)
  row['independently_verified']=True
 return row

def main():
 out=ROOT/'results';out.mkdir(exist_ok=True); rows=[]
 for n in range(3,9):
  for parts in partitions(n):
   for m in range(1,4):
    for k in range(m,4): rows.append(solve(m,k,parts,1))
  print('n',n,dict(Counter(x['status'] for x in rows if x['n']==n)),flush=True)
 (out/'general_t2_census.json').write_text(json.dumps(rows,indent=2),encoding='utf-8')
 with (out/'general_t2_census.csv').open('w',newline='',encoding='utf-8') as f:
  w=csv.writer(f);w.writerow(['m','n','k','cycle_half_lengths','status','nodes','seconds'])
  for r in rows:w.writerow([r['m'],r['n'],r['k'],'+'.join(map(str,r['parts'])),r['status'],r['nodes'],r['seconds']])
 tests=[]
 for m,k,parts in [(1,1,(3,)),(1,2,(3,)),(1,1,(2,2)),(2,2,(2,2)),(1,1,(2,3))]:
  a=solve(m,k,parts,3,1);b=solve(m,k,parts,3,0)
  tests.append({'m':m,'k':k,'parts':parts,'sym_status':a['status'],'no_sym_status':b['status']})
  assert a['status']==b['status']=='FOUND'
 zero=solve(1,1,(8,),0);assert zero['status']=='UNKNOWN'
 # Detect corrupted witnesses and broken bounds; do not just test happy paths.
 a=solve(1,1,(3,),2)['labels'];assert verify(1,1,(3,),a)
 bad=a.copy();bad[0]=bad[1];assert not verify(1,1,(3,),bad)
 bad=a.copy();bad[0]=99;assert not verify(1,1,(3,),bad)
 assert len(set(build_edges(1,1,(2,2))))==16
 summary={'counts':dict(Counter(r['status'] for r in rows)),'cases':len(rows),'core_types':sum(len(list(partitions(n))) for n in range(3,9)),'symmetry_checks':tests,'zero_time_status':zero['status'],'negative_verifier_checks':'passed','scope':'n=3..8, 1<=m<=k<=3, every 2-regular bipartite simple core up to isomorphism; 1 second per instance; FOUND is a witness, not a general formula'}
 (out/'general_t2_summary.json').write_text(json.dumps(summary,indent=2),encoding='utf-8');print(json.dumps(summary,indent=2))
if __name__=='__main__':main()
