from pathlib import Path
import tempfile,subprocess,json,gzip
HERE=Path(__file__).resolve().parent
if (HERE/'n10_t4_witnesses.tsv').exists():source=(HERE/'n10_t4_witnesses.tsv').open()
else:source=gzip.open(HERE.parent.parent/'03_certificates/continuation_20261209/n10_t4_witnesses.tsv.gz','rt')
with source as f:header=f.readline();row=f.readline()
graph=HERE/'g_n10_t4.g6'
if not graph.exists():graph=HERE.parent.parent/'04_graphs/continuation_20261209/g_n10_t4.g6'
with graph.open() as f:one=f.readline();two=f.readline()
results={}
with tempfile.TemporaryDirectory(dir=HERE) as td:
 td=Path(td);g=td/'one.g6';g.write_text(one)
 def run(name,changed,input_lines=one,coverage=True):
  p=td/(name+'.tsv');p.write_text(header+changed);g.write_text(input_lines)
  args=[str(HERE/'verify_witnesses.exe'),str(p),str(td/(name+'.json'))]
  if coverage:args += [str(g),'0']
  r=subprocess.run(args,capture_output=True,text=True);assert r.returncode==2,(name,r.stdout,r.stderr)
  results[name]={'rejected':True,'diagnostic':r.stderr.strip()}
 fields=row.rstrip('\n').split('\t');bad=fields.copy();bad[4]='2'+bad[4][1:];run('corrupt_label','\t'.join(bad)+'\n')
 bad=fields.copy();bad[6]='0,0,0';run('false_declared_counts','\t'.join(bad)+'\n')
 bad=fields.copy();bad[3]=('0' if bad[3][0]=='1' else '1')+bad[3][1:];run('nonregular_matrix','\t'.join(bad)+'\n',coverage=False)
 run('uncovered_input_graph',row,one+two)
 run('missing_all_witnesses','',one)
report=HERE/'verifier_rejection_tests.json' if (HERE/'n10_t4_witnesses.tsv').exists() else HERE.parent.parent/'05_validation/continuation_20261209/verifier_rejection_tests.json'
report.parent.mkdir(parents=True,exist_ok=True)
report.write_text(json.dumps(results,indent=2))
print('PASS: five deliberately damaged/incomplete witness files were rejected.')
