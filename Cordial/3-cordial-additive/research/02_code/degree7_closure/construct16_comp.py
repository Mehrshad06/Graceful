"""A separate complement-transfer implementation. Frozen n16_degree7 files are read-only."""
from pathlib import Path
from itertools import combinations
from functools import lru_cache
import json,importlib.util,sys
from construct import verify
HERE=Path(__file__).resolve().parent
ROOT=HERE.parents[1]if HERE.parent.name=='02_code'else Path('C:/0Me/IUST/Graceful/Cordial/3-cordial-additive/research')
CERT=HERE if (HERE/'terminal16_comp.json').exists()else ROOT/'03_certificates/degree7_closure'
@lru_cache(None)
def frozen():
    path=ROOT/'02_code/n16_degree7/solve_n16.py'
    spec=importlib.util.spec_from_file_location('frozen_n16_readonly',path)
    mod=importlib.util.module_from_spec(spec);spec.loader.exec_module(mod)
    return mod
def solve(g,m,k):
    assert len(g)==16 and all(len(row)==9 for row in g)
    work=[sorted(set(range(16))-set(row))for row in g];F=frozen()
    component=F.k7_component(work)
    if component:
        B,C=F.split_middle(work,component);kind='K7_COMPONENT_16_COMPLEMENT'
    else:
        cols=[{i for i,row in enumerate(work)if j in row}for j in range(16)]
        reps=list({tuple(sorted(c)):j for j,c in enumerate(cols)}.values())
        options=list(combinations(reps,6))
        cost=lambda J:sum(len(cols[i]&cols[j])for i,j in combinations(J,2))
        low=min(map(cost,options));classes={tuple(v['rows']):v['status']for v in F.data('closed_cases.json')}
        for J in options:
            if cost(J)!=low:continue
            J,r,I=F.pattern(cols,J)
            s=classes.get(r)
            if s in ('EXCLUDED_EXACT_DUAL','K7_PLUS_NINE'):continue
            if s=='TERMINAL_AWARE':
                rec=next(v for v in json.loads((CERT/'terminal16_comp.json').read_text())if v['m']==1+(m-1)%3 and v['k']==1+(k-1)%3)
                B=[0]*16
                for i,c in zip(I,rec['B']):B[i]=c
                C,E,H=F.fill_c(work,B,J)
                row=next(v for v in rec['records']if v['error']==E)
                z=row['reserve_word']
                for j in J:C[j]=z%3;z//=3
                A=[i for i,n in enumerate(row['A'])for _ in range(n)]+[0,1,2]*((m-1)//3)
                D=[i for i,n in enumerate(row['D'])for _ in range(n)]+[0,1,2]*((k-1)//3)
                w=dict(n=16,t=9,m=m,k=k,A=A,B=B,C=C,D=D)
                return dict(status='YES',method='TERMINAL_AWARE_16_COMPLEMENT',witness=w,verification=verify(g,w))
            local=F.coloring(r);B=[0]*16
            for i,c in zip(I,local):B[i]=c
            C,E,H=F.fill_c(work,B,J)
            word=next(w for w in F.WORDS if F.contribution([H[j]for j in J],w)==tuple(14+x for x in E))
            for j,c in zip(J,word):C[j]=c
            kind='UNIFORM_72_16_COMPLEMENT';break
        else:raise RuntimeError('Minimum-tie theorem failed')
    sys.path.insert(0,str(ROOT/'02_code/continuation_20261216_unrestricted_outer'))
    from core_completion import complete
    w=complete(16,9,B,C,m,k)
    return dict(status='YES',method=kind,witness=w,verification=verify(g,w))

