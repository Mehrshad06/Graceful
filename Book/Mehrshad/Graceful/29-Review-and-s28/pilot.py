from pathlib import Path
import json,subprocess,sys

from pathlib import Path
import subprocess,json,time,collections
HERE=Path(__file__).resolve().parent
def partitions(n,lo=2):
    if n==0:yield ()
    for r in range(lo,n+1):
        for rest in partitions(n-r,r):yield (r,)+rest
def normalize(row):
    n=row['n'];edges=[tuple(e) for e in row['edges']];C=row['C_offsets'];mode=row['mode']
    assert len(edges)==2*n and len(set(edges))==2*n
    adj=[[] for _ in range(2*n)]
    for b,c in edges:adj[b].append(n+c);adj[n+c].append(b)
    assert all(len(a)==2 for a in adj)
    target=list(range(1,2*n))+[2*n+1] if mode==0 else [0]+list(range(2,2*n+1)) if mode==1 else list(range(1,2*n+1))
    assert sorted(C[c]-b for b,c in edges)==target
    seen=set();components=[]
    for start in range(n):
        if start in seen:continue
        bs=[];cs=[];b=start;previous_c=None
        while True:
            bs.append(b);seen.add(b)
            c=next(x for x in adj[b] if x!=previous_c)
            cs.append(c-n);seen.add(c)
            next_b=next(x for x in adj[c] if x!=b)
            if next_b==start:break
            previous_c=c;b=next_b
        components.append((len(bs),bs,[cs[-1]]+cs[:-1]))
    components.sort(key=lambda x:(x[0],x[1]))
    assert [x[0] for x in components]==row['parts']
    B=[b for r,bs,cs in components for b in bs]
    newC=[C[c] for r,bs,cs in components for c in cs]
    got=[];off=0
    for r,bs,cs in components:
        got.extend(newC[off+j]-B[off+i] for i in range(r) for j in [i,(i+1)%r]);off+=r
    assert sorted(got)==target
    return {'n':n,'mode':mode,'parts':row['parts'],'B':B,'C':newC,'core_difference_offsets':target,'source_nodes':row['nodes']}

for s in range(27,41):
 for r in [0,1]:
  c=3*s+2*r
  if c%4==0 and r==0:continue
  opts=[u for u in range(c) if u%4==int(c%4==3)] if c%2 else list(range(0,c,2))
  for seed in range(1,13):
   u=opts[(7*seed)%len(opts)]
   cmd=['./split.exe' if c%4 else './plain.exe',','.join(['2']*r+['3']*s),str(0 if c%2 else 2),'0.18',str(seed),str(u)]
   raw=json.loads(subprocess.check_output(cmd))
   if raw['status']=='FOUND':
    a=normalize(raw);a.update(U=u if c%4 else None,r=r,s=s)
    Path(f'trial-s{s}r{r}.json').write_text(json.dumps(a))
    break
  print(s,r,seed,raw['status'],flush=True)
