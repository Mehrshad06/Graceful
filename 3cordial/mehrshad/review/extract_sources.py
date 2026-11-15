import sys,logging
sys.stdout.reconfigure(encoding='utf-8')
logging.getLogger('pypdf').setLevel(logging.ERROR)
from pathlib import Path
from pypdf import PdfReader
import hashlib,json
root=Path(r'C:\Me\Graceful\3cordial\mehrshad')
sources=[Path(r'C:\Me\Graceful\3cordial'),Path(r'C:\Me\Graceful\Cordial')]
items=[]
for base in sources:
 for p in sorted(base.rglob('*')):
  if p.is_file() and not (base==sources[0] and any(x in p.relative_to(base).parts for x in ['3cordial_j','3cordial','review','md'])):
   items.append({'path':str(p),'bytes':p.stat().st_size,'sha256':hashlib.sha256(p.read_bytes()).hexdigest()})
# Preserve the original read-only inventory; do not overwrite it on extraction reruns.
if not (root/'review'/'source_inventory.json').exists():
 (root/'review'/'source_inventory.json').write_text(json.dumps(items,ensure_ascii=False,indent=2),encoding='utf-8')
for p in sorted((root/'Book').glob('*.pdf')):
 r=PdfReader(p); pages=[page.extract_text() or '' for page in r.pages]
 out=root/'Book'/'md'/(p.stem+'.extracted.md')
 out.write_text('# '+p.name+'\n\nSource: '+str(p)+'\n\nAutomatic text extraction; equations and figures require checking against PDF.\n\n'+'\n\n'.join('## Page '+str(i+1)+'\n\n'+s for i,s in enumerate(pages)),encoding='utf-8')
 print(p.name,len(pages),'pages',sum(map(len,pages)),'characters')
 print('\n'.join(pages)[:2500])


