from pathlib import Path
import json,subprocess
HERE=Path(__file__).resolve().parent
DATA=HERE.parent/'results' if (HERE.parent/'results').is_dir() else HERE
EXE=HERE/'even_degree_blowup.exe' if (HERE/'even_degree_blowup.exe').exists() else HERE.parent/'build'/'even_degree_blowup.exe'
def verify(row):
    assert row['status']=='VERIFIED'
    m,k,n,t,q,a=[row[x] for x in ['m','k','n','t','q','clone_factor']]
    A,B,C,D=row['layers'];assert list(map(len,row['layers']))==[m,n,n,k]
    assert q==n*(m+k+t) and t==2*a and sum(row['base_parts'])*a==n
    vals=A+B+C+D;assert len(vals)==len(set(vals)) and all(type(x) is int and 0<=x<=q for x in vals)
    core=[tuple(x) for x in row['core_edges']];assert len(core)==len(set(core))==n*t
    expected=set();off=0
    for r in row['base_parts']:
        expected.update((a*(off+i)+u,a*(off+j)+v) for i in range(r) for j in [i,(i+1)%r] for u in range(a) for v in range(a));off+=r
    assert set(core)==expected
    bd=[0]*n;cd=[0]*n
    for i,j in core:assert 0<=i<n and 0<=j<n;bd[i]+=1;cd[j]+=1
    assert bd==cd==[t]*n
    differences=[abs(x-y) for x in A for y in B]+[abs(B[i]-C[j]) for i,j in core]+[abs(x-y) for x in C for y in D]
    assert len(differences)==q and sorted(differences)==list(range(1,q+1));return True
if __name__=='__main__':
    cs=json.loads((DATA/'core_catalog.json').read_text());jobs=[]
    for c in cs:
        if c['mode']==2:jobs.extend([(3,4,c['parts'],2),(4,3,c['parts'],3)])
    text=''.join(f"{m} {k} {','.join(map(str,p))} {a}\n" for m,k,p,a in jobs)
    rows=subprocess.check_output([str(EXE),'--batch'],input=text,text=True).splitlines();assert len(rows)==len(jobs)
    for line in rows:verify(json.loads(line))
    examples={}
    for a in [2,3,5]:
        row=json.loads(subprocess.check_output([str(EXE),'--mix','7','8','2,3,5;4,6;2,2,2,4',str(a)],text=True));verify(row);examples[f'mixed_factor_{a}']=row
    standard=json.loads(subprocess.check_output([str(EXE),'--construct','3','4','2,2,2,3,3','3'],text=True));verify(standard);examples['n36_t6_m9_k12']=standard
    bad=json.loads(json.dumps(standard));bad['layers'][0][0]=bad['layers'][1][0]
    try:verify(bad);raise RuntimeError('corrupted blowup accepted')
    except AssertionError:pass
    (DATA/'blowup_examples.json').write_text(json.dumps(examples,indent=2))
    result={'full_graphs_checked':len(jobs)+len(examples),'negative_tests_rejected':1,'failures':0,'scope':'Independent explicit core, degree, simplicity, injectivity and all edge-difference checks.'}
    (DATA/'blowup_python_validation.json').write_text(json.dumps(result,indent=2));print(json.dumps(result))
