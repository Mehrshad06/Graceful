from pathlib import Path
import json, hashlib
from pypdf import PdfReader
root=Path(r'C:\Me\Graceful'); out=root/'mehrshad2'; (out/'audit').mkdir(exist_ok=True); (out/'audit'/'pdf_text').mkdir(exist_ok=True)
rows=[]
for p in sorted(root.rglob('*')):
 if not p.is_file() or '.git' in p.parts or 'mehrshad2' in p.parts: continue
 b=p.read_bytes(); rel=str(p.relative_to(root)); row={'path':rel,'bytes':len(b),'sha256':hashlib.sha256(b).hexdigest()}
 if p.suffix.lower() in {'.md','.cpp','.h','.hpp','.py','.sh','.tex','.html','.json','.txt','.log','.err','.csv'}:
  s=b.decode('utf-8',errors='replace'); row['lines']=len(s.splitlines())
 if p.suffix.lower()=='.pdf':
  try:
   reader=PdfReader(p); text='\n\n'.join(f'=== PAGE {i+1} ===\n'+(page.extract_text() or '') for i,page in enumerate(reader.pages)); row['pages']=len(reader.pages); row['extracted_chars']=len(text)
   target=out/'audit'/'pdf_text'/('__'.join(p.relative_to(root).parts)+'.txt'); target.write_text(text,encoding='utf-8'); print(rel, len(reader.pages),len(text),flush=True)
  except Exception as e: row['pdf_error']=str(e)
 rows.append(row)
(out/'audit'/'inventory.json').write_text(json.dumps(rows,ensure_ascii=False,indent=2),encoding='utf-8')
print('FILES',len(rows),flush=True)
