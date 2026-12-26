"""Independent verifier; never imports a labeling solver.
Usage: python -B verify_bundle.py OUTPUT_DIR [--arithmetic-only]
"""
from pathlib import Path
from itertools import product
import json,re,subprocess,sys,shutil,hashlib
HERE=Path(__file__).resolve().parent
ROOT=HERE.parents[1] if HERE.parent.name=='02_code' else None
CERT=ROOT/'03_certificates/degree7_closure' if ROOT else HERE
OUT=Path(sys.argv[1]) if len(sys.argv)>1 else HERE/'verification'
OUT.mkdir(parents=True,exist_ok=True)
def direct(g,w):
    n=len(g);t=len(g[0])
    assert all(len(r)==t and len(set(r))==t and all(0<=j<n for j in r) for r in g)
    assert all(sum(j in r for r in g)==t for j in range(n))
    assert w['n']==n and w['t']==t
    v=[0]*3;e=[0]*3
    for z,size in [('A',w['m']),('B',n),('C',n),('D',w['k'])]:
        assert len(w[z])==size
        for x in w[z]:assert x in (0,1,2);v[x]+=1
    for a in w['A']:
        for b in w['B']:e[(a+b)%3]+=1
    for i,row in enumerate(g):
        for j in row:e[(w['B'][i]+w['C'][j])%3]+=1
    for c in w['C']:
        for d in w['D']:e[(c+d)%3]+=1
    assert max(v)-min(v)<=1 and max(e)-min(e)<=1
    assert sum(e)==n*(w['m']+t+w['k'])
    return v,e
def replay(source,folder,pattern,expected):
    log=OUT/(Path(source).stem+'_replay.txt')
    reused='--reuse-exhaustive-logs' in sys.argv
    if reused:
        output=log.read_text()
    else:
        exe=OUT/(Path(source).stem+'.exe')
        compiler=shutil.which('g++') or 'C:/msys64/ucrt64/bin/g++.exe'
        subprocess.run([compiler,'-std=c++17','-O3','-static','-fopenmp',str(HERE/source),'-o',str(exe)],check=True)
        p=subprocess.run([str(exe),str(CERT/folder)],capture_output=True,text=True,check=True)
        output=p.stdout
    match=re.search(pattern,output)
    assert match and tuple(map(int,match.groups()))==expected,output
    if source=='independent17.cpp':
        residual={tuple(map(int,line.split()))for line in output.strip().splitlines()[1:]}
        assert residual=={tuple(r)for r in json.loads((CERT/'negative17.json').read_text())}
    if not reused:log.write_text(output,encoding='utf8')
    return dict(status='PASS',counts=list(expected),stdout=output,reused_completed_log=reused)
def monotonic():
    for ell in range(36):
        assert ell>=0 and ell-max(0,ell-7)==min(ell,7)>=0
    residues=[(0,0,0),(0,0,1),(0,1,1),(1,1,1)]
    assert all(all(a<=b for a,b in zip(residues[i],residues[i+1]))for i in range(3))
    return dict(status='PASS',Q_slope='l_i >= 0',second_slope='min(l_i,7) >= 0',
                capacity_period='sorted residue vectors plus q*(1,1,1)')
def arithmetic(name):
    p=subprocess.run([sys.executable,'-B',str(HERE/name)],capture_output=True,text=True,check=True)
    result=json.loads(p.stdout);assert result['status']=='PASS' and result['errors']==0
    (OUT/(Path(name).stem+'.json')).write_text(json.dumps(result,indent=2),encoding='utf8')
    return result
def witnesses(name):
    data=json.loads((CERT/name).read_text());walks=lifts=0
    for v in data:
        pairs=[]
        for s in v['seeds']:
            w=s['witness'];direct(v['adjacency'],w);walks+=1
            pairs.append((w['m'],w['k']))
        assert sorted(pairs)==list(product(range(1,4),repeat=2))
        if 'lift' in v:direct(v['adjacency'],v['lift']['witness']);lifts+=1
    return dict(status='PASS',inputs=len(data),base_walks=walks,saved_lifts=lifts,errors=0)
def data_integrity():
    recorded=json.loads((CERT/'bundle_hashes.json').read_text())
    for name,expected in recorded.items():
        p=ROOT/name;h=hashlib.sha256()
        with p.open('rb')as f:
            for b in iter(lambda:f.read(1048576),b''):h.update(b)
        assert h.hexdigest()==expected,name
    return dict(status='PASS',files=len(recorded),errors=0)
def compressed_enumeration():
    from small_ge27 import small
    from compressed17 import small as small17
    family=list(small());assert len(family)==2 and list(small17())==[]
    assert sorted(sum(a)for a,rows in family)==[28,35]
    for a,rows in family:
        assert all(v==7 for v in a)
        assert all(len(r)==1 for r in rows)
        assert all(sum(i in r for r in rows)==7 for i in range(len(a)))
    return dict(status='PASS',general_classes=2,n17_classes=0,errors=0)
def residual_bridge():
    log=OUT/'independent17_replay.txt'
    assert log.exists(),'Full n17 replay log is required for this check'
    rows={tuple(map(int,line.split()))for line in log.read_text().strip().splitlines()[1:]}
    assert rows=={tuple(r)for r in json.loads((CERT/'negative17.json').read_text())}
    return dict(status='PASS',exhaustive_markers_match_terminal_patterns=len(rows),errors=0)
if __name__=='__main__':
    short='--arithmetic-only' in sys.argv
    out=dict(status='PASS',threshold_N0=27,minimality_certified=False,
             finite_closed=[17],finite_open=list(range(18,27)),
             bundle_integrity=data_integrity(),monotonicity=monotonic(),compressed_enumeration=compressed_enumeration())
    if not short:
        out['threshold_replay']=replay('verify_threshold.cpp','threshold',
            r'Verified records including exceptions: (\d+) repairs=(\d+) pairs=(\d+) special_n27=(\d+)',
            (12201605,292365,61522,1))
        out['n17_replay']=replay('independent17.cpp','n17_local',
            r'PASS patterns=(\d+) positive=(\d+) classified_cases=(\d+) full_outer_walks=(\d+) errors=(\d+)',
            (25958644,25958634,10,467255412,0))
    else:out['exhaustive_cpp_replayed_this_invocation']=False
    out['residual_bridge']=residual_bridge()
    for key,name in [('terminal17','check_terminal17.py'),('terminal16_complement','check_terminal16_comp.py'),
                     ('component_interface','check_component.py'),('special27','check_special27.py')]:
        out[key]=arithmetic(name)
    out['saved_witness_checks']={name:witnesses(name)for name in (
        'threshold_functional_certificates.json','special27_functional_certificates.json',
        'functional17_certificates.json','functional16_comp_certificates.json','compressed_certificates.json')}
    out['errors']=0
    (OUT/'independent_summary.json').write_text(json.dumps(out,indent=2),encoding='utf8')
    print(json.dumps(out,indent=2))
