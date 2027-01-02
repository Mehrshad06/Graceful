"""Read frozen inputs and call the independent section31 verifier."""
import json
from pathlib import Path
from independent_verifier import verify
root=Path(__file__).resolve().parents[1]
count=0
for p in (root/'Witnesses').glob('*.json'):
    raw=json.loads(p.read_text(encoding='utf-8-sig'))
    result=verify(raw,raw['r'],raw['s'])
    assert result['status']=='PASS',(p.name,result)
    count+=1
print('PASS',count,'independent witnesses')
