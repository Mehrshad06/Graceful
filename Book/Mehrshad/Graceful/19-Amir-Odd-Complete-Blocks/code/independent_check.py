"""Independent verifier: reads only emitted labels, builds edges from definitions."""
from pathlib import Path
import json,subprocess,collections
HERE=Path(__file__).resolve().parent
DATA=HERE.parent/'results' if (HERE.parent/'results').is_dir() else HERE
EXE=HERE/'constructions.exe' if (HERE/'constructions.exe').is_file() else HERE.parent/'build'/'constructions.exe'
def verify(row,kind,p=None,t=None):
    m,n,k,degree=[row[x] for x in ['m','n','k','t']];L=row['layers'];A,B,C,D=L;q=n*(m+k+degree)
    assert list(map(len,L))==[m,n,n,k]
    values=sum(L,[]);assert all(type(x) is int and 0<=x<=q for x in values)
    assert len(set(values))==len(values)
    edges=[(a,b) for a in A for b in B]+[(c,d) for c in C for d in D]
    if kind=='cycle':edges += [(B[i],C[j]) for i in range(n) for j in [i,(i+1)%n]]
    elif kind=='matching':edges += list(zip(B,C))
    elif kind=='blocks':edges += [(B[j*t+l],C[j*t+s]) for j in range(p) for l in range(t) for s in range(t)]
    elif kind=='c4c6':
        off=0
        for size in [2,3]:
            edges += [(B[off+i],C[off+j]) for i in range(size) for j in [i,(i+1)%size]]
            off+=size
    assert len(edges)==q
    assert sorted(abs(x-y) for x,y in edges)==list(range(1,q+1))
    return True
def call(*args):return json.loads(subprocess.check_output([str(EXE),*map(str,args)],text=True))
if __name__=='__main__':
    counts=collections.Counter();examples={}
    for w in list(range(1,101))+[1000,10000]:
        row=call('n4w',w);verify(row,'cycle');counts['n4w']+=1
        if w<=2:examples[f'n4w_w{w}']=row
    for m in range(1,13):
        for n in [1,2,3,4,5,6,9,16,31,100]:verify(call('t1',m,n),'matching');counts['t1']+=1
        for p in [1,2,3,4,7,10,25]:verify(call('c4',m,p),'blocks',p,2);counts['c4']+=1
    for p in [1,3,5,7,9]:
        for t in range(1,5):
            for h in range(1,4):
                for k in [1,2,3,9]:verify(call('amir',p,t,h,k),'blocks',p,t);counts['amir']+=1
    examples['amir_p3_t2_h1_k2']=call('amir',3,2,1,2)
    examples['t1_m3_n4']=call('t1',3,4);examples['c4_m3_p3']=call('c4',3,3)
    for s in list(range(1,31))+[100,1000]:
        e=4*s+2
        for m,k in [(e-1,e),(e,e-1),(e+1,e),(e,e+1)]:verify(call('c4c6',m,k),'c4c6');counts['new_c4c6']+=1
        e=4*s
        for m,k in [(e-1,e),(e,e-1),(e+1,e),(e,e+1)]:verify(call('c4c6',m,k),'c4c6');counts['new_c4c6']+=1
    for m in [1,2]:verify(call('c4c6',m,m+1),'c4c6');counts['new_c4c6']+=1
    examples['new_c4c6_m9_k10']=call('c4c6',9,10)
    for p in DATA.glob('heuristic_*fullrange.json'):
        candidate=json.loads(p.read_text(encoding='utf-8-sig'))
        if candidate['status']=='FOUND':
            m,k=candidate['m'],candidate['k'];n=sum(candidate['parts']);flat=candidate['labels']
            row={'m':m,'n':n,'k':k,'t':2,'layers':[flat[:m],flat[m:m+n],flat[m+n:m+2*n],flat[m+2*n:]]}
            assert candidate['parts']==[2,3];verify(row,'c4c6');counts['new_search_witness']+=1
    raw=call('amir-raw',3,1,1,1)
    try:verify(raw,'blocks',3,1);raise RuntimeError('raw formula accepted')
    except AssertionError:pass
    raw['failure']='D_1=B_(0,0)=5; vertex labels are not injective.'
    (DATA/'examples.json').write_text(json.dumps(examples,indent=2))
    (DATA/'amir_raw_counterexample.json').write_text(json.dumps(raw,indent=2))
    result={'counts':dict(counts),'checks':sum(counts.values()),'failures':0,'raw_counterexample_rejected':True}
    (DATA/'independent_python_validation.json').write_text(json.dumps(result,indent=2));print(result)
