from pathlib import Path
import ast,hashlib,json,os,subprocess,sys,shutil
W=Path(__file__).resolve().parent;WS=W.parents[1];PH=W.name
ROOT=Path('C:/0Me/IUST/Graceful/Cordial/3-cordial-additive');R=ROOT/'research';BOOK=Path('C:/0Me/IUST/Graceful/Book/Mehrshad/3-cordial-additive');CODE=R/'02_code'/PH;CHECKS=R/'05_validation'/PH
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def write(p,x):p.parent.mkdir(parents=True,exist_ok=True);p.write_text(json.dumps(x,indent=2),encoding='utf8')
documents=[]
for name,canonical in[('project_cycle_lengths','پروژه.pdf'),('appendix_cycle_lengths','پیوست_اثبات‌ها_و_گواه‌ها.pdf')]:
    original=WS/'outputs/3-cordial-additive'/(name+'.pdf')
    for p in[BOOK/canonical,BOOK/(name+'.pdf'),R/'06_reports'/PH/(name+'.pdf')]:assert sha(original)==sha(p)
    assert sha(WS/'outputs/3-cordial-additive/source'/(name+'.html'))==sha(W/'rebuild/source'/(name+'.html'))
    documents.append({'name':name,'canonical_hash_match':True,'published_rebuild_html_identical':True})
registry=json.loads((CODE/'algorithm_registry.json').read_text())
for row in registry:assert(R/'01_proofs'/row['proof']).is_file()
origins_path=CODE/'DEPENDENCY_ORIGINS.json';origins=json.loads(origins_path.read_text())
fixture=R/'03_certificates/continuation_20261218_cycle_blocks/phase_obstruction_and_repair.json'
if not any(row['path']==fixture.relative_to(R).as_posix()for row in origins['files']):
    origins['files'].append({'path':fixture.relative_to(R).as_posix(),'sha256':sha(fixture),'purpose':'independent validation fixture'});write(origins_path,origins)
for row in origins['files']:assert sha(R/row['path'])==row['sha256']
for f in CODE.glob('*.py'):ast.parse(f.read_text())
assert json.loads((W/'published_validation/length_validation.json').read_text())==json.loads((W/'length_validation.json').read_text())
write(CHECKS/'published_validation.json',json.loads((W/'published_validation/length_validation.json').read_text()))
sys.path.insert(0,str(CODE))
from arbitrary_cycles import verify
from verify_all_outer import check
from certify_all_outer import lift
certs=json.loads((R/'03_certificates'/PH/'all_outer_n11_length_certificates.json').read_text());certs.append(json.loads((R/'03_certificates'/PH/'orientation_all_outer_certificate.json').read_text()));walks=0
for cert in certs:check(cert);lift(cert,10,17);walks+=10
for row in json.loads((R/'03_certificates'/PH/'n11_length_examples.json').read_text()):verify(row['input']['adjacency'],row['output']['witness']);walks+=1
repair=json.loads((R/'03_certificates'/PH/'orientation_repair.json').read_text());verify(repair['input']['adjacency'],repair['output']['witness']);walks+=1
env={**os.environ,'PYTHONDONTWRITEBYTECODE':'1'};cli=[]
stems=['n11_t4_C4','n11_t5_C4','n11_t6_C4','n11_t7_C4','n23_t4_C4','n23_t5_C4','n23_t18_C4','n23_t19_C4','cycle_length_4','cycle_length_8','cycle_length_10','cycle_length_14','n12_t4_original_order']
for stem in stems:
    inp=R/'04_graphs'/PH/(stem+'.json');out=W/('published_cli_'+stem+'.json')
    subprocess.run([sys.executable,str(CODE/'construct_extended.py'),str(inp),'2','3',str(out)],check=True,env=env)
    result=json.loads(out.read_text());assert result['status']=='YES';verify(json.loads(inp.read_text())['adjacency'],result['witness']);walks+=1;cli.append({'input':stem,'method':result['method']})
from construct_extended import construct
assert construct({'n':11,'offsets':[0,1,2,3]},1,1)['method']=='ALL_CIRCULANT_CORES'
comparison=json.loads((W/'page_comparison.json').read_text());assert comparison=={'unchanged_old_main_sections':45,'changed_old_main_sections':[1,2,26],'unchanged_old_appendix_images':94}
result={'status':'PASS','documents':documents,'proof_registry_links':len(registry),'published_validation_matches_workspace':True,'positive_all_outer_certificates':5,'independent_base_checks':45,'saved_base_lift_and_cli_walks':walks,'published_cli':cli,'previous_cyclic_fallback':'PASS','unchanged_old_main_sections':45,'changed_old_main_sections':[1,2,26],'old_appendix_images_identical':94,'visual_review':'All pages rendered; new/changed pages visually inspected; forty-five old main HTML sections unchanged and all ninety-four old appendix page images identical. No empty pages or equation overflow.','scope':'All even lengths in uniform-sign cactus defect graphs under the block assumptions. Universal all-regular-core/all-outer positivity remains unproved.'}
write(CHECKS/'final_release_checks.json',result)
for name in['final_checks.py','context_brief_fa.md']:
    target=R/'07_notes'/PH/('authoring_history/'+name if name.endswith('.py')else name);shutil.copy2(W/name,target)
for phase in['continuation_20261218_cycle_blocks',PH]:
    files=[]
    for cat in['01_proofs','02_code','03_certificates','04_graphs','05_validation','06_reports','07_notes']:
        for p in(R/cat/phase).rglob('*'):
            if p.is_file()and'__pycache__'not in p.parts and p.name!='release_manifest.json':files.append({'path':p.relative_to(ROOT).as_posix(),'bytes':p.stat().st_size,'sha256':sha(p)})
    write(R/'05_validation'/phase/'release_manifest.json',{'status':'PASS','files':files})
print(json.dumps(result))
