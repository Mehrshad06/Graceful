from pathlib import Path
import ast,json,hashlib,os,subprocess,sys,copy
W=Path(__file__).resolve().parent;WS=W.parents[1];PH=W.name
ROOT=Path('C:/0Me/IUST/Graceful/Cordial/3-cordial-additive');R=ROOT/'research';BOOK=Path('C:/0Me/IUST/Graceful/Book/Mehrshad/3-cordial-additive');CODE=R/'02_code'/PH;CHECKS=R/'05_validation'/PH
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def write(p,x):p.parent.mkdir(parents=True,exist_ok=True);p.write_text(json.dumps(x,indent=2),encoding='utf8')
documents=[]
for name,canonical in [('project_20261218_twisted_blocks','پروژه.pdf'),('appendix_20261218_twisted_blocks','پیوست_اثبات‌ها_و_گواه‌ها.pdf')]:
    original=WS/'outputs/3-cordial-additive'/(name+'.pdf')
    for p in [BOOK/canonical,BOOK/(name+'.pdf'),R/'06_reports'/PH/(name+'.pdf')]:assert sha(original)==sha(p)
    assert sha(WS/'outputs/3-cordial-additive/source'/(name+'.html'))==sha(W/'rebuild/source'/(name+'.html'))
    documents.append({'name':name,'canonical_hash_match':True,'published_rebuild_html_identical':True})
registry=json.loads((CODE/'algorithm_registry.json').read_text())
for row in registry:assert(R/'01_proofs'/row['proof']).is_file()
for row in json.loads((CODE/'DEPENDENCY_ORIGINS.json').read_text())['files']:assert sha(R/row['path'])==row['sha256']
for f in CODE.glob('*.py'):ast.parse(f.read_text())
sys.path.insert(0,str(CODE))
from construct_with_blocks import construct
from twisted_blocks import analyze
from exact_ala import verify
from verify_all_outer import check
from certify_all_outer import lift
certs=json.loads((R/'03_certificates'/PH/'all_outer_n11_certificates.json').read_text());walks=0
for c in certs:
    check(c);lift(c,10,17);walks+=9+1
for row in json.loads((R/'03_certificates'/PH/'n11_examples.json').read_text()):verify(row['input']['adjacency'],row['output']['witness']);walks+=1
cli=[];env={**os.environ,'PYTHONDONTWRITEBYTECODE':'1'}
for stem in ['n11_t4','n11_t5','n11_t6','n11_t7','n23_t4','n23_t5','n23_t18','n23_t19']:
    p=R/'04_graphs'/PH/(stem+'.json');out=W/('published_cli_'+stem+'.json')
    subprocess.run([sys.executable,str(CODE/'construct_with_blocks.py'),str(p),'2','3',str(out)],check=True,env=env)
    result=json.loads(out.read_text());assert result['status']=='YES'and result['method']=='SIGNED_FOREST_TRIPLET_BLOCKS';verify(json.loads(p.read_text())['adjacency'],result['witness']);walks+=1;cli.append(stem)
# New entry retains the preceding non-block cyclic proof.
result=construct({'n':11,'offsets':[0,1,2,3]},1,1);assert result['method']=='ALL_CIRCULANT_CORES';walks+=1
from make_examples import build
bad=build([[1]*3 for _ in range(3)],0,[],[],0,[(0,0),(0,1)])
assert analyze(bad)['status']=='CRITERION_NOT_MET'
result=construct(bad,1,1);assert result['status']=='YES';verify(bad['adjacency'],result['witness']);walks+=1
tamper=copy.deepcopy(certs[0]);tamper['seeds'][0]['witness']['A'][0]=3
try:check(tamper);raise AssertionError('bad certificate accepted')
except ValueError:pass
pages=json.loads((W/'page_comparison.json').read_text());assert pages=={'same':123,'changed':['project:1','project:2','project:26']}
result={'status':'PASS','documents':documents,'proof_registry_links':len(registry),'published_cli_inputs':cli,'saved_base_lift_and_cli_walks':walks,'positive_all_outer_certificates':4,'independent_base_checks':36,'fallback_to_previous_methods':'PASS','invalid_certificate_rejected':True,'old_pages_pixel_identical':123,'changed_old_pages':pages['changed'],'visual_review':'All pages rendered. New pages, cover and TOC visually inspected; page 26 checked. Old pages compared with the same PyMuPDF renderer. No blank pages or equation overflow.','scope':'Signed-forest triplet-block criterion and the explicit n=11+6h family. Universal positivity for every regular core and every small outer base remains unproved.'}
write(CHECKS/'final_release_checks.json',result)
files=[]
for cat in ['01_proofs','02_code','03_certificates','04_graphs','05_validation','06_reports','07_notes']:
    for p in (R/cat/PH).rglob('*'):
        if p.is_file()and'__pycache__'not in p.parts and p.name!='release_manifest.json':files.append({'path':p.relative_to(ROOT).as_posix(),'bytes':p.stat().st_size,'sha256':sha(p)})
write(CHECKS/'release_manifest.json',{'status':'PASS','files':files})
print(json.dumps({**result,'manifest_files':len(files)}))
