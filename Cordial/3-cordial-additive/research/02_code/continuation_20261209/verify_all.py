"""Verify the compressed witnesses against every source graph, without solvers."""
from pathlib import Path
import gzip, shutil, subprocess, tempfile, json
HERE=Path(__file__).resolve().parent
RESEARCH=HERE.parent.parent
NAME='continuation_20261209'
CERT=RESEARCH/'03_certificates'/NAME
GRAPHS=RESEARCH/'04_graphs'/NAME
RESULT=RESEARCH/'05_validation'/NAME
RESULT.mkdir(parents=True,exist_ok=True)
expected={'n10_t4':121790,'n10_t5':601055,'n10_t6':121790,'samples':1320}
for name in expected:
    graph='g_n10_t4.g6' if name in ['n10_t4','n10_t6'] else 'g_n10_t5.g6' if name=='n10_t5' else 'samples_n11_n120.txt'
    mode='1' if name=='n10_t6' else '2' if name=='samples' else '0'
    with tempfile.TemporaryDirectory(prefix='verify_',dir=RESULT) as td:
        plain=Path(td)/(name+'_witnesses.tsv')
        with gzip.open(CERT/(name+'_witnesses.tsv.gz'),'rb') as source,plain.open('wb') as target:shutil.copyfileobj(source,target)
        report=RESULT/(name+'_validation.json')
        subprocess.run([str(HERE/'verify_witnesses.exe'),str(plain),str(report),str(GRAPHS/graph),mode],check=True)
        result=json.loads(report.read_text())
        assert result['status']=='PASS' and result['core_witnesses']==expected[name] and result['independent_outer_base_walks']==9*expected[name]
print('All four independent witness/coverage/base checks passed.')
