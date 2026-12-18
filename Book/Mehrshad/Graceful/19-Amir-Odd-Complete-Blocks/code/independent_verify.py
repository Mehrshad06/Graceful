"""Independent integer verification of Amir's handwritten complete-block construction."""
from pathlib import Path
import json,subprocess,csv,sys
HERE=Path(__file__).resolve().parent
OUT=Path(sys.argv[1]).resolve() if len(sys.argv)>1 else HERE.parent
EXE=HERE/'verify_amir.exe'

def build(p,t,h,k):
    n=p*t;m=t*h;H=n*m+t*(p+1)//2
    return [[H-u*n*t-r for u in range(h) for r in range(1,t+1)],
            [H+t*(p*l+(2*j)%p) for j in range(p) for l in range(t)],
            list(range(n)),[n*(m+t+i) for i in range(1,k+1)]]

def check(p,t,h,k,L,keep=False):
    n=p*t;m=t*h;q=n*(m+t+k);A,B,C,D=L
    assert list(map(len,L))==[m,n,n,k]
    vals=sum(L,[]);assert len(vals)==len(set(vals)) and min(vals)>=0 and max(vals)<=q
    edges=[]
    for ai,a in enumerate(A):
        for bi,b in enumerate(B):edges.append(('AB',f'a{ai}',f'b{bi}',a,b,abs(a-b)))
    for j in range(p):
        for l in range(t):
            for s in range(t):
                bi=j*t+l;ci=j*t+s;edges.append(('BC',f'b{bi}',f'c{ci}',B[bi],C[ci],abs(B[bi]-C[ci])))
    for ci,c in enumerate(C):
        for di,d in enumerate(D):edges.append(('CD',f'c{ci}',f'd{di}',c,d,abs(c-d)))
    assert len(edges)==q and sorted(e[-1] for e in edges)==list(range(1,q+1))
    for name,lo,hi in [('AB',1,m*n),('BC',m*n+1,m*n+n*t),('CD',m*n+n*t+1,q)]:
        assert sorted(e[-1] for e in edges if e[0]==name)==list(range(lo,hi+1))
    return edges if keep else None

count=0
for p in range(1,20,2):
    for t in range(1,9):
        for h in range(1,9):
            for k in range(1,9):check(p,t,h,k,build(p,t,h,k));count+=1

OUT.mkdir(exist_ok=True);(OUT/'Verification').mkdir(exist_ok=True);(OUT/'Examples').mkdir(exist_ok=True)
cpp=json.loads(subprocess.check_output([str(EXE),'--test'],text=True))
row=json.loads(subprocess.check_output([str(EXE),'--construct','3','2','2','5'],text=True))
assert row['verified'] and row['layers']==build(3,2,2,5)
edges=check(3,2,2,5,row['layers'],True)
handwritten=[[14,15,26,27],[28,34,32,38,30,36],[0,1,2,3,4,5],[42,48,54,60,66]]
check(3,2,2,5,handwritten)
assert all(sorted(a)==sorted(b) for a,b in zip(row['layers'],handwritten))
row['handwritten_A_order']=handwritten[0]
(OUT/'Examples/handwritten_example.json').write_text(json.dumps(row,indent=2))
with (OUT/'Examples/handwritten_example_edges.csv').open('w',newline='',encoding='utf-8-sig') as f:
    w=csv.writer(f);w.writerow(['edge_group','vertex_u','vertex_v','vertex_label_u','vertex_label_v','edge_difference']);w.writerows(sorted(edges,key=lambda e:e[-1]))
raw=json.loads(subprocess.check_output([str(EXE),'--construct','3','1','1','1','--message'],text=True))
assert not raw['verified'] and raw['layers']==[[4],[5,7,6],[0,1,2],[5]]
(OUT/'Examples/message_counterexample.json').write_text(json.dumps(raw,indent=2))
(OUT/'Verification/cpp_validation.json').write_text(json.dumps(cpp,indent=2))
result={'formula_graphs_checked':count,'handwritten_example_verified':True,'handwritten_A_permutation_verified':True,'example_edge_differences_checked':66,'edge_interval_identities_checked_per_graph':3,'message_counterexample_rejected':True,'failures':0,'scope':'Finite exact verification complements the proof for all positive parameters in the theorem.'}
(OUT/'Verification/python_validation.json').write_text(json.dumps(result,indent=2))
print(json.dumps(result))
