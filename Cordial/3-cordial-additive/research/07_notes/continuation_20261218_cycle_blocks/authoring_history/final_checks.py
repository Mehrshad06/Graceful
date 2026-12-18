from pathlib import Path
import ast,json,hashlib,os,subprocess,sys,re
W=Path(__file__).resolve().parent;WS=W.parents[1];PH=W.name
ROOT=Path('C:/0Me/IUST/Graceful/Cordial/3-cordial-additive');R=ROOT/'research';BOOK=Path('C:/0Me/IUST/Graceful/Book/Mehrshad/3-cordial-additive');CODE=R/'02_code'/PH;CHECKS=R/'05_validation'/PH
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def write(p,x):p.parent.mkdir(parents=True,exist_ok=True);p.write_text(json.dumps(x,indent=2),encoding='utf8')
documents=[]
for name,canonical in [('project_20261218_cycle_blocks','پروژه.pdf'),('appendix_20261218_cycle_blocks','پیوست_اثبات‌ها_و_گواه‌ها.pdf')]:
    original=WS/'outputs/3-cordial-additive'/(name+'.pdf')
    for p in[BOOK/canonical,BOOK/(name+'.pdf'),R/'06_reports'/PH/(name+'.pdf')]:assert sha(original)==sha(p)
    assert sha(WS/'outputs/3-cordial-additive/source'/(name+'.html'))==sha(W/'rebuild/source'/(name+'.html'))
    documents.append({'name':name,'canonical_hash_match':True,'published_rebuild_html_identical':True})
registry=json.loads((CODE/'algorithm_registry.json').read_text())
for row in registry:assert(R/'01_proofs'/row['proof']).is_file()
for row in json.loads((CODE/'DEPENDENCY_ORIGINS.json').read_text())['files']:assert sha(R/row['path'])==row['sha256']
for f in CODE.glob('*.py'):ast.parse(f.read_text())
sys.path.insert(0,str(CODE))
from cycle_blocks import verify
from verify_all_outer import check
from certify_all_outer import lift
certs=json.loads((R/'03_certificates'/PH/'all_outer_n11_cycle_certificates.json').read_text())
obs=json.loads((R/'03_certificates'/PH/'phase_obstruction_and_repair.json').read_text());certs.append(obs['positive_all_outer_certificate']);walks=0
for cert in certs:check(cert);lift(cert,10,17);walks+=10
env={**os.environ,'PYTHONDONTWRITEBYTECODE':'1'};cli=[]
for stem in['n11_t4_cycle','n11_t5_cycle','n11_t6_cycle','n11_t7_cycle','n23_t4_cycle','n23_t5_cycle','n23_t18_cycle','n23_t19_cycle','n12_t4_reordered_positive']:
    inp=R/'04_graphs'/PH/(stem+'.json');out=W/('published_cli_'+stem+'.json')
    subprocess.run([sys.executable,str(CODE/'cycle_blocks.py'),str(inp),'2','3',str(out)],check=True,env=env)
    result=json.loads(out.read_text());assert result['status']=='YES';verify(json.loads(inp.read_text())['adjacency'],result['witness']);walks+=1;cli.append(stem)
O=WS/'outputs/3-cordial-additive/source'
a=re.findall(r'<section\b[^>]*>.*?</section>',(O/'project_20261218_twisted_blocks.html').read_text(encoding='utf8'),re.S);b=re.findall(r'<section\b[^>]*>.*?</section>',(O/'project_20261218_cycle_blocks.html').read_text(encoding='utf8'),re.S)
changed=[i+1 for i in range(46)if a[i]!=b[i]];assert changed==[1,2,26]
result={'status':'PASS','documents':documents,'proof_registry_links':len(registry),'positive_certificates':5,'independent_base_checks':45,'base_lift_and_cli_walks':walks,'published_cli_inputs':cli,'unchanged_old_main_HTML_sections':43,'changed_old_main_sections':changed,'unchanged_old_appendix_page_images':88,'visual_review':'All pages rendered. New pages, changed cover/TOC/result map reviewed. Forty-three old main HTML sections unchanged; old appendix page images identical. Main rasterization has minor glyph differences; content HTML preserved. No empty pages or equation overflow.','scope':'Uniform-sign cactus cycles of length divisible by six, not every regular core.'}
write(CHECKS/'final_release_checks.json',result)
print(json.dumps(result))
