from pathlib import Path
import json, subprocess, gzip, tempfile
import pypdfium2 as pdfium
from PIL import Image,ImageDraw
from pypdf import PdfReader
HERE=Path(__file__).resolve().parent
WS=HERE.parents[1]
QA=HERE/'qa';QA.mkdir(exist_ok=True)
files=[WS/'outputs/3-cordial-additive/project_20261216_small_bases.pdf',WS/'outputs/3-cordial-additive/appendix_20261216_small_bases.pdf']
result=[]
for f in files:
    d=pdfium.PdfDocument(str(f)); reader=PdfReader(str(f)); sizes=[]
    thumbs=[]
    for i,page in enumerate(d):
        img=page.render(scale=1.15).to_pil().convert('RGB')
        img.save(QA/f'{f.stem}_{i+1}.png')
        thumb=img.copy();thumb.thumbnail((360,510))
        card=Image.new('RGB',(380,540),'#d5d5d5');card.paste(thumb,((380-thumb.width)//2,15));ImageDraw.Draw(card).text((10,522),f'{f.stem} / {i+1}',fill='black');thumbs.append(card)
        sizes.append(len(reader.pages[i].extract_text() or ''))
    for start in range(0,len(thumbs),6):
        sheet=Image.new('RGB',(380*3,540*2),'#bbb')
        for j,im in enumerate(thumbs[start:start+6]):sheet.paste(im,((j%3)*380,(j//3)*540))
        sheet.save(QA/f'{f.stem}_contact_{start//6+1}.png')
    result.append({'file':str(f),'pages':len(d),'text_characters':sizes,'empty_page':any(x<20 for x in sizes)})
(QA/'pdf_validation.json').write_text(json.dumps(result,indent=2),encoding='utf8')
print(json.dumps(result))
