"""Independent verification, direct printed-formula comparison and reproducible examples."""
from pathlib import Path
import json,csv,subprocess,sys
HERE=Path(__file__).resolve().parent
BASE=HERE.parent if (HERE.parent/'Code').is_dir() else HERE.parents[1]/'outputs/Graceful_Extension_n20_n21_2026-12-18'
DATA=BASE/'Code/results';EXE=BASE/'Code/build/graceful_catalog.exe'
CAT=json.loads((DATA/'core_catalog.json').read_text());NEW=[c for c in CAT if c['n'] in (20,21)]
checks=0

def partitions(n,lo=2):
    if n==0:yield ()
    for r in range(lo,n+1):
        for tail in partitions(n-r,r):yield (r,)+tail

def certificate(c):
    n=c['n'];mode=c['mode'];B=c['B'];C=c['C'];parts=c['parts']
    assert n==sum(parts) and len(B)==len(C)==n and sorted(B)==list(range(n))
    assert all(r>=2 for r in parts) and sorted(parts)==parts
    shift=(n+[3,1,2][mode])//2
    want=[shift+2*i if mode==2 else shift+4*(i//2)+(i%2)*[1,3][mode] for i in range(n)]
    assert sorted(C)==want
    d=[];off=0
    for r in parts:
        d += [C[off+j]-B[off+i] for i in range(r) for j in (i,(i+1)%r)];off+=r
    target=list(range(1,2*n+1)) if mode==2 else list(range(1,2*n))+[2*n+1] if mode==0 else [0]+list(range(2,2*n+1))
    assert sorted(d)==target

def direct(c,m,k):
    n=c['n'];mode=c['mode'];B=c['B'][:];D=[]
    A=[n*(k+3+j) for j in range(m)]
    if mode==2:
        C=[k*n+x for x in c['C']]
        D=[k*n+n//2-(i%2)-2*n*(i//2) for i in range(k)]
    elif mode==0:
        s=(k-2)//4;x=(n+3)//2;C=[4*n*s+v for v in c['C']]
        D=[4*n+x-3+2*(i%2)+4*n*(i//2) for i in range(2*s)]
        D += [4*n*s+x+4*n-2+2*e+4*n*j for j in range(s+1) for e in (0,1)]
    else:
        s=k//4;y=(n+1)//2;C=[4*n*s+v for v in c['C']]
        D=[4*n+y-1+2*n*i for i in range(2*s-1)]
        D += [4*n*s+y+2*n+2*n*j for j in range(2*s-1)]
        D += [8*n*s+y-1+2*e for e in (0,1)]
    return [A,B,C,D]

def reverse(L,parts):
    A,B,C,D=L;rb=[];rc=[];off=0
    for r in parts:
        rb += [C[off+(-i)%r] for i in range(r)]
        rc += [B[off+(-i)%r] for i in range(r)];off+=r
    return [D,rb,rc,A]

def graph(row):
    global checks
    assert row['status']=='VERIFIED'
    m,k,n,q=row['m'],row['k'],row['n'],row['q'];A,B,C,D=row['layers'];p=row['parts']
    assert sum(p)==n and q==n*(m+k+2) and list(map(len,row['layers']))==[m,n,n,k]
    vals=A+B+C+D;assert len(vals)==len(set(vals)) and min(vals)>=0 and max(vals)<=q
    edges=[('AB',f'a{i}',f'b{j}',a,b,abs(a-b)) for i,a in enumerate(A) for j,b in enumerate(B)]
    off=0
    for r in p:
        edges += [('BC',f'b{off+i}',f'c{off+j}',B[off+i],C[off+j],abs(B[off+i]-C[off+j])) for i in range(r) for j in (i,(i+1)%r)]
        off+=r
    edges += [('CD',f'c{i}',f'd{j}',c,d,abs(c-d)) for i,c in enumerate(C) for j,d in enumerate(D)]
    assert len(edges)==q and sorted(e[-1] for e in edges)==list(range(1,q+1));checks+=1
    return edges

def row_for(c,m,k,L):return {'status':'VERIFIED','m':m,'k':k,'n':c['n'],'q':c['n']*(m+k+2),'parts':c['parts'],'layers':L}

if __name__=='__main__':
    for c in CAT:certificate(c)
    keys={(tuple(c['parts']),c['mode']) for c in NEW}
    for n in (20,21):
        for p in partitions(n):
            for mode in ([2] if n==20 else [0,1]):assert (p,mode) in keys
    # Compare independently implemented indexed formulas with C++ in both orientations.
    requests=[];expected=[]
    for c in NEW:
        for s in (1,2,7):
            k=2*s if c['mode']==2 else 4*s+2 if c['mode']==0 else 4*s
            for m in ((1,3,k+5) if c['mode']==2 else (k-1,k+1,k+7)):
                L=direct(c,m,k)
                for rev in (False,True):
                    a,b=(k,m) if rev else (m,k);layers=reverse(L,c['parts']) if rev else L
                    requests.append((a,b,c['parts']));expected.append(layers)
    encoded=''.join(f"{m} {k} {','.join(map(str,p))}\n" for m,k,p in requests)
    rows=subprocess.check_output([str(EXE),'--batch'],input=encoded,text=True).splitlines();assert len(rows)==len(requests)
    for line,want in zip(rows,expected):
        row=json.loads(line)
        assert row['layers'][1:3]==want[1:3]
        assert all(sorted(row['layers'][i])==sorted(want[i]) for i in (0,3))
        graph(row)
        graph({**row,'layers':want})
    # Confirm the common consecutive-order consequence for every one of the 791 types.
    types=[p for n in range(2,22) for p in partitions(n)]
    encoded=''.join(f"{m} {m+1} {','.join(map(str,p))}\n" for p in types for m in (3,4,5,6))
    rows=subprocess.check_output([str(EXE),'--batch'],input=encoded,text=True).splitlines();assert len(rows)==len(types)*4
    for line in rows:graph(json.loads(line))
    # Save one independently checked whole-graph example for every new core type.
    newtypes=[p for n in (20,21) for p in partitions(n)]
    lines=subprocess.check_output([str(EXE),'--batch'],input=''.join(f"3 4 {','.join(map(str,p))}\n" for p in newtypes),text=True).splitlines()
    cases=[]
    for p,line in zip(newtypes,lines):
        row=json.loads(line);edges=graph(row);n=sum(p)
        folder=BASE/'Cases'/f'n={n}'/('parts='+'+'.join(map(str,p)));folder.mkdir(parents=True,exist_ok=True)
        (folder/'labels.json').write_text(json.dumps(row,indent=2))
        with (folder/'edge_differences.csv').open('w',newline='',encoding='utf-8-sig') as f:
            w=csv.writer(f);w.writerow(['edge_group','vertex_u','vertex_v','vertex_label_u','vertex_label_v','edge_difference']);w.writerows(sorted(edges,key=lambda e:e[-1]))
        cases.append({'n':n,'parts':list(p),'folder':folder.relative_to(BASE).as_posix(),'q':row['q']})
    for p in ([2]*9+[3],[2]*8+[5],[21]):
        row=json.loads(subprocess.check_output([str(EXE),'--construct','1001','1002',','.join(map(str,p))],text=True));graph(row)
    negative=0
    for c in NEW:
        bad=json.loads(json.dumps(c));bad['C'][0]+=1
        try:certificate(bad)
        except AssertionError:negative+=1
        else:raise AssertionError('Corrupt certificate accepted')
    (BASE/'Verification/case_manifest.json').write_text(json.dumps(cases,indent=2))
    result={'catalog_certificates_checked':len(CAT),'new_certificates_checked':len(NEW),'new_core_types':len(newtypes),'all_core_types_n2_through21':len(types),'whole_graphs_checked':checks,'direct_formula_cpp_comparisons':len(requests),'corrupt_certificates_rejected':negative,'failures':0,'scope':'Exact checks of finite arrays and explicit complete graphs. Infinite m,k follow from the report proofs.'}
    (BASE/'Verification/python_validation.json').write_text(json.dumps(result,indent=2));print(json.dumps(result))
