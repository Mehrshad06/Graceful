"""Exact global minimization; local minima are never substituted for global ones."""
from collections import Counter
from fractions import Fraction
from itertools import combinations
from pathlib import Path
import csv
import json
import math
import random
import subprocess
import sys

ROOT=Path(__file__).resolve().parent
sys.path.insert(0,str(ROOT.parent/'general_t_attack'))
from search import circulant, fixtures, mask, union
from verify import row_target, spectrum

RNG=random.Random(2026123007)

def random_regular(n,t):
    rows=[set((i+j)%n for j in range(t)) for i in range(n)]
    for _ in range(30*n*t):
        a,b=RNG.sample(range(n),2)
        c,d=RNG.choice(sorted(rows[a])),RNG.choice(sorted(rows[b]))
        if c!=d and d not in rows[a] and c not in rows[b]:
            rows[a].remove(c);rows[a].add(d)
            rows[b].remove(d);rows[b].add(c)
    return [mask(row) for row in rows]

def inputs():
    for name,rows in fixtures():
        if len(rows)<=20: yield name,rows
    for n in range(8,21):
        for t in range(4,n-3):
            for rep in range(12): yield f'random_{n}_{t}_{rep}',random_regular(n,t)
    for n in range(21,25):
        for t in sorted({4,5,n//2,n-5,n-4}):
            yield f'large_{n}_{t}',random_regular(n,t)
    for n in range(21,25):
        yield f'disconnected_large_{n}',union([circulant(5,range(5)),circulant(n-5,range(5))])

def run():
    records=[]
    payload=[]
    for name,rows in inputs():
        n=len(rows);t=rows[0].bit_count()
        label,p,r,h=row_target(n,t)
        item={'id':len(records),'name':name,'rows':rows,'n':n,'t':t,'row':label,'p':p,'r':r,'h':h}
        records.append(item)
        payload.append(' '.join(map(str,[item['id'],n,t,p,r,h,*rows])))
    (ROOT/'inputs.json').write_text(json.dumps({'seed':2026123007,'records':records},indent=2),encoding='utf-8')
    with (ROOT/'global_minima.csv').open('w',encoding='utf-8',newline='') as output:
        subprocess.run([str(ROOT/'engine.exe')],input='\n'.join(payload)+'\n',text=True,stdout=output,check=True)
    verify()

def verify():
    records=json.loads((ROOT/'inputs.json').read_text(encoding='utf-8'))['records']
    results=list(csv.DictReader((ROOT/'global_minima.csv').open()))
    assert len(records)==len(results)
    counts=Counter()
    bad=[]
    for item,line in zip(records,results):
        values={k:int(v) for k,v in line.items()}
        assert item['id']==values['id']
        n,t,r,p,h=item['n'],item['t'],item['r'],item['p'],item['h']
        rows=item['rows']
        assert values['leaves']==math.comb(n,r)
        selected=values['first_T']
        weights=[(row&selected).bit_count() for row in rows]
        assert selected.bit_count()==r and sum(weights)==r*t
        assert sum(x*x for x in weights)==values['min_phi']
        variance=Fraction(sum(x*x for x in weights),n)-Fraction(r*t,n)**2
        bound=Fraction(r*t*(n-r)*(n-t),n*n*(n-1))
        assert variance<=bound
        columns=[{i for i,row in enumerate(rows) if row>>j&1} for j in range(n)]
        scores=[sum(weights[i] for i in col) for col in columns]
        for c in range(n):
            if not selected>>c&1: continue
            for d in range(n):
                if selected>>d&1:continue
                q=len(columns[c]-columns[d])
                assert scores[c]-scores[d]<=q
                other=selected^(1<<c)^(1<<d)
                other_phi=sum((row&other).bit_count()**2 for row in rows)
                assert other_phi-values['min_phi']==2*(scores[d]-scores[c]+q)
                counts['swap_identities']+=1
        if values['bad_minimizers']:
            bad_selection=values['first_bad']
            bad_weights=[(row&bad_selection).bit_count() for row in rows]
            assert sum(x*x for x in bad_weights)==values['min_phi']
            assert h not in spectrum(bad_weights)[p]
            bad.append({**item,**values,'weights':bad_weights})
        counts['graphs']+=1
        counts['all_subsets_evaluated']+=values['leaves']
        counts['global_minimizers']+=values['minimizers']
        counts['bad_global_minimizers']+=values['bad_minimizers']
        counts['unrepaired_any_swap']+=values['unrepaired_any']
        counts['unrepaired_equal_phi_swap']+=values['unrepaired_level']
        counts['random_graphs']+=item['name'].startswith(('random_','large_'))
        if n<=10:
            pairs=[]
            for choice in combinations(range(n),r):
                selection=mask(choice)
                weights0=[(row&selection).bit_count() for row in rows]
                pairs.append((sum(x*x for x in weights0),h in spectrum(weights0)[p]))
            minimum=min(x for x,_ in pairs)
            expected_phi=Fraction(r*t,1)+Fraction(t*(t-1)*r*(r-1),n-1)
            assert Fraction(sum(phi for phi,_ in pairs),len(pairs))==expected_phi
            minima=[ok for phi,ok in pairs if phi==minimum]
            assert minimum==values['min_phi'] and len(minima)==values['minimizers']
            assert sum(not ok for ok in minima)==values['bad_minimizers']
            counts['independent_python_graphs']+=1
    report={'status':'PASS','counts':dict(counts),'bad_examples':bad}
    (ROOT/'verification.json').write_text(json.dumps(report,indent=2),encoding='utf-8')
    print(json.dumps({'status':'PASS','counts':dict(counts),'bad_graphs':len(bad)}),flush=True)

def extend():
    data=json.loads((ROOT/'inputs.json').read_text(encoding='utf-8'))
    records=data['records']
    RNG.seed(2026123008)
    payload=[]
    for n in range(8,25):
        for t in range(4,n-3):
            for rep in range(12 if n<=20 else 2):
                rows=random_regular(n,t)
                label,p,r,h=row_target(n,t)
                item={'id':len(records),'name':f'random_extra_{n}_{t}_{rep}','rows':rows,
                      'n':n,'t':t,'row':label,'p':p,'r':r,'h':h}
                records.append(item)
                payload.append(' '.join(map(str,[item['id'],n,t,p,r,h,*rows])))
    data['additional_seed']=2026123008
    completed=subprocess.run([str(ROOT/'engine.exe')],input='\n'.join(payload)+'\n',text=True,
                             stdout=subprocess.PIPE,check=True)
    with (ROOT/'global_minima.csv').open('a',encoding='utf-8',newline='') as output:
        output.write(completed.stdout.split('\n',1)[1])
    (ROOT/'inputs.json').write_text(json.dumps(data,indent=2),encoding='utf-8')
    verify()

if __name__=='__main__':
    if '--verify' in sys.argv: verify()
    elif '--extend' in sys.argv: extend()
    else: run()
