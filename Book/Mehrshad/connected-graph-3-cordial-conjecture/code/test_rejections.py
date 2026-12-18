from pathlib import Path
import json,subprocess,tempfile
HERE=Path(__file__).resolve().parent
exe=HERE/'connected_verify.exe'
outcomes=[]
with tempfile.TemporaryDirectory(prefix='cordial_bad_') as tmp:
 p=Path(tmp)
 # graph6 'Bg' is the connected three-vertex path; 012 is a valid coloring.
 cases=[('missing',b'Bg\n',b''),('unbalanced',b'Bg\n',b'\0\0'),('extra',b'Bg\n',bytes([21,0,0])),('out_of_range',b'Bg\n',bytes([255,255])),('disconnected',b'B?\n',bytes([21,0]))]
 for name,graph,witness in cases:
  (p/'g.g6').write_bytes(graph);(p/'w.bin').write_bytes(witness)
  r=subprocess.run([str(exe),str(p/'g.g6'),str(p/'w.bin'),str(p/'result.json')],capture_output=True,text=True)
  assert r.returncode!=0,(name,r.stdout)
  outcomes.append({'case':name,'exit':r.returncode,'reason':r.stderr.strip()})
r=subprocess.run([str(HERE/'connected_check.exe'),'--selftest'],capture_output=True,text=True,check=True)
report={'status':'PASS','selftest':r.stdout.strip(),'rejection_tests':outcomes}
(HERE/'verifier_rejection_tests.json').write_text(json.dumps(report,indent=2),encoding='utf8')
print(json.dumps(report))
