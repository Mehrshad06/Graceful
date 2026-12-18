from pathlib import Path
import ast,hashlib,json,re,shutil,sys
W=Path(__file__).resolve().parent;WS=W.parents[1];PH=W.name
ROOT=Path('C:/0Me/IUST/Graceful/Cordial/3-cordial-additive');R=ROOT/'research'
BOOK=Path('C:/0Me/IUST/Graceful/Book/Mehrshad/3-cordial-additive');O=WS/'outputs/3-cordial-additive'
def cp(a,b):b.parent.mkdir(parents=True,exist_ok=True);shutil.copy2(a,b)
def write(p,s):p.parent.mkdir(parents=True,exist_ok=True);p.write_text(s,encoding='utf8')
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def backup(p,folder):
    if p.exists()and not(folder/p.name).exists():cp(p,folder/p.name)
for name in ['block_validation.json','extension_validation.json']:assert json.loads((W/name).read_text())['status']=='PASS'
qa=json.loads((W/'qa/pdf_validation.json').read_text());assert[r['pages']for r in qa]==[47,88]and not any(r['empty_page']for r in qa)
CODE=R/'02_code'/PH;PROOF=R/'01_proofs'/PH;CERT=R/'03_certificates'/PH;GRAPHS=R/'04_graphs'/PH;CHECKS=R/'05_validation'/PH;NOTES=R/'07_notes'/PH
syntax=[]
for n in ['twisted_blocks.py','construct_with_blocks.py','make_examples.py','validate_blocks.py','validate_extensions.py']:
    ast.parse((W/n).read_text(encoding='utf8'));syntax.append(n);cp(W/n,CODE/n)
for n in ['README.md','algorithm_registry.json']:cp(W/n,CODE/n)
for n in ['PROOF_twisted_blocks_fa.md','chapter_18_fa.md']:cp(W/n,PROOF/n)
for n in ['n11_examples.json','all_outer_n11_certificates.json','fiber_symmetry_obstructions.json']:cp(W/n,CERT/n)
for row in json.loads((W/'n11_examples.json').read_text()):write(GRAPHS/f"n11_t{len(row['input']['adjacency'][0])}.json",json.dumps(row['input'],indent=2))
sys.path.insert(0,str(W));from make_examples import examples
for inp in examples(extensions=2):write(GRAPHS/f"n23_t{len(inp['adjacency'][0])}.json",json.dumps(inp,indent=2))
write(GRAPHS/'README.md','These are positive examples under a proved structural criterion. n11 degrees 4,5,6,7 and n23 degrees 4,5,18,19 are members of the explicit n=11+6h family. Their supplied triple partitions are checked from the actual matrix. This does not certify all regular cores of those degrees.\n')
for n in ['block_validation.json','extension_validation.json','build_result.json','page_comparison.json']:cp(W/n,CHECKS/n)
cp(W/'qa/pdf_validation.json',CHECKS/'pdf_validation.json');write(CHECKS/'syntax_validation.json',json.dumps({'status':'PASS','files':syntax},indent=2))
for n in ['context_brief_fa.md','validation_notes_fa.md']:cp(W/n,NOTES/n)
with(NOTES/'context_brief_fa.md').open('a',encoding='utf8')as f:f.write('\nRelease completed 2026-12-18. Explicit extension n=11+6h, h>=0, degrees4,5,n-5,n-4; added quotient blocks [[2,2],[2,2]] / [[3,2],[2,3]], all new sigma+. Tests h0..12:52 cores,468 full walks,nmax83. Main47 pages/18 chapters, appendix88 pages. The phase folder retains its 2026-12-16 research start date.\n')
origins=[]
for phase in ['continuation_20261216_unrestricted_outer','continuation_20261216_small_bases']:
    for f in (R/'02_code'/phase).rglob('*'):
        if f.is_file()and f.suffix in ['.py','.json','.exe']and'__pycache__'not in f.parts:origins.append({'path':f.relative_to(R).as_posix(),'sha256':sha(f)})
write(CODE/'DEPENDENCY_ORIGINS.json',json.dumps({'note':'Shared sibling dependencies; earlier transitive dependencies remain documented in those releases','files':origins},indent=2))
for n in ['prepare_report.py','qa_release.py','publish_release.py']:cp(W/n,NOTES/'authoring_history'/n)
write(NOTES/'authoring_history/README.md',f'Historical helpers require the original workspace at {WS.as_posix()}. Use research/06_reports/{PH}/source/build_project.mjs for the independent renderer. Computational entry point is research/02_code/{PH}/construct_with_blocks.py.\n')
for name in ['project_20261218_twisted_blocks','appendix_20261218_twisted_blocks']:
    for base in [R/'06_reports'/PH,BOOK]:cp(O/(name+'.pdf'),base/(name+'.pdf'));cp(O/'source'/(name+'.html'),base/'source'/(name+'.html'))
SRC=R/'06_reports'/PH/'source';cp(W/'project_complete.md',SRC/'project_complete.md');cp(WS/'work/logo.png',SRC/'logo.png');cp(W/'project_complete.md',BOOK/'source/project_complete_20261218_twisted_blocks.md')
# Pinned rendering-only dependencies; the mathematics code stays standard-library only.
shutil.copytree(W/'tooling',SRC/'tooling',dirs_exist_ok=True)
b=(W/'build_project.mjs').read_text(encoding='utf8').replace("'outputs/3-cordial-additive'",repr(BOOK.as_posix()))
b=b.replace(repr('work/'+PH+'/build_result.json'),"src+'/build_result_20261218_twisted_blocks.json'")
b=b.replace("path.resolve('work/continuation_20261216_twisted_blocks/tooling/node_modules')",repr((SRC/'tooling/node_modules').as_posix()))
for ref in set(re.findall(r"'(work/[^']+)'",b)):
    p=Path(ref);phase=p.parent.name;name=p.name
    if ref=='work/logo.png':dest=SRC/'logo.png'
    elif ref=='work/tails.json':dest=R/'02_code/continuation_20261215_t4_algorithms/dependencies/tails.json'
    elif name=='project_complete.md':dest=SRC/name
    elif name=='proof_complete_fa.md':dest=R/'01_proofs/continuation_20261212_t3_general/PROOF_t3_all_n_fa.md'
    elif name in ['audit_appendix_fa.md','literature_notes_fa.md','validation_notes_fa.md']:dest=R/'07_notes'/phase/name
    else:dest=R/'01_proofs'/phase/name
    assert dest.exists(),dest;b=b.replace(ref,dest.as_posix())
assert'work/'not in b
write(SRC/'build_project.mjs',b)
write(SRC/'README.md','Run node build_project.mjs. ALA_REPORT_OUTPUT selects the destination. ALA_RENDERER_MODULES may override the bundled tooling/node_modules directory. Pinned marked 15.0.12 and playwright-core 1.56.1 are included; package-lock.json supports npm ci --ignore-scripts if restoration is needed. Chrome is used at its explicit installed path. HTML embeds the fonts and logo. Mathematical code needs only Python and the documented sibling files; PDF QA additionally uses PyMuPDF, Pillow and pypdf. The old removed WindowsApps runtime is not required.\n')
archive=BOOK/'archive/20261218_before_twisted_blocks_update';canonical={}
for target,dated in [('پروژه.pdf','project_20261218_twisted_blocks.pdf'),('پیوست_اثبات‌ها_و_گواه‌ها.pdf','appendix_20261218_twisted_blocks.pdf')]:
    backup(BOOK/target,archive)
    try:cp(O/dated,BOOK/target);assert sha(O/dated)==sha(BOOK/target);canonical[target]='UPDATED_HASH_MATCH'
    except PermissionError:canonical[target]='LOCKED_USE_DATED_PDF'
latest=f'''# آخرین وضعیت: بلوک‌های سه‌تاییِ نامتقارن، ۱۸ دسامبر ۲۰۲۶

فصل۱۸ اضافه شد. **قضیهٔ کاملِ تازه با شرطِ ساختاری:** اگر تقسیمِ سه‌تاییِ هسته بلوک‌های3×3 منظم و اتصالِ تمام‌یا‌هیچ به منفردها داشته باشد، گرافِ بلوک‌های نامتعادل جنگل و مجموعِ وزن‌های مثبت و منفی مضربِ سه باشد، تمام m,k>0 با فرمولِ تکرار012 و تعیینِ شروع‌ها روی درخت حل می‌شوند. تقارنِ سه‌دوری فرض نمی‌شود.

خانوادهٔ صریح برای تمام h>=0، n=11+6h و درجه‌های4,5,n-5,n-4 ثابت شد. جابه‌جاییِ داخلیِ بلوک‌ها آزاد است. چهار ورودیِ n11,t4,5,6,7 گواهِ نه‌پایه‌ایِ مستقل دارند؛36 پایه ذخیره شد. نمونه‌های n23 نیز همراهِ ورودی‌های دقیق‌اند. برهانِ نامتناهی بر حفظِ جنگل و افزایشِ یکنواختِ شمارش‌ها تکیه دارد، نه آزمایشِ چند اندازه.

**قضیهٔ تمام هسته‌های منتظمِ دلخواه برای همهٔ اندازه‌های بیرونی هنوز کامل نشده است.** وجودِ تقسیمِ بلوکیِ مناسب برای هر هسته ثابت نشده؛ شکستِ معیار UNKNOWN است، نه NO. حکمِ قبلیِ تمام هسته‌ها با m,k>=n min(t,n-t)، درجه‌های بی‌قید1,2,3,n-3,n-2,n-1,n، گواه جامعِ n<=10، و تمام هسته‌های گردشی حفظ شده‌اند. شش نوعِ پایهٔ کوچک برای هستهٔ دلخواه همچنان هدفِ باقی‌مانده‌اند. نمونهٔ منفیِ علا نداریم.

پروژه۱۸فصل/۴۷صفحه و پیوست۸۸صفحه است. کنترل‌ها:126هویت محلی،2530پیمایش کاملِ معیارِ بلوکی،468پیمایش جداگانهٔ خانوادهٔ بالابری، و36گواهِ پایه. نسخهٔ قبلی بایگانی شد. نامِ پوشهٔ مرحله تاریخِ شروعِ پژوهش یعنی20261216 را حفظ می‌کند؛ تاریخِ انتشار20261218 است.

[پروژه](../06_reports/{PH}/project_20261218_twisted_blocks.pdf) | [پیوست](../06_reports/{PH}/appendix_20261218_twisted_blocks.pdf)

[برهان](../01_proofs/{PH}/PROOF_twisted_blocks_fa.md) | [کد و اجرا](../02_code/{PH}/README.md)

ورودیِ یکپارچه construct_with_blocks.py است: روشِ تازه، سپس روش‌های قبلی؛ --unlimited فقط تصمیمِ متناهیِ یک ورودی است و جای قضیهٔ همهٔ هسته‌ها را نمی‌گیرد.
'''
for p in [ROOT/'README.md',R/'07_notes/LATEST_STATUS.md',BOOK/'LATEST.md']:backup(p,archive if p.parent==BOOK else R/'07_notes/status_archive/20261218_before_twisted_blocks_update')
write(R/'07_notes/LATEST_STATUS.md',latest)
old=(ROOT/'README.md').read_text(encoding='utf-8-sig');history=old[old.index('## نتیجهٔ مرحلهٔ پیشین'):]if'## نتیجهٔ مرحلهٔ پیشین'in old else''
write(ROOT/'README.md','# پژوهشِ ۳ کوردیال جمعی گراف علا\n\n'+latest.replace('# آخرین وضعیت:','## آخرین وضعیت:').replace('(../','(research/')+'\n'+history)
write(BOOK/'LATEST.md',latest.replace('(../06_reports/'+PH+'/', '(').replace('(../01_proofs/', '('+(R/'01_proofs').as_posix()+'/').replace('(../02_code/', '('+(R/'02_code').as_posix()+'/'))
cp(W/'chapter_18_fa.md',BOOK/'triplet_blocks/chapter_18_fa.md')
for folder in ['triplet_blocks','t4/twisted_family','t5/twisted_family']:
    write(BOOK/folder/'README.md',f'# {folder}\n\n[Project]({(BOOK/"project_20261218_twisted_blocks.pdf").as_posix()}) | [Appendix]({(BOOK/"appendix_20261218_twisted_blocks.pdf").as_posix()}) | [Proof]({(PROOF/"PROOF_twisted_blocks_fa.md").as_posix()}) | [Code]({(CODE/"README.md").as_posix()})\n\nThe signed-forest criterion is structural. The explicit n=11+6h family has all positive outer sizes proved; not every arbitrary regular core is claimed to be in this family.\n')
cp(W/'algorithm_registry.json',BOOK/'algorithms/algorithm_registry.json')
write(CHECKS/'publication.json',json.dumps({'status':'PUBLISHED','date':'2026-12-18','phase':PH,'canonical':canonical,'project_pages':47,'appendix_pages':88},indent=2,ensure_ascii=False))
print(json.dumps({'status':'PUBLISHED','canonical':canonical},ensure_ascii=True))
