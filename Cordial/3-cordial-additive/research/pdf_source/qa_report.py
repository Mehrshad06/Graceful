from pathlib import Path
import sys,json,math
sys.stdout.reconfigure(encoding='utf-8')
from pypdf import PdfReader
import pdfplumber
from PIL import Image,ImageOps,ImageDraw
root=Path(r'C:\0Me\IUST\Graceful\Cordial\3-cordial-additive\research')
pdf=root/'PROOF_general_fa.pdf';qa=root/'pdf_source'/'qa';qa.mkdir(exist_ok=True)
r=PdfReader(pdf)
texts=[p.extract_text() or '' for p in r.pages]
(qa/'extracted_text.txt').write_text('\n\n'.join(f'PAGE {i+1}\n'+s for i,s in enumerate(texts)),encoding='utf-8')
summary=[];outside=[];imgs=[]
with pdfplumber.open(pdf) as doc:
 for i,p in enumerate(doc.pages):
  chars=p.chars
  bad=[c for c in chars if c['x0']<32 or c['x1']>p.width-32 or c['top']<12 or c['bottom']>p.height-10]
  if bad:outside.append({'page':i+1,'count':len(bad),'examples':[{'text':c['text'],'x0':c['x0'],'x1':c['x1'],'top':c['top']}for c in bad[:8]]})
  out=qa/f'page_{i+1:03d}.png'
  p.to_image(resolution=90).save(out)
  imgs.append(out)
  summary.append({'page':i+1,'characters':len(chars),'text_length':len(texts[i]),'width':p.width,'height':p.height})
for start in range(0,len(imgs),6):
 canvas=Image.new('RGB',(1170,1145),'#d9e1e6');draw=ImageDraw.Draw(canvas)
 for j,p in enumerate(imgs[start:start+6]):
  im=Image.open(p).convert('RGB');im.thumbnail((370,525))
  x=15+(j%3)*390;y=30+(j//3)*565
  canvas.paste(im,(x+(370-im.width)//2,y));draw.text((x+8,y-20),f'PAGE {start+j+1}',fill='#233f53')
 canvas.save(qa/f'contact_{start//6+1:02d}.png')
result={'pages':len(r.pages),'bytes':pdf.stat().st_size,'pages_below_120_chars':[x['page'] for x in summary if x['characters']<120],'out_of_safe_page_bounds':outside,'page_summary':summary,'has_outline':bool(r.outline)}
(qa/'pdf_validation.json').write_text(json.dumps(result,ensure_ascii=False,indent=2),encoding='utf-8')
print(json.dumps({k:v for k,v in result.items()if k!='page_summary'},ensure_ascii=False))
