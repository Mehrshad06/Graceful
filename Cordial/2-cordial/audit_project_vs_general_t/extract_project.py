from pathlib import Path
from pypdf import PdfReader
import json
P=Path(__file__).resolve().parent
pdf=Path(r'C:/0Me/IUST/Graceful/Book/Kiana_Kermanshahian/پروژه.pdf')
out=P/'pages';out.mkdir(exist_ok=True)
doc=PdfReader(pdf);pages=[]
for i,pg in enumerate(doc.pages,1):
 t=pg.extract_text() or ''
 (out/f'page-{i:02}.txt').write_text(t,encoding='utf8')
 pages.append(dict(page=i,text=t))
(P/'pages.json').write_text(json.dumps(pages,ensure_ascii=False,indent=2),encoding='utf8')
(P/'project_pages.txt').write_text('\n\n'.join(f'===== PDF PAGE {p["page"]} =====\n{p["text"]}' for p in pages),encoding='utf8')
for p in pages:
 lines=[x.strip() for x in p['text'].splitlines() if x.strip()]
 print(str(p['page']).rjust(2), ' | '.join(lines[:3])[:190])
