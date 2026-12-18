"""Independent full-graph checker. Requires only Python's standard library."""
from pathlib import Path
import json,subprocess,collections
HERE=Path(__file__).resolve().parent
DATA=HERE.parent/'results' if (HERE.parent/'results').is_dir() else HERE
EXE=HERE/'graceful_catalog.exe' if (HERE/'graceful_catalog.exe').exists() else HERE.parent/'build'/'graceful_catalog.exe'

def certificate_ok(c):
    n=c['n'];mode=c['mode'];B=c['B'];C=c['C'];p=c['parts']
    assert n==sum(p) and len(B)==len(C)==n and sorted(p)==p and all(r>=2 for r in p)
    assert sorted(B)==list(range(n))
    assert mode in [0,1,2] and (n%2==0 if mode==2 else n%2==1 and n>=5)
    shift=(n+[3,1,2][mode])//2
    offsets=[shift+2*j if mode==2 else shift+4*(j//2)+(j%2)*[1,3][mode] for j in range(n)]
    assert sorted(C)==offsets
    diffs=[];off=0
    for r in p:
        diffs.extend(C[off+j]-B[off+i] for i in range(r) for j in [i,(i+1)%r]);off+=r
    target=list(range(1,2*n))+[2*n+1] if mode==0 else [0]+list(range(2,2*n+1)) if mode==1 else list(range(1,2*n+1))
    assert sorted(diffs)==target
    return True

def full_graph(row):
    assert row['status']=='VERIFIED';m,k,n,q=row['m'],row['k'],row['n'],row['q'];A,B,C,D=row['layers'];parts=row['parts']
    assert list(map(len,row['layers']))==[m,n,n,k] and sum(parts)==n and all(r>=2 for r in parts)
    assert q==n*(m+k+2)
    vals=A+B+C+D
    assert len(set(vals))==len(vals) and all(type(x) is int and 0<=x<=q for x in vals)
    edges=[('AB',f'a{i}',f'b{j}',a,b,abs(a-b)) for i,a in enumerate(A) for j,b in enumerate(B)]
    off=0
    for r in parts:
        edges += [('BC',f'b{off+i}',f'c{off+j}',B[off+i],C[off+j],abs(B[off+i]-C[off+j])) for i in range(r) for j in [i,(i+1)%r]];off+=r
    edges += [('CD',f'c{i}',f'd{j}',c,d,abs(c-d)) for i,c in enumerate(C) for j,d in enumerate(D)]
    assert len(edges)==q and sorted(e[-1] for e in edges)==list(range(1,q+1))
    return edges

def run(m,k,p):
    return json.loads(subprocess.check_output([str(EXE),'--construct',str(m),str(k),','.join(map(str,p))],text=True))

if __name__=='__main__':
    catalog=json.loads((DATA/'core_catalog.json').read_text());requests=[]
    for c in catalog:
        certificate_ok(c);m,k=(5,6) if c['mode']==0 else (3,4)
        requests += [(m,k,c['parts']),(k,m,c['parts'])]
    for m in range(1,6):
        for k in range(1,6):requests += [(m,k,[3]),(m,k,[3,3])]
    requests += [(1001,1002,[2,2,3]),(999,1000,[2,3,4]),(1,1000,[2,2,2,3,3])]
    text=''.join(f"{m} {k} {','.join(map(str,p))}\n" for m,k,p in requests)
    output=subprocess.check_output([str(EXE),'--batch'],input=text,text=True).splitlines();assert len(output)==len(requests)
    for line,(m,k,p) in zip(output,requests):
        row=json.loads(line);assert (row['m'],row['k'],row['parts'])==(m,k,p);full_graph(row)
    mixed=0
    for n in range(2,19,2):
        bases=[c['parts'] for c in catalog if c['n']==n and c['mode']==2]
        for s in [2,3,7,21]:
            groups=[bases[j%len(bases)] for j in range(s)]
            encoded=';'.join(','.join(map(str,p)) for p in groups)
            for m,k in [(3,4),(6,5)]:
                row=json.loads(subprocess.check_output([str(EXE),'--mix',str(m),str(k),encoded],text=True));assert row['n']==n*s;full_graph(row);mixed+=1
    negative=0
    for c in catalog:
        bad=json.loads(json.dumps(c));bad['C'][0]+=1
        try:certificate_ok(bad);raise RuntimeError('corrupt certificate accepted')
        except AssertionError:negative+=1
    row=run(4,5,[2,2,3]);row['layers'][0][0]=row['layers'][1][0]
    try:full_graph(row);raise RuntimeError('colliding labels accepted')
    except AssertionError:negative+=1
    examples={
        'n7_C4_C4_C6_m4_k5':run(4,5,[2,2,3]),
        'n9_C4_C6_C8_m7_k8':run(7,8,[2,3,4]),
        'n12_C4_C4_C4_C6_C6_m3_k4':run(3,4,[2,2,2,3,3]),
        'n19_mixed_core_m9_k10':run(9,10,[2,3,3,4,7])}
    for row in examples.values():full_graph(row)
    (DATA/'examples.json').write_text(json.dumps(examples,indent=2))
    result={'certificates_checked':len(catalog),'full_graphs_checked':len(requests)+len(examples),'mixed_graphs_checked':mixed,'negative_tests_rejected':negative,'failures':0,'scope':'Independent edge construction and exact integer checks; infinite ranges follow from the report proofs.'}
    (DATA/'python_validation.json').write_text(json.dumps(result,indent=2));print(json.dumps(result))
