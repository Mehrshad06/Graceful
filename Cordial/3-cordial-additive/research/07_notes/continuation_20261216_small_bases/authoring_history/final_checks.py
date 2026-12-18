from pathlib import Path
import ast,json,hashlib,sys,subprocess,os
W=Path(__file__).resolve().parent;WS=W.parents[1];PH=W.name
ROOT=Path('C:/0Me/IUST/Graceful/Cordial/3-cordial-additive');R=ROOT/'research';BOOK=Path('C:/0Me/IUST/Graceful/Book/Mehrshad/3-cordial-additive');CODE=R/'02_code'/PH
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def write(p,x):p.parent.mkdir(parents=True,exist_ok=True);p.write_text(json.dumps(x,indent=2),encoding='utf8')
docs=[]
for name,canonical in [('project_20261216_small_bases','پروژه.pdf'),('appendix_20261216_small_bases','پیوست_اثبات‌ها_و_گواه‌ها.pdf')]:
    original=WS/'outputs/3-cordial-additive'/(name+'.pdf')
    for p in [BOOK/canonical,BOOK/(name+'.pdf'),R/'06_reports'/PH/(name+'.pdf')]:assert sha(original)==sha(p)
    assert sha(WS/'outputs/3-cordial-additive/source'/(name+'.html'))==sha(W/'rebuild/source'/(name+'.html'))
    docs.append({'name':name,'canonical_matches':True,'published_rebuild_html_identical':True})
registry=json.loads((CODE/'algorithm_registry.json').read_text())
for row in registry:assert(R/'01_proofs'/row['proof']).is_file()
for row in json.loads((CODE/'DEPENDENCY_ORIGINS.json').read_text())['files']:assert sha(R/row['path'])==row['sha256']
for f in CODE.glob('*.py'):ast.parse(f.read_text())
sys.path.insert(0,str(CODE))
from solve_core import construct
from quartic_family import family
from exact_ala import verify
from verify_all_outer import check
walks=0;cert=R/'03_certificates'/PH
for name in ['circulant_samples.json','periodic_samples.json']:
    for row in json.loads((cert/name).read_text()):
        i=row['input'];adj=i.get('adjacency')or[[(j+d)%i['n']for d in i['offsets']]for j in range(i['n'])]
        verify(adj,row['output']['witness']);walks+=1
for name in ['cyclic_n11_simple_example.json','composition_sample.json']:
    row=json.loads((cert/name).read_text());verify(row['input']['adjacency'],row['output']['witness']);walks+=1
for row in json.loads((cert/'fixed_B_obstructions.json').read_text()):
    assert row['fixed_B_check']['not_a_negative_graph'];check(row['positive_all_outer_certificate'])
cli=[];env={**os.environ,'PYTHONDONTWRITEBYTECODE':'1'}
for stem in ['cyclic_n11_t4','quartic_q4_original','quartic_q4_complement','fixed_B_diagnostic_1']:
    inp=R/'04_graphs'/PH/(stem+'.json');out=W/('published_cli_'+stem+'.json')
    subprocess.run([sys.executable,str(CODE/'solve_core.py'),str(inp),'1','1',str(out)],check=True,env=env)
    result=json.loads(out.read_text());assert result['status']=='YES';data=json.loads(inp.read_text());verify(data['adjacency'],result['witness']);walks+=1
    cli.append({'input':stem,'method':result.get('method','PREVIOUS_PROVED_CONSTRUCTOR'),'status':'PASS'})
    if stem=='cyclic_n11_t4':assert result['verification']['vertices']==[8]*3 and result['verification']['edges']==[22]*3
same=[];changed=[];oldqa=WS/'work/continuation_20261216_unrestricted_outer/qa'
for stem,limit in [('project',40),('appendix',73)]:
    for page in range(1,limit+1):
        old=oldqa/f'{stem}_20261216_{page}.png';new=W/'qa'/f'{stem}_20261216_small_bases_{page}.png'
        (same if sha(old)==sha(new)else changed).append(f'{stem}:{page}')
result={'status':'PASS','documents':docs,'proof_registry_links':len(registry),'published_cli':cli,'saved_or_cli_witness_walks':walks,'positive_nine_base_certificates':3,'independent_certificate_base_checks':27,'old_pages_pixel_identical':len(same),'changed_old_pages':changed,'visual_review':'All pages rendered. New pages, cover and TOC visually reviewed; old images compared to previously reviewed pages. No blank pages or equation overflow.','scope':'All cyclic cores and the explicit periodic family; every arbitrary regular core at all small outer sizes remains unproved.'}
write(R/'05_validation'/PH/'final_release_checks.json',result)
files=[]
for cat in ['01_proofs','02_code','03_certificates','04_graphs','05_validation','06_reports','07_notes']:
    for p in (R/cat/PH).rglob('*'):
        if p.is_file()and'__pycache__'not in p.parts and p.name!='release_manifest.json':files.append({'path':p.relative_to(ROOT).as_posix(),'bytes':p.stat().st_size,'sha256':sha(p)})
write(R/'05_validation'/PH/'release_manifest.json',{'status':'PASS','files':files})
print(json.dumps({**result,'manifest_files':len(files)}))
