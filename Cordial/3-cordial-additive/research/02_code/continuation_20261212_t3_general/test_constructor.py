"""Reproducible structured/random graph audit, invalid inputs, full Ala checks."""
from pathlib import Path
import argparse,json,random,time
from cubic_constructor import construct
from ala_constructor import construct_ala
from verify_cubic import verify
p=argparse.ArgumentParser();p.add_argument('--output-dir',required=True);a=p.parse_args()
OUT=Path(a.output_dir).resolve();OUT.mkdir(parents=True,exist_ok=True)
rng=random.Random(20261212);start=time.perf_counter();samples=[]
def random_core(n):
    perms=[]
    for t in range(3):
        while True:
            q=list(range(n));rng.shuffle(q)
            if all(all(q[i]!=old[i]for old in perms)for i in range(n)):break
        perms.append(q)
    return [[p[i]for p in perms]for i in range(n)]
def verify_ala(adj,w):
    n=len(adj);V=[0,0,0];E=[0,0,0]
    for layer in ['A','B','C','D']:
        for x in w[layer]:assert x in (0,1,2);V[x]+=1
    for x in w['A']:
        for y in w['B']:E[(x+y)%3]+=1
    for b,row in enumerate(adj):
        for c in row:E[(w['B'][b]+w['C'][c])%3]+=1
    for x in w['C']:
        for y in w['D']:E[(x+y)%3]+=1
    assert max(V)-min(V)<=1 and max(E)-min(E)<=1
    assert sum(E)==n*(len(w['A'])+len(w['D'])+3)
    return {'V':V,'E':E}
for n in range(3,121):
    samples.append(('circulant',[[i,(i+1)%n,(i+2)%n]for i in range(n)]))
    if n>=4:samples.append(('no_rainbow_neighborhood_family',[[i,(i+1)%n,(i+3)%n]for i in range(n)]))
    for _ in range(2):samples.append(('random',random_core(n)))
for n in [300,1000,5000,10000]:
    for _ in range(2):samples.append(('large_random',random_core(n)))
cores=outer=0;cases={};largest=0;example=None
for name,adj in samples:
    w=construct(adj);verify(adj,w);cores+=1;n=len(adj);largest=max(largest,n)
    cases[w['root_case']]=cases.get(w['root_case'],0)+1
    if n<=24:
        for m in range(1,10):
            for k in range(1,10):verify_ala(adj,construct_ala(adj,m,k));outer+=1
    if n==14 and name=='no_rainbow_neighborhood_family':
        full=construct_ala(adj,2,4);example={'adjacency':adj,'witness':full,'direct_counts':verify_ala(adj,full)}
bad=[[[0,0,1]for _ in range(3)],[[0,1,2]for _ in range(4)],[[0,1,5]for _ in range(3)]]
rejected=0
for g in bad:
    try:construct(g)
    except ValueError:rejected+=1
    else:raise AssertionError('invalid core accepted')
assert example is not None
(OUT/'example_n14.json').write_text(json.dumps(example,indent=2),encoding='utf8')
report={'status':'PASS','seed':20261212,'constructed_cores':cores,'largest_n':largest,'full_ala_direct_checks':outer,'invalid_inputs_rejected':rejected,'root_cases':cases,'seconds':time.perf_counter()-start,'tests_are_not_the_all_n_proof':True}
(OUT/'constructor_validation.json').write_text(json.dumps(report,indent=2),encoding='utf8');print(json.dumps(report))
