"""Reproduce proof identity checks and independent implementation validation.
All temporary results go to --output-dir, never beside the source files.
"""
from pathlib import Path
import argparse,subprocess,sys
p=argparse.ArgumentParser();p.add_argument('--output-dir',required=True);p.add_argument('--graph6',nargs='*');a=p.parse_args()
CODE=Path(__file__).resolve().parent;OUT=Path(a.output_dir).resolve();OUT.mkdir(parents=True,exist_ok=True)
def run(script,*args):subprocess.run([sys.executable,str(CODE/script),*map(str,args)],check=True)
run('check_proof_identities.py','--output',OUT/'proof_identities.json')
run('check_vector_lemma.py','--max-n',24,'--output',OUT/'vector_lemma.json')
run('test_constructor.py','--output-dir',OUT/'constructor')
for i,source in enumerate(a.graph6 or []):run('audit_graph6.py',Path(source).resolve(),OUT/f'graph6_audit_{i}.json')
print('PASS constructive theorem implementation and independent finite audits')
