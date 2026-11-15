from pathlib import Path
import json
from general_t2 import verify
from replication import is_alpha
root=Path(__file__).resolve().parent
rows=json.loads((root/'results'/'general_t2_census.json').read_text())
for x in rows:
 if x['status']!='FOUND':continue
 m=x['m'];n=x['n'];k=x['k'];q=x['q'];flat=x['labels'];flat=[q-z for z in flat] if flat[0]==0 else flat
 L=[flat[:m],flat[m:m+n],flat[m+n:m+2*n],flat[m+2*n:]]
 if max(L[0])==q and is_alpha(L):print(m,n,k,x['parts'],min(L[2])-max(L[1]),L)
