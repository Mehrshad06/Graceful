from pathlib import Path
import json,hashlib,importlib.util,shutil
root=Path(r'C:\Me\Graceful');new=root/'mehrshad2'
rows=json.loads((new/'audit'/'inventory.json').read_text(encoding='utf-8'))
changed=[]
for row in rows:
 p=root/row['path']
 if not p.exists() or hashlib.sha256(p.read_bytes()).hexdigest()!=row['sha256']:changed.append(row['path'])
syntax=[]
for p in new.glob('*.py'):
 compile(p.read_text(encoding='utf-8-sig'),str(p),'exec');syntax.append(p.name)
result={'original_files_checked':len(rows),'original_files_changed':changed,'python_syntax_checked':syntax,'pysr_available_in_bundled_python':bool(importlib.util.find_spec('pysr')),'julia_on_path':shutil.which('julia')}
(new/'results'/'final_checks.json').write_text(json.dumps(result,indent=2),encoding='utf-8');print(json.dumps(result,indent=2))
assert not changed
