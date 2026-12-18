from pathlib import Path
import ast,hashlib,json,re,shutil,sys
W=Path(__file__).resolve().parent;WS=W.parents[1];PH=W.name
ROOT=Path('C:/0Me/IUST/Graceful/Cordial/3-cordial-additive');R=ROOT/'research';BOOK=Path('C:/0Me/IUST/Graceful/Book/Mehrshad/3-cordial-additive');O=WS/'outputs/3-cordial-additive'
def cp(a,b):b.parent.mkdir(parents=True,exist_ok=True);shutil.copy2(a,b)
def write(p,s):p.parent.mkdir(parents=True,exist_ok=True);p.write_text(s,encoding='utf8')
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def backup(p,folder):
    if p.exists()and not(folder/p.name).exists():cp(p,folder/p.name)
assert json.loads((W/'cycle_validation.json').read_text())['status']=='PASS'
assert json.loads((W/'phase_obstruction_and_repair.json').read_text())['status']=='PASS'
qa=json.loads((W/'qa/pdf_validation.json').read_text());assert[r['pages']for r in qa]==[49,94]and not any(r['empty_page']for r in qa)
CODE=R/'02_code'/PH;PROOF=R/'01_proofs'/PH;CERT=R/'03_certificates'/PH;GRAPHS=R/'04_graphs'/PH;CHECKS=R/'05_validation'/PH;NOTES=R/'07_notes'/PH
syntax=[]
for n in ['cycle_blocks.py','construct_with_cycles.py','make_cycle_examples.py','validate_cycles.py','phase_obstruction.py']:
    ast.parse((W/n).read_text(encoding='utf8'));syntax.append(n);cp(W/n,CODE/n)
for n in ['README.md','algorithm_registry.json']:cp(W/n,CODE/n)
for n in ['PROOF_cycle_blocks_fa.md','chapter_19_fa.md']:cp(W/n,PROOF/n)
for n in ['n11_cycle_examples.json','all_outer_n11_cycle_certificates.json','phase_obstruction_and_repair.json']:cp(W/n,CERT/n)
for row in json.loads((W/'n11_cycle_examples.json').read_text()):write(GRAPHS/f"n11_t{len(row['input']['adjacency'][0])}_cycle.json",json.dumps(row['input'],indent=2))
sys.path.insert(0,str(W));from make_cycle_examples import examples,degree_family
for inp in examples(h=2):write(GRAPHS/f"n23_t{len(inp['adjacency'][0])}_cycle.json",json.dumps(inp,indent=2))
for t in[4,5,7]:write(GRAPHS/f'n{3*t}_t{t}_degree_family.json',json.dumps(degree_family(t),indent=2))
obs=json.loads((W/'phase_obstruction_and_repair.json').read_text());write(GRAPHS/'n12_t4_original_phase_obstruction.json',json.dumps(obs['original_input'],indent=2));write(GRAPHS/'n12_t4_reordered_positive.json',json.dumps(obs['positive_all_outer_certificate']['input'],indent=2))
write(GRAPHS/'README.md','All these Ala graphs have positive certificates/constructions. The n12 original ordered partition obstructs only the positive-slope phase formula, not the graph. Reordering three B triples gives a positive nine-base certificate for the identical adjacency matrix. n11/n23 examples have a defect C6 and are covered by the new cactus theorem; they do not represent every core of their degree.\n')
for n in ['cycle_validation.json','build_result.json','page_comparison.json']:cp(W/n,CHECKS/n)
cp(W/'qa/pdf_validation.json',CHECKS/'pdf_validation.json');write(CHECKS/'syntax_validation.json',json.dumps({'status':'PASS','files':syntax},indent=2))
for n in ['context_brief_fa.md','validation_notes_fa.md']:cp(W/n,NOTES/n)
for n in ['probe_cycles.py','cycle_probe.json']:cp(W/n,NOTES/'exploration'/n)
write(NOTES/'exploration/README.md','Finite sign-pattern diagnostics only. These computations are not used as an infinite theorem. The theorem uses the explicit cycle target identity, cactus compatibility and the preceding block counts.\n')
origins=[]
for phase in ['continuation_20261216_unrestricted_outer','continuation_20261216_twisted_blocks']:
    for f in (R/'02_code'/phase).rglob('*'):
        if f.is_file()and f.suffix in ['.py','.json','.exe']and'__pycache__'not in f.parts:origins.append({'path':f.relative_to(R).as_posix(),'sha256':sha(f)})
write(CODE/'DEPENDENCY_ORIGINS.json',json.dumps({'note':'Shared sibling dependencies; their transitive origins remain documented in the preceding releases','files':origins},indent=2))
for n in ['prepare_report.py','qa_release.py','publish_release.py']:cp(W/n,NOTES/'authoring_history'/n)
write(NOTES/'authoring_history/README.md',f'Historical helpers require the original workspace {WS.as_posix()}. Use research/06_reports/{PH}/source/build_project.mjs for the published renderer and research/02_code/{PH}/construct_with_cycles.py for construction.\n')
for name in ['project_20261218_cycle_blocks','appendix_20261218_cycle_blocks']:
    for base in[R/'06_reports'/PH,BOOK]:cp(O/(name+'.pdf'),base/(name+'.pdf'));cp(O/'source'/(name+'.html'),base/'source'/(name+'.html'))
SRC=R/'06_reports'/PH/'source';cp(W/'project_complete.md',SRC/'project_complete.md');cp(WS/'work/logo.png',SRC/'logo.png');cp(W/'project_complete.md',BOOK/'source/project_complete_20261218_cycle_blocks.md')
tooling=R/'06_reports/continuation_20261216_twisted_blocks/source/tooling/node_modules';assert(tooling/'marked/package.json').exists()and(tooling/'playwright-core/package.json').exists()
b=(W/'build_project.mjs').read_text(encoding='utf8').replace("'outputs/3-cordial-additive'",repr(BOOK.as_posix()))
b=b.replace(repr('work/'+PH+'/build_result.json'),"src+'/build_result_20261218_cycle_blocks.json'")
b=b.replace("path.resolve('work/continuation_20261216_twisted_blocks/tooling/node_modules')",repr(tooling.as_posix()))
for ref in set(re.findall(r"'(work/[^']+)'",b)):
    p=Path(ref);phase=p.parent.name;name=p.name
    if ref=='work/logo.png':dest=SRC/'logo.png'
    elif ref=='work/tails.json':dest=R/'02_code/continuation_20261215_t4_algorithms/dependencies/tails.json'
    elif name=='project_complete.md':dest=SRC/name
    elif name=='proof_complete_fa.md':dest=R/'01_proofs/continuation_20261212_t3_general/PROOF_t3_all_n_fa.md'
    elif name in ['audit_appendix_fa.md','literature_notes_fa.md','validation_notes_fa.md']:dest=R/'07_notes'/phase/name
    else:dest=R/'01_proofs'/phase/name
    assert dest.exists(),dest;b=b.replace(ref,dest.as_posix())
assert'work/'not in b;write(SRC/'build_project.mjs',b)
write(SRC/'README.md','Run node build_project.mjs. ALA_REPORT_OUTPUT selects destination; ALA_RENDERER_MODULES can override the pinned marked/playwright-core directory shared from the preceding twisted_blocks report source/tooling. All source inputs are published absolute paths. HTML embeds fonts and logo. Python math code is standard library; PDF QA uses PyMuPDF, Pillow, pypdf.\n')
archive=BOOK/'archive/20261218_before_cycle_blocks_update';canonical={}
for target,dated in [('پروژه.pdf','project_20261218_cycle_blocks.pdf'),('پیوست_اثبات‌ها_و_گواه‌ها.pdf','appendix_20261218_cycle_blocks.pdf')]:
    backup(BOOK/target,archive)
    try:cp(O/dated,BOOK/target);assert sha(O/dated)==sha(BOOK/target);canonical[target]='UPDATED_HASH_MATCH'
    except PermissionError:canonical[target]='LOCKED_USE_DATED_PDF'
latest=f'''# آخرین وضعیت: دورهای سازگارِ بلوکی، ۱۸ دسامبر ۲۰۲۶

فصل۱۹ اضافه شد. **قضیهٔ تازه:** با حفظِ شرط‌های بلوکیِ فصل۱۸، گرافِ کمکی می‌تواند کاکتوس باشد، به شرطِ آنکه طولِ هر دور مضربِ شش، علامتِ همهٔ یال‌های همان دور یکسان و مجموعِ وزنِ کل مضربِ سه باشد. دورها مجازند رأس مشترک داشته باشند؛ علامتِ دورهای مختلف می‌تواند متفاوت باشد. تمام m,k>0 با فرمولِ تکرار012 حل می‌شوند. شرطِ جنگلِ قبلی در این کلاس حذف شد.

رنگِ هدفِ هر دور از001122 تکرارشونده و یک تعویض ساخته می‌شود؛ معادلهٔ مجموعِ متناوب، بسته شدنِ دور را تضمین می‌کند. خانواده‌های تازهٔ n=11+6h در درجه‌های4,5,n-5,n-4 و خانوادهٔ n=3t در هر درجهٔt>=3 و متممِ درجهٔ2t، برای تمام اندازه‌های بیرونی ثابت شدند. اینها خانواده‌هایی در هر درجه‌اند و تمام هسته‌های آن درجه را پوشش نمی‌دهند.

یک مانعِ دقیق برای شروع‌های012 در ترتیبِ ثابتِ سه‌تایی‌ها ثبت شد: هستهٔ چهارمنتظمِ n12 با دورِ چهارتاییِ علامت‌متناوب. همهٔ6561فازِ آن ترتیب شکست می‌خورند، اما با معکوس کردنِ ترتیبِ سه سه‌تاییِ B، همان گراف گواهِ مثبتِ نه‌پایه‌ای دارد. این، نمونهٔ منفیِ علا نیست. در مجموع45پایهٔ مثبت در گواه‌ها ذخیره شد.

**قضیهٔ تمام هسته‌های منتظمِ دلخواه برای همهٔ اندازه‌های بیرونی هنوز کامل نشده است.** تقسیمِ بلوکی، دورهای علامت‌مخلوط و دورهای هم‌پوشان همچنان شکاف‌های روش‌اند. نتایجِ بی‌قید قبلی، همهٔ هسته‌های گردشی و قضیهٔ هر هسته با m,k>=n min(t,n-t) محفوظ‌اند. نمونهٔ منفیِ علا نداریم.

پروژه۱۹فصل/۴۹صفحه و پیوست۹۴صفحه است. کنترل‌ها:1508هویتِ دور،همهٔ729جابه‌جاییِ C6 با هر دو علامت،124هسته و1036پیمایشِ کامل. 108ورودیِ تازه در تقسیمِ داده‌شده از معیارِ جنگلِ قبلی خارج بودند. برهانِ نامتناهی از لمِ صریح و سازگاریِ معادله‌ها می‌آید؛ آزمایشِ محدود جای آن را نگرفته است.

[پروژه](../06_reports/{PH}/project_20261218_cycle_blocks.pdf) | [پیوست](../06_reports/{PH}/appendix_20261218_cycle_blocks.pdf)

[برهان](../01_proofs/{PH}/PROOF_cycle_blocks_fa.md) | [کد و اجرا](../02_code/{PH}/README.md)

ورودیِ یکپارچه construct_with_cycles.py است و پس از معیارِ تازه از تمام روش‌های قبلی استفاده می‌کند. شکستِ معیار UNKNOWN است؛ --unlimited فقط تصمیمِ متناهیِ یک ورودی است و جای حکمِ همهٔ هسته‌ها را نمی‌گیرد. نسخهٔ پیشین بایگانی شد.
'''
for p in[ROOT/'README.md',R/'07_notes/LATEST_STATUS.md',BOOK/'LATEST.md']:backup(p,archive if p.parent==BOOK else R/'07_notes/status_archive/20261218_before_cycle_blocks_update')
write(R/'07_notes/LATEST_STATUS.md',latest)
old=(ROOT/'README.md').read_text(encoding='utf-8-sig');history=old[old.index('## نتیجهٔ مرحلهٔ پیشین'):]if'## نتیجهٔ مرحلهٔ پیشین'in old else''
write(ROOT/'README.md','# پژوهشِ ۳ کوردیال جمعی گراف علا\n\n'+latest.replace('# آخرین وضعیت:','## آخرین وضعیت:').replace('(../','(research/')+'\n'+history)
write(BOOK/'LATEST.md',latest.replace('(../06_reports/'+PH+'/', '(').replace('(../01_proofs/', '('+(R/'01_proofs').as_posix()+'/').replace('(../02_code/', '('+(R/'02_code').as_posix()+'/'))
cp(W/'chapter_19_fa.md',BOOK/'cycle_blocks/chapter_19_fa.md')
for folder in['cycle_blocks','t4/cycle_family','t5/cycle_family']:
    write(BOOK/folder/'README.md',f'# {folder}\n\n[Project]({(BOOK/"project_20261218_cycle_blocks.pdf").as_posix()}) | [Appendix]({(BOOK/"appendix_20261218_cycle_blocks.pdf").as_posix()}) | [Proof]({(PROOF/"PROOF_cycle_blocks_fa.md").as_posix()}) | [Code]({(CODE/"README.md").as_posix()})\n\nExact scope: regular triplet blocks with a cactus defect graph, uniform-sign cycles of length divisible by six, and signed total divisible by three. Every positive outer size is proved under these conditions. This is not a theorem for every regular core.\n')
cp(W/'algorithm_registry.json',BOOK/'algorithms/algorithm_registry.json')
write(CHECKS/'publication.json',json.dumps({'status':'PUBLISHED','date':'2026-12-18','phase':PH,'canonical':canonical,'project_pages':49,'appendix_pages':94},indent=2,ensure_ascii=False))
print(json.dumps({'status':'PUBLISHED','canonical':canonical},ensure_ascii=True))
