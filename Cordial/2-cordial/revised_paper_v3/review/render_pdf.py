from pathlib import Path
import subprocess,sys,shutil,re,json
from pypdf import PdfReader
from PIL import Image,ImageDraw

ROOT=Path(__file__).resolve().parents[1]
lang=sys.argv[1]
pdf=ROOT/f"build_{lang}/Ala_Graph_revised_{lang}.pdf"
out=ROOT/f"render_{lang}"
doc=PdfReader(pdf)
texts=[p.extract_text() for p in doc.pages]
assert not any("??" in t for t in texts)
emails=["K_kermanshahian@mathdep.iust.ac.ir","mehrshad_hosseini@iust.ac.ir","alaeiyan@iust.ac.ir"]
first=texts[0].replace(" ","").replace("\n","")
assert all(email in first for email in emails)
assert [first.index(x) for x in emails]==sorted(first.index(x) for x in emails)
log=pdf.with_suffix(".log").read_text(errors="replace")
assert not re.search(r"Overfull|Missing character|undefined|^!",log,re.M)
subprocess.run(["pdftoppm","-png","-r","115",str(pdf),str(out/"page")],check=True)
sheetdir=out/"sheets"
sheetdir.mkdir(exist_ok=True)
for start in range(0,len(doc.pages),4):
    sheet=Image.new("RGB",(1080,1500),"#e3e7ea")
    draw=ImageDraw.Draw(sheet)
    for j in range(min(4,len(doc.pages)-start)):
        page=Image.open(out/f"page-{start+j+1:02}.png")
        page.thumbnail((526,720))
        x=(j%2)*540
        y=(j//2)*750+20
        sheet.paste(page,(x,y))
        draw.text((x+10,y-15),f"{lang} page {start+j+1}",fill="black")
    sheet.save(sheetdir/f"pages-{start+1:02}.png")
overview=Image.new("RGB",(4*237,((len(doc.pages)+3)//4)*330),"#e3e7ea")
for i in range(len(doc.pages)):
    im=Image.open(out/f"page-{i+1:02}.png")
    im.thumbnail((234,327))
    overview.paste(im,((i%4)*237,(i//4)*330))
overview.save(out/"overview.png")
shutil.copyfile(pdf,ROOT/pdf.name)
(ROOT/f"review/render_{lang}.json").write_text(json.dumps(dict(pages=len(doc.pages),emails=emails,status="PASS"),indent=2)+"\n")
print(lang,len(doc.pages),"pages, all first-page emails and clean log")
