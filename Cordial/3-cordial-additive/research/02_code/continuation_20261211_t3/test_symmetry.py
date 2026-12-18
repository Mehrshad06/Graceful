"""Generate reproducible symmetric cubic cores, then certify construction outputs.
The separate C++ verifier independently checks the matrix/witness pairs.
"""
from pathlib import Path
import json,random,argparse
from symmetry_core import construct,canonical
p=argparse.ArgumentParser(__doc__);p.add_argument('--output-dir',required=True)
HERE=Path(p.parse_args().output_dir).resolve();HERE.mkdir(parents=True,exist_ok=True)
rng=random.Random(20261211)

def item(rows,b,c,name):return {'rows':rows,'sigma_B':b,'sigma_C':c,'name':name}
def transpose(g):
    n=len(g['rows'])
    return item([''.join(g['rows'][i][j] for i in range(n)) for j in range(n)],g['sigma_C'],g['sigma_B'],g['name'])
def expand(g,side):
    if side=='C':return transpose(expand(transpose(g),'B'))
    n=len(g['rows']);b=g['sigma_B'];c=g['sigma_C']
    v=next(i for i in range(n) if b[i]==i)
    nb=[j for j in range(n) if g['rows'][v][j]=='1'];first=nb[0]
    nb=[first,c[first],c[c[first]]]
    assert len(set(nb))==3
    old=[i for i in range(n) if i!=v];remap={i:j for j,i in enumerate(old)}
    rows=[r+'00' for i,r in enumerate(g['rows']) if i!=v]
    for j in nb:
        r=['0']*(n+2);r[j]='1';r[n]=r[n+1]='1';rows.append(''.join(r))
    bp=[remap[b[i]] for i in old]+[n,n+1,n-1]
    return item(rows,bp,c+[n,n+1],g['name']+'+expand')
def cyclic(h):
    # A cubic bipartite multigraph is the union of three arbitrary permutations.
    perms=[]
    for _ in range(3):p=list(range(h));rng.shuffle(p);perms.append(p)
    used={};n=3*h;rows=[['0']*n for _ in range(n)]
    for i in range(h):
        for p in perms:
            j=p[i];available=[x for x in range(3) if x not in used.get((i,j),[])]
            voltage=rng.choice(available);used.setdefault((i,j),[]).append(voltage)
            for a in range(3):rows[3*i+a][3*j+(a+voltage)%3]='1'
    action=[3*(i//3)+(i%3+1)%3 for i in range(n)]
    return item([''.join(r) for r in rows],action,action,f'cyclic_base_{h}')
def cube():
    B=[i for i in range(8) if i.bit_count()%2==0];C=[i for i in range(8) if i.bit_count()%2]
    def rotate(i):return ((i<<1)&7)|(i>>2)
    return item([''.join('1' if (b^c).bit_count()==1 else '0' for c in C) for b in B],[B.index(rotate(b)) for b in B],[C.index(rotate(c)) for c in C],'cube')
def five():
    rows=['00111','00111','11100','11010','11001'];p=[0,1,3,4,2]
    return item(rows,p,p,'five_vertex_sides')
def three_copies(h):
    # Connected simple cubic circulant base, one chosen edge given shift one.
    n=3*h;rows=[['0']*n for _ in range(n)]
    for i in range(h):
        for d in [0,1,2]:
            j=(i+d)%h;voltage=int(i==0 and d==0)
            for a in range(3):rows[3*i+a][3*j+(a+voltage)%3]='1'
    action=[3*(i//3)+(i%3+1)%3 for i in range(n)]
    return item([''.join(r) for r in rows],action,action,f'three_copies_{h}')

instances=[]
for h in range(1,41):
    for repeat in range(3):instances.append(cyclic(h))
copy_instances=[three_copies(h) for h in range(3,31)]
instances.extend(copy_instances)
for base in [cube(),five()]:
    g=base
    for i in range(31):
        instances.append(g)
        g=expand(g,'B' if i%2==0 else 'C')
# Rejections make assumptions executable rather than silently accepting any graph.
bad=[dict(instances[0],sigma_B=list(range(3)),sigma_C=list(range(3)))]
bad.append(dict(cube(),sigma_B=[1,0,2,3]))
bad.append(dict(cube(),sigma_B=[1,2,0,3],sigma_C=list(range(4))))
rejected=0
for g in bad:
    try:construct(g)
    except ValueError:rejected+=1
    else:raise RuntimeError('accepted invalid action')
out=HERE/'symmetry_witnesses.tsv';graphs=HERE/'symmetry_matrices.txt'
with out.open('w',encoding='utf8') as f,graphs.open('w',encoding='utf8') as matrix:
    f.write('n\tt\tclass\tcore_rows\tB\tC\tcore_counts\tnodes\n')
    for index,g in enumerate(instances,1):
        B,C=construct(g);n=len(B)
        # Direct counts here are additional checks, not the separate verifier.
        assert tuple(B.count(x) for x in range(3))==canonical(n)
        assert tuple(C.count(x) for x in range(3))==canonical(n)
        e=[0,0,0]
        for i,r in enumerate(g['rows']):
            for j,x in enumerate(r):
                if x=='1':e[(B[i]+C[j])%3]+=1
        assert e==[n,n,n]
        f.write(f"{n}\t3\t{index}\t{'/'.join(g['rows'])}\t{''.join(map(str,B))}\t{''.join(map(str,C))}\t{n},{n},{n}\t0\n")
        matrix.write(' '.join(g['rows'])+'\n')
(HERE/'symmetry_examples.json').write_text(json.dumps(instances,indent=2),encoding='utf8')
formula_checks=0
for g in copy_instances:
    n=len(g['rows']);B,C=construct(g)
    adj=[(i,j) for i,r in enumerate(g['rows']) for j,x in enumerate(r) if x=='1']
    # Independently check connectedness of the constructed core.
    neighbors=[[] for _ in range(2*n)]
    for i,j in adj:neighbors[i].append(n+j);neighbors[n+j].append(i)
    seen={0};stack=[0]
    while stack:
        for v in neighbors[stack.pop()]:
            if v not in seen:seen.add(v);stack.append(v)
    assert len(seen)==2*n
    for m in range(1,10):
        for k in range(1,10):
            A=[i%3 for i in range(m)];D=[(m+i)%3 for i in range(k)]
            V=[(A+B+C+D).count(x) for x in range(3)];E=[0,0,0]
            for a in A:
                for b in B:E[(a+b)%3]+=1
            for i,j in adj:E[(B[i]+C[j])%3]+=1
            for c in C:
                for d in D:E[(c+d)%3]+=1
            assert max(V)-min(V)<=1 and E==[n//3*(m+k+3)]*3
            formula_checks+=1
report={'status':'PASS','instances':len(instances),'seed':20261211,'n_max':max(len(g['rows']) for g in instances),'invalid_actions_rejected':rejected,'cyclic_instances':120,'three_copies_instances':28,'three_copies_outer_formula_direct_checks':formula_checks,'fixed_vertex_expansion_instances':62,'not_isomorphism_class_count':True}
(HERE/'symmetry_construction_validation.json').write_text(json.dumps(report,indent=2),encoding='utf8')
print(json.dumps(report))
