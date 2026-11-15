from pathlib import Path
import json,hashlib,re
root=Path(r'C:\Me\Graceful\3cordial\mehrshad')
inv=json.loads((root/'review'/'source_inventory.json').read_text(encoding='utf-8-sig'))
changed=[]
for e in inv:
 p=Path(e['path'])
 if not p.exists() or hashlib.sha256(p.read_bytes()).hexdigest()!=e['sha256']:changed.append(str(p))
(root/'review'/'readonly_verification.txt').write_text(f'Files from original inventory: {len(inv)}\nChanged or missing: {len(changed)}\n'+'\n'.join(changed),encoding='utf-8')
print('original source files=',len(inv),'changed=',len(changed))
source=Path(r'C:\Me\Graceful\Cordial')
entries=[]
for p in sorted(source.rglob('*')):
 if p.is_file() and p.suffix in ['.cpp','.h','.hpp','.py','.md','.tex']:
  text=p.read_text(encoding='utf-8-sig',errors='replace')
  rules=[]
  if re.search(r'abs\s*\(|uColor > vColor|uColor >',text):rules.append('contains absolute-difference logic or text')
  if re.search(r'\([^\n;]*\+[^\n;]*\)\s*%\s*3',text):rules.append('contains addition-mod-3 expression')
  heads=[line.strip() for line in text.splitlines()[:18] if line.strip()]
  entries.append('## '+str(p)+'\n\nLines: '+str(len(text.splitlines()))+'; SHA256: '+hashlib.sha256(p.read_bytes()).hexdigest()+'\n\nAutomatic rule markers: '+', '.join(rules)+'\n\n```text\n'+'\n'.join(heads)+'\n```\n')
(root/'review'/'source_code_index.md').write_text('# Source inventory and automatic first-line index\n\nThis is an index, not a claim that every old proof or source line has been validated.\n\n'+'\n'.join(entries),encoding='utf-8')
print('source and math files indexed=',len(entries))
old=Path(r'C:\Me\Graceful\Cordial\3-cordial\mehrshad\bahar\mehrshad\tgen\graphs')
new=root/'3cordial_j'/'graphs'
matched=0
for p in sorted(new.glob('*.txt')):
 a={line.strip() for line in p.read_text().splitlines() if line.strip()}
 b={line.strip() for line in (old/p.name).read_text().splitlines() if line.strip()}
 if a!=b:raise RuntimeError('Graph list mismatch '+p.name)
 matched+=len(a)
print('re-enumerated graph matrices match=',matched)
