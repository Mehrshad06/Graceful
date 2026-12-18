"""Independent direct implementation of the indexed formulas printed in the reports."""
from pathlib import Path
import json,re,ast
HERE=Path(__file__).resolve().parent
ROOT=HERE.parents[1]
OUT=ROOT/'outputs/Graceful_Explicit_Labelings_2026-12-12'
if (HERE.parent/'Project.md').exists():OUT=HERE.parent
catpath=OUT/'Code/results/core_catalog.json'
if not catpath.exists():catpath=ROOT/'work/continuation_20261211/core_catalog.json'
CAT=json.loads(catpath.read_text())
count=0

def verify(layers,parts):
    global count
    A,B,C,D=layers;n=sum(parts);q=n*(len(A)+len(D)+2)
    vals=A+B+C+D
    assert len(set(vals))==len(vals) and min(vals)>=0 and max(vals)<=q
    groups=[[abs(a-b) for a in A for b in B],[],[abs(c-d) for c in C for d in D]]
    off=0
    for r in parts:
        groups[1]+=[abs(B[off+i]-C[off+j]) for i in range(r) for j in (i,(i+1)%r)]
        off+=r
    diffs=sum(groups,[])
    assert len(diffs)==q and sorted(diffs)==list(range(1,q+1))
    count+=1
    return groups

def reversal(layers,parts):
    A,B,C,D=layers;bp=[];cp=[];off=0
    for r in parts:
        bp += [C[off+(-i)%r] for i in range(r)]
        cp += [B[off+(-i)%r] for i in range(r)]
        off+=r
    return [D,bp,cp,A]

for c in CAT:
    n=c['n'];mode=c['mode'];beta=c['B'];eta=c['C']
    # Check the numbers actually printed in each appendix, not only the catalog.
    doc=(OUT/f'Appendices/n={n}/Coefficients.md').read_text(encoding='utf-8')
    assert f'beta = {beta}\neta  = {eta}' in doc
    for s in (1,2,4):
        k=2*s if mode==2 else 4*s+2 if mode==0 else 4*s
        low=1 if mode==2 else k-1
        for m in (low,low+1,low+7):
            A=[n*(k+3+j) for j in range(m)];B=beta[:]
            C=[(k*n if mode==2 else 4*n*s)+e for e in eta]
            D=[]
            for i in range(k):
                if mode==2:d=k*n+n//2-(i%2)-2*n*(i//2)
                elif mode==0:
                    x=(n+3)//2
                    if i<2*s:d=4*n+x-3+2*(i%2)+4*n*(i//2)
                    else:
                        j,e=divmod(i-2*s,2);d=4*n*s+x+4*n-2+2*e+4*n*j
                else:
                    y=(n+1)//2
                    if i<=2*s-2:d=4*n+y-1+2*n*i
                    elif i<=4*s-3:d=4*n*s+y+2*n+2*n*(i-2*s+1)
                    else:d=8*n*s+y-1+2*(i-4*s+2)
                D.append(d)
            layers=[A,B,C,D]
            verify(layers,c['parts']);verify(reversal(layers,c['parts']),c['parts'])

for w in range(1,61):
    n=4*w;C=[12*w if i==0 else 6*w-1-i if i<2*w else 8*w-1 if i==2*w else 16*w-i for i in range(n)]
    verify([[16*w],list(range(n)),C,[6*w-1]],[n])

for p in range(1,13):
    n=2*p
    for r in range(1,5):
        for o in range(1,6):
            B=[v for j in range(p) for v in (4*p-2-2*j,2*p-2-2*j)]
            C=[v for j in range(p) for v in (n*o+5*p-1-j,n*o+4*p-1-j)]
            A=[n*(o+4+2*a)-e for a in range(r) for e in (0,1)]
            D=[5*p-1+n*l for l in range(o)]
            verify([A,B,C,D],[2]*p)

for m in range(1,9):
    for k in range(1,9):
        if m%2:
            a=(m-1)//2;q0=3*k+9;A=[q0]+[q0+6*u-e for u in range(1,a+1) for e in (0,1)]
            C=[1,3*k+8,3*k+6];D=[7+3*l for l in range(k)]
        else:
            a=(m-2)//2;q0=3*k+12;A=[q0,q0-1]+[q0+6*u-e for u in range(1,a+1) for e in (0,1)]
            C=[3*k+5,3*k+6,1];D=[3]+[7+3*l for l in range(k-1)]
        verify([A,[0,2,4],C,D],[3])
        verify([[6*(k+3+j) for j in range(m)],[0,2,4,1,3,5],[3*k+7,6*k+12,6*k+10,3*k+6,3*k+5,6*k+14],[7+3*l for l in range(k)]],[3,3])

# The general complete-block formula has t^2 edges in each component.
for p in (1,3,5,7):
    for t in range(1,5):
        for h in range(1,4):
            for k in range(1,4):
                n=p*t;m=t*h;q=n*(m+t+k)
                A=[n*m+t*(p+1)//2-u*n*t-r for u in range(h) for r in range(1,t+1)]
                B=[n*m+t*(p*l+(p+1)//2+(2*j)%p) for j in range(p) for l in range(t)]
                C=list(range(n));D=[n*(m+t+i) for i in range(1,k+1)]
                vals=A+B+C+D
                assert len(set(vals))==len(vals) and min(vals)>=0 and max(vals)<=q
                diffs=[abs(a-b) for a in A for b in B]
                diffs += [abs(B[j*t+l]-C[j*t+s]) for j in range(p) for l in range(t) for s in range(t)]
                diffs += [abs(c-d) for c in C for d in D]
                assert sorted(diffs)==list(range(1,q+1))
                count+=1

doc=(OUT/'Cases/n=7/parts=2+2+3/Project.md').read_text(encoding='utf-8')
sample=[ast.literal_eval(re.search(r'\$\$f\('+name+r'\)=(\[.*?\])\.\$\$',doc).group(1)) for name in 'ABCD']
g=verify(sample,[2,2,3])
assert sorted(g[0])==list(range(43,64))
assert sorted(g[1])==[28]+list(range(30,43))
assert sorted(g[2])==list(range(1,28))+[29]
casecount=len(list((OUT/'Cases').rglob('Project.md')))
assert casecount==489
result={'printed_coefficient_tables_checked':len(CAT),'whole_graphs_checked':count,'case_documents':casecount,'sample_interval_identities_checked':3,'failures':0,'scope':'Exact finite checks of printed formulas; unbounded parameter ranges follow from the written proofs.'}
(OUT/'Verification').mkdir(exist_ok=True)
(OUT/'Verification/printed_formula_validation.json').write_text(json.dumps(result,indent=2))
print(json.dumps(result))
