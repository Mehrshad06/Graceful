"""Construct additive 3-cordial labels of Ala(m,G,k), cubic core G, all n>=3."""
from pathlib import Path
import argparse,json
from cubic_constructor import construct

def construct_ala(adjacency,m,k):
    if not isinstance(m,int) or not isinstance(k,int) or min(m,k)<1:raise ValueError('positive outer sizes required')
    w=construct(adjacency);n=w['n'];B=w['B'];C=w['C']
    if n%3==0:
        A=[i%3 for i in range(m)];D=[(m+i)%3 for i in range(k)]
    else:
        tails=json.loads(Path(__file__).with_name('outer_tails.json').read_text())
        row=next(x for x in tails if (x['r'],x['s'],x['l'])==(m%3,n%3,k%3))
        mb=m%3 or 3;kb=k%3 or 3
        A=[i%3 for i in range(m-mb)]+[int(x)for x in row['X']]
        D=[i%3 for i in range(k-kb)]+[int(x)for x in row['Y']]
        B=[(x+row['b'])%3 for x in B];C=[(x+row['c'])%3 for x in C]
    return {'m':m,'n':n,'k':k,'t':3,'A':A,'B':B,'C':C,'D':D,'core_root_case':w['root_case']}
if __name__=='__main__':
    p=argparse.ArgumentParser(__doc__);p.add_argument('input');p.add_argument('m',type=int);p.add_argument('k',type=int);p.add_argument('output');a=p.parse_args()
    g=json.loads(Path(a.input).read_text());adj=g.get('adjacency')
    if adj is None:adj=[[j for j,x in enumerate(r) if x=='1']for r in g['rows']]
    Path(a.output).write_text(json.dumps(construct_ala(adj,a.m,a.k),indent=2),encoding='utf8')
