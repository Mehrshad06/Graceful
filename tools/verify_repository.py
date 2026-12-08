"""Verify relocated scientific files against the post-migration inventory."""
import hashlib
import json
from pathlib import Path

root=Path(__file__).resolve().parent.parent
manifest=json.loads((root/'tools/migration_manifest.json').read_text(encoding='utf-8'))
missing=[]
changed=[]
checked=0
for item in manifest['files']:
    path=root/item['destination']
    if 'pysr_runtime' in path.parts or '__pycache__' in path.parts:
        continue
    if not path.is_file():
        missing.append(item['destination'])
        continue
    expected=item.get('destination_sha256',item['sha256'])
    actual=hashlib.sha256(path.read_bytes()).hexdigest()
    if actual!=expected:
        changed.append(item['destination'])
    checked+=1
print(json.dumps(dict(checked=checked,missing=missing,changed=changed),ensure_ascii=False))
raise SystemExit(bool(missing or changed))
