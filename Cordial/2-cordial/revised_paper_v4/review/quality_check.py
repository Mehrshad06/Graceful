"""Check preserved sources, numbering, bilingual new formulas and every PDF page."""
from collections import Counter,defaultdict
from pathlib import Path
import hashlib
import json
import re
import subprocess
from PIL import Image,ImageDraw
from pypdf import PdfReader

ROOT=Path(__file__).resolve().parents[1]
OLD=ROOT.parent/'revised_paper_v3'
MAIL=['K_kermanshahian@mathdep.iust.ac.ir','mehrshad_hosseini@iust.ac.ir','alaeiyan@iust.ac.ir']

def sha(path):return hashlib.sha256(path.read_bytes()).hexdigest()

def math_fragments(text):
    parts=re.findall(r'\$([^$]*)\$|\\\[([\s\S]*?)\\\]|\\begin\{equation\}([\s\S]*?)\\end\{equation\}',text)
    result=[]
    for group in parts:
        value=next(x for x in group if x)
        value=re.sub(r'\\text\{[^}]*\}','TEXT',value)
        value=re.sub(r'\s+','',value).rstrip(',.')
        if not re.fullmatch(r'[A-Za-z](?:_[a-z])?|\d+',value):result.append(value)
    return result

def main():
    output={'status':'PASS','figures':{},'documents':{},'visual_review':'Pending page-image inspection.'}
    for figure in (ROOT/'figures').glob('*.tex'):
        assert figure.read_bytes()==(OLD/'figures'/figure.name).read_bytes()
        output['figures'][figure.name]=sha(figure)
    mapping={}
    for lang in ('en','fa'):
        path=ROOT/f'Ala_Graph_revised_{lang}.tex'
        text=path.read_text(encoding='utf-8')
        previous=(OLD/path.name).read_text(encoding='utf-8')
        assert '{elsarticle}' in text
        assert text.count(r'\begin{figure}')==previous.count(r'\begin{figure}')==2
        assert text.count(r'\section{')==previous.count(r'\section{')==4
        assert text.count(r'\subsection{')==15
        assert r'\{0,1,2,3,4,n-4,n-3,n-2,n-1,n\}' in text
        assert r'n\le9' in text and r'n\ge10' in text and r'5\le t\le n-5' in text
        assert not re.search(r'\\textbf\{(?:Theorem|Lemma|قضیهٔ|لم)\s+[\d۰-۹]',text)
        bib=set(re.findall(r'\\bibitem\{([^}]+)\}',text))
        cited={key for keys in re.findall(r'\\cite(?:\[[^]]*\])?\{([^}]+)\}',text) for key in keys.split(',')}
        assert bib==cited and len(bib)==7
        if lang=='en':
            for name in ('Kiana Kermanshahian','Mehrshad Hosseini','Mehdi Alaeiyan'):
                assert name in text
            assert text.index('Kiana Kermanshahian')<text.index('Mehrshad Hosseini')<text.index('Mehdi Alaeiyan')
            assert text.count(r'\ead{')==3 and r'\corref{cor1}' in text and r'\cortext[cor1]' in text
        else:
            assert r'\usepackage{xepersian}' in text and '{مراجع}' in text
        aux=(ROOT/f'build_{lang}/{path.stem}.aux').read_text(encoding='utf-8')
        labels=dict(re.findall(r'\\newlabel\{([^}]+)\}\{\{([^}]+)\}',aux))
        used=re.findall(r'\\(?:eqref|ref)\{([^}]+)\}',text)
        assert set(used)<=set(labels),(lang,set(used)-set(labels))
        numbered=[(key,labels[key]) for key in re.findall(r'\\resulthead\{([^}]+)\}',text)]
        grouped=defaultdict(list)
        for key,value in numbered:
            a,b=map(int,value.split('.'))
            grouped[a].append(b)
        assert all(values==list(range(1,len(values)+1)) for values in grouped.values())
        if lang=='en':mapping={key:value for key,value in numbered}
        else:assert {key:value for key,value in numbered}==mapping
        log=(ROOT/f'build_{lang}/{path.stem}.log').read_text(encoding='utf-8',errors='replace')
        assert not re.search(r'Overfull|Missing character|undefined|^!',log,re.M)
        doc=PdfReader(ROOT/f'{path.stem}.pdf')
        pages=[page.extract_text() for page in doc.pages]
        assert not any('??' in page for page in pages)
        first=re.sub(r'\s+','',pages[0])
        assert all(email in first for email in MAIL)
        assert [first.index(email) for email in MAIL]==sorted(first.index(email) for email in MAIL)
        target=ROOT/f'render_{lang}'
        target.mkdir(exist_ok=True)
        subprocess.run(['pdftoppm','-r','105','-png',str(ROOT/f'{path.stem}.pdf'),str(target/'page')],check=True)
        images=sorted(target.glob('page-*.png'))
        assert len(images)==len(pages)
        for start in range(0,len(images),4):
            thumbs=[]
            for index,file in enumerate(images[start:start+4],start+1):
                picture=Image.open(file).convert('RGB')
                picture.thumbnail((650,900))
                tile=Image.new('RGB',(674,944),'#e7e7e7')
                tile.paste(picture,((674-picture.width)//2,32))
                ImageDraw.Draw(tile).text((12,10),f'{lang.upper()} page {index}',fill='black')
                thumbs.append(tile)
            sheet=Image.new('RGB',(1348,1888),'white')
            for index,tile in enumerate(thumbs):sheet.paste(tile,((index%2)*674,(index//2)*944))
            sheet.save(target/f'contact-{start//4+1:02}.png')
        output['documents'][lang]={'pages':len(pages),'first_page_emails':MAIL,'source_sha256':sha(path),
                                  'pdf_sha256':sha(ROOT/f'{path.stem}.pdf'),'results':len(numbered),
                                  'rendered_pages':len(images),'references':len(bib)}
    # New bilingual fragments must have matching displayed and inline mathematical content.
    for name in ('tools','quartic'):
        en=math_fragments((ROOT/f'review/{name}_en.tex').read_text(encoding='utf-8'))
        fa=math_fragments((ROOT/f'review/{name}_fa.tex').read_text(encoding='utf-8'))
        assert Counter(en)==Counter(fa),(name,Counter(en)-Counter(fa),Counter(fa)-Counter(en))
    summary=PdfReader(ROOT/'Summary_for_Advisor_v4_fa.pdf')
    assert len(summary.pages)==1
    log=(ROOT/'build_advisor/Summary_for_Advisor_v4_fa.log').read_text(encoding='utf-8',errors='replace')
    assert not re.search(r'Overfull|Missing character|undefined|^!',log,re.M)
    subprocess.run(['pdftoppm','-scale-to','1600','-png','-singlefile',str(ROOT/'Summary_for_Advisor_v4_fa.pdf'),str(ROOT/'review/advisor-preview')],check=True)
    for name in ('final_results.json','verification_results.json'):
        assert json.loads((ROOT/'verification'/name).read_text(encoding='utf-8'))['status']=='PASS'
    visual=ROOT/'review/visual_review.json'
    if visual.exists():
        record=json.loads(visual.read_text(encoding='utf-8'))
        assert all(record['pdf_sha256'][lang]==output['documents'][lang]['pdf_sha256'] for lang in ('en','fa'))
        assert record['advisor_pdf_sha256']==sha(ROOT/'Summary_for_Advisor_v4_fa.pdf')
        output['visual_review']=record['assessment']
    (ROOT/'review/result_mapping.json').write_text(json.dumps(mapping,indent=2),encoding='utf-8')
    (ROOT/'review/quality_results.json').write_text(json.dumps(output,indent=2),encoding='utf-8')
    print(json.dumps(output,ensure_ascii=False))

if __name__=='__main__':main()
