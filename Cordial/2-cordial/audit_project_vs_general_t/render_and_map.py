from pathlib import Path
import subprocess,json,re
from PIL import Image,ImageDraw
from pypdf import PdfReader
P=Path(__file__).resolve().parent
pdf=Path(r'C:/0Me/IUST/Graceful/Book/Kiana_Kermanshahian/پروژه.pdf')
out=P/'render';out.mkdir(exist_ok=True)
subprocess.run(['pdftoppm','-png','-r','100',str(pdf),str(out/'page')],check=True)
original=PdfReader(r'C:/0Me/IUST/Graceful/Book/Kiana_Kermanshahian/Ala_Graph_elsarticle_clean.pdf')
(P/'article_pages.json').write_text(json.dumps([dict(page=i+1,text=p.extract_text()) for i,p in enumerate(original.pages)],ensure_ascii=False,indent=2),encoding='utf8')
(P/'article_pages.txt').write_text('\n'.join(f'\n===== ARTICLE PDF PAGE {i+1} =====\n{p.extract_text()}' for i,p in enumerate(original.pages)),encoding='utf8')
data=json.loads((P/'pages.json').read_text(encoding='utf8'))
inventory=[]
for p in data:
 for line in p['text'].splitlines():
  if re.match(r'\s*(?:\d+\.)+\d*',line) or any(x in line for x in ['فصل','قضیهCahit','نتیجهگیری']):
   inventory.append(dict(page=p['page'],line=line.strip()))
(P/'case_inventory.json').write_text(json.dumps(inventory,ensure_ascii=False,indent=2),encoding='utf8')
focus=[10,14,19,22,23,27,29,30,38,39,41,42,43,44,46,48,49,53,56,58,60,62,63,65,66,68,69,70,71,72]
for st in range(0,len(focus),4):
 sheet=Image.new('RGB',(1080,1500),'#e3e7ea');d=ImageDraw.Draw(sheet)
 for j,i in enumerate(focus[st:st+4]):
  im=Image.open(out/f'page-{i:02}.png');im.thumbnail((526,720));x=j%2*540;y=j//2*750+20
  sheet.paste(im,(x,y));d.text((x+15,y-15),f'PDF page {i}',fill='black')
 sheet.save(out/f'focus-{st//4+1:02}.png')
print('Rendered 73 PDF pages, article pages',len(original.pages),'case heading records',len(inventory))
