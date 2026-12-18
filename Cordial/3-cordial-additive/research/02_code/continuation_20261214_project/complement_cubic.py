"""All-n constructor for Ala with a simple (n-3)-regular core, n>=4."""
from pathlib import Path
import json,argparse,sys
HERE=Path(__file__).resolve().parent
for candidate in [HERE.parent/'continuation_20261212_t3_general',HERE.parent.parent/'continuation_20261212_t3_general/code']:
    if (candidate/'cubic_constructor.py').exists():sys.path.insert(0,str(candidate));break
from cubic_constructor import construct
def construct_complement(adjacency,m,k):
    n=len(adjacency)
    if n<4 or m<1 or k<1:raise ValueError('n>=4 and positive outer sizes required')
    degree=[0]*n
    for row in adjacency:
        if len(row)!=n-3 or len(set(row))!=len(row)or any(not 0<=j<n for j in row):raise ValueError('simple (n-3)-regular rows required')
        for j in row:degree[j]+=1
    if degree!=[n-3]*n:raise ValueError('column degree')
    missing=[[j for j in range(n)if j not in set(row)]for row in adjacency]
    w=construct(missing);B=w['B'];C=w['C']
    if n%3==0:A=[i%3 for i in range(m)];D=[(m+i)%3 for i in range(k)]
    else:
        table=json.loads((HERE/'complement_tails.json').read_text())
        row=next(x for x in table if (x['r'],x['s'],x['l'])==(m%3,n%3,k%3))
        A=[i%3 for i in range(m-(m%3 or 3))]+[int(x)for x in row['X']]
        D=[i%3 for i in range(k-(k%3 or 3))]+[int(x)for x in row['Y']]
        B=[(x+row['b'])%3 for x in B];C=[(x+row['c'])%3 for x in C]
    return {'m':m,'n':n,'k':k,'t':n-3,'A':A,'B':B,'C':C,'D':D}
if __name__=='__main__':
    p=argparse.ArgumentParser(__doc__);p.add_argument('input');p.add_argument('m',type=int);p.add_argument('k',type=int);p.add_argument('output');a=p.parse_args()
    g=json.loads(Path(a.input).read_text());adj=g.get('adjacency')
    if adj is None:adj=[[j for j,x in enumerate(row)if x=='1']for row in g['rows']]
    out=Path(a.output);out.parent.mkdir(parents=True,exist_ok=True);out.write_text(json.dumps(construct_complement(adj,a.m,a.k),indent=2))
