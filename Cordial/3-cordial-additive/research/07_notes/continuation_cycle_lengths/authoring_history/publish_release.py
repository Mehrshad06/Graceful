from pathlib import Path
import ast,hashlib,json,re,shutil,sys
W=Path(__file__).resolve().parent;WS=W.parents[1];PH=W.name
ROOT=Path('C:/0Me/IUST/Graceful/Cordial/3-cordial-additive');R=ROOT/'research';BOOK=Path('C:/0Me/IUST/Graceful/Book/Mehrshad/3-cordial-additive');O=WS/'outputs/3-cordial-additive'
def cp(a,b):b.parent.mkdir(parents=True,exist_ok=True);shutil.copy2(a,b)
def write(p,s):p.parent.mkdir(parents=True,exist_ok=True);p.write_text(s,encoding='utf8')
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def backup(p,folder):
    if p.exists()and not(folder/p.name).exists():cp(p,folder/p.name)
assert json.loads((W/'length_validation.json').read_text())['status']=='PASS'
qa=json.loads((W/'qa/pdf_validation.json').read_text());assert[r['pages']for r in qa]==[51,99]and not any(r['empty_page']for r in qa)
CODE=R/'02_code'/PH;PROOF=R/'01_proofs'/PH;CERT=R/'03_certificates'/PH;GRAPHS=R/'04_graphs'/PH;CHECKS=R/'05_validation'/PH;NOTES=R/'07_notes'/PH
syntax=[]
for n in['arbitrary_cycles.py','construct_extended.py','orientations.py','make_length_examples.py','validate_lengths.py']:
    ast.parse((W/n).read_text(encoding='utf8'));syntax.append(n);cp(W/n,CODE/n)
for n in['README.md','algorithm_registry.json']:cp(W/n,CODE/n)
for n in['PROOF_arbitrary_lengths_fa.md','chapter_20_fa.md']:cp(W/n,PROOF/n)
for n in['n11_length_examples.json','all_outer_n11_length_certificates.json','orientation_repair.json','orientation_all_outer_certificate.json']:cp(W/n,CERT/n)
for row in json.loads((W/'n11_length_examples.json').read_text()):write(GRAPHS/f"n11_t{len(row['input']['adjacency'][0])}_C4.json",json.dumps(row['input'],indent=2))
sys.path.insert(0,str(W));from make_length_examples import examples,cycle_family
for inp in examples(h=2):write(GRAPHS/f"n23_t{len(inp['adjacency'][0])}_C4.json",json.dumps(inp,indent=2))
for length in[4,8,10,14]:write(GRAPHS/f'cycle_length_{length}.json',json.dumps(cycle_family(length),indent=2))
repair=json.loads((W/'orientation_repair.json').read_text());write(GRAPHS/'n12_t4_original_order.json',json.dumps(repair['input'],indent=2));write(GRAPHS/'n12_t4_reordered.json',json.dumps({**repair['input'],**repair['output']['orientation']['partition']},indent=2))
write(GRAPHS/'README.md','All graphs here have positive constructions/certificates. n11/n23 inputs have a C4 defect graph, outside the preceding length-divisible-by-six theorem in the supplied partition. cycle_length_L is an explicit family for that even length. The two n12 inputs have identical adjacency and differ only in internal triple orders; failure of the original phase scheme is not a negative graph.\n')
for n in['length_validation.json','build_result.json','page_comparison.json']:cp(W/n,CHECKS/n)
cp(W/'qa/pdf_validation.json',CHECKS/'pdf_validation.json');write(CHECKS/'syntax_validation.json',json.dumps({'status':'PASS','files':syntax},indent=2))
for n in['context_brief_fa.md','validation_notes_fa.md']:cp(W/n,NOTES/n)
origins=[]
for phase in['continuation_20261216_unrestricted_outer','continuation_20261218_cycle_blocks']:
    for f in(R/'02_code'/phase).rglob('*'):
        if f.is_file()and f.suffix in['.py','.json','.exe']and'__pycache__'not in f.parts:origins.append({'path':f.relative_to(R).as_posix(),'sha256':sha(f)})
fixture=R/'03_certificates/continuation_20261218_cycle_blocks/phase_obstruction_and_repair.json';origins.append({'path':fixture.relative_to(R).as_posix(),'sha256':sha(fixture),'purpose':'independent validation fixture'})
write(CODE/'DEPENDENCY_ORIGINS.json',json.dumps({'note':'Shared published siblings; their earlier transitive dependencies remain documented in prior releases','files':origins},indent=2))
for n in['prepare_report.py','qa_release.py','publish_release.py']:cp(W/n,NOTES/'authoring_history'/n)
write(NOTES/'authoring_history/README.md',f'Historical authoring helpers use workspace {WS.as_posix()}. The published renderer is research/06_reports/{PH}/source/build_project.mjs. Mathematical entry point: research/02_code/{PH}/construct_extended.py.\n')
for name in['project_cycle_lengths','appendix_cycle_lengths']:
    for base in[R/'06_reports'/PH,BOOK]:cp(O/(name+'.pdf'),base/(name+'.pdf'));cp(O/'source'/(name+'.html'),base/'source'/(name+'.html'))
SRC=R/'06_reports'/PH/'source';cp(W/'project_complete.md',SRC/'project_complete.md');cp(WS/'work/logo.png',SRC/'logo.png');cp(W/'project_complete.md',BOOK/'source/project_complete_cycle_lengths.md')
tooling=R/'06_reports/continuation_20261216_twisted_blocks/source/tooling/node_modules';assert(tooling/'marked/package.json').exists()and(tooling/'playwright-core/package.json').exists()
b=(W/'build_project.mjs').read_text(encoding='utf8').replace("'outputs/3-cordial-additive'",repr(BOOK.as_posix()))
b=b.replace(repr('work/'+PH+'/build_result.json'),"src+'/build_result_cycle_lengths.json'")
b=b.replace("path.resolve('work/continuation_20261216_twisted_blocks/tooling/node_modules')",repr(tooling.as_posix()))
for ref in set(re.findall(r"'(work/[^']+)'",b)):
    p=Path(ref);phase=p.parent.name;name=p.name
    if ref=='work/logo.png':dest=SRC/'logo.png'
    elif ref=='work/tails.json':dest=R/'02_code/continuation_20261215_t4_algorithms/dependencies/tails.json'
    elif name=='project_complete.md':dest=SRC/name
    elif name=='proof_complete_fa.md':dest=R/'01_proofs/continuation_20261212_t3_general/PROOF_t3_all_n_fa.md'
    elif name in['audit_appendix_fa.md','literature_notes_fa.md','validation_notes_fa.md']:dest=R/'07_notes'/phase/name
    else:dest=R/'01_proofs'/phase/name
    assert dest.exists(),dest;b=b.replace(ref,dest.as_posix())
assert'work/'not in b;write(SRC/'build_project.mjs',b)
write(SRC/'README.md','Run node build_project.mjs. ALA_REPORT_OUTPUT selects output; ALA_RENDERER_MODULES can override shared pinned marked/playwright-core modules in the preceding twisted_blocks source/tooling. All inputs are published absolute paths. HTML embeds fonts and logo. PDF QA uses PyMuPDF/Pillow/pypdf; mathematical code is Python standard library plus the documented sibling files.\n')
archive=BOOK/'archive/before_cycle_lengths_update';canonical={}
for target,versioned in[('پروژه.pdf','project_cycle_lengths.pdf'),('پیوست_اثبات‌ها_و_گواه‌ها.pdf','appendix_cycle_lengths.pdf')]:
    backup(BOOK/target,archive)
    try:cp(O/versioned,BOOK/target);assert sha(O/versioned)==sha(BOOK/target);canonical[target]='UPDATED_HASH_MATCH'
    except PermissionError:canonical[target]='LOCKED_USE_VERSIONED_PDF'
latest=f'''# آخرین وضعیت: دورهای هم‌علامت با طولِ دلخواه

فصل۲۰ اضافه شد. **قضیهٔ قوی‌تر:** با حفظِ تقسیمِ بلوکیِ منظم، اتصالِ تمام‌یا‌هیچِ منفردها، کاکتوس بودنِ گرافِ کمکی، هم‌علامت بودنِ یال‌های هر دور و W مضربِ سه، طولِ هر دور می‌تواند هر عددِ زوجِ حداقل چهار باشد. تمام m,k>0 حل می‌شوند. شرطِ طولِ مضربِ ششِ فصل۱۹ حذف شد.

برهان از سه پایهٔ رشته‌ایِ طول4,6,8، افزودنِ001122، و جبرانِ جهانیِ اضافه/کمبودِ دورها استفاده می‌کند. لیبلِ رأس‌ها همان x+u و y+v پیمانهٔ سه است. خانواده‌های تازهٔ C4 با n=11+6h و درجه‌های4,5,n-5,n-4 و خانواده‌ای برای هر طولِ زوج ثابت شدند. جابه‌جاییِ داخلیِ بلوک‌ها آزاد است. اینها خانواده‌های مشخص‌اند، نه تمام هسته‌های آن درجه‌ها.

الگوریتمِ جهت‌های012/021 نیز ثبت شد. با بودجهٔ نامحدود، برای مجموعه‌های سه‌رأسیِ ثابت، تمام جهت‌های داخلی را از نظرِ قابل‌اعمال بودنِ همین معیار بررسی می‌کند. این تشخیصِ کامل، اثباتِ مثبت بودنِ هر هسته یا لازم بودنِ معیار نیست. مانعِ قبلی پس از10انتخابِ جهت، با معکوس کردنِ یک سه‌تایی در هر طرف، شاهدِ مثبت و نه گواهِ پایه گرفت. مجموعِ پایه‌های مثبتِ مرحله45است.

**اثباتِ تمام هسته‌های منتظمِ دلخواه و همهٔ اندازه‌های بیرونی هنوز کامل نشده است.** تقسیمِ بلوکی، هم‌علامت بودنِ هر دور و کاکتوس بودن هنوز فرض‌اند. نتایجِ بی‌قیدِ قبلی، تمام هسته‌های گردشی و قضیهٔ هر هسته با m,k>=n min(t,n-t) محفوظ‌اند. نمونهٔ منفیِ علا نداریم؛ شکستِ معیار یا اتمامِ بودجه UNKNOWN است.

پروژه۲۰فصل/۵۱صفحه و پیوست۹۹صفحه است. کنترل‌ها:4500هویت برای همهٔ طول‌های زوج4تا1002،136هسته و1056پیمایشِ کامل،108ورودیِ تازه خارج از شرطِ طولِ قبلی،24مقایسهٔ مستقلِ اتمامِ جهت‌ها. برهانِ نامتناهی از لم و جبرانِ باقی‌مانده‌ها می‌آید، نه تعمیم از اندازه‌های آزمایش‌شده.

[پروژه](../06_reports/{PH}/project_cycle_lengths.pdf) | [پیوست](../06_reports/{PH}/appendix_cycle_lengths.pdf)

[برهان](../01_proofs/{PH}/PROOF_arbitrary_lengths_fa.md) | [کد و اجرا](../02_code/{PH}/README.md)

ورودیِ یکپارچه construct_extended.py است؛ اول روشِ تازه، بعد تا64جهتِ داخلی و سپس روش‌های قبلی. --unlimited مربوط به تصمیمِ متناهیِ قدیمیِ یک گراف است؛ برای اتمامِ جهت‌ها از orientations.py --unlimited-orientations استفاده کنید. نسخهٔ قبلی بایگانی شد.
'''
for p in[ROOT/'README.md',R/'07_notes/LATEST_STATUS.md',BOOK/'LATEST.md']:backup(p,archive if p.parent==BOOK else R/'07_notes/status_archive/before_cycle_lengths_update')
write(R/'07_notes/LATEST_STATUS.md',latest)
old=(ROOT/'README.md').read_text(encoding='utf-8-sig');history=old[old.index('## نتیجهٔ مرحلهٔ پیشین'):]if'## نتیجهٔ مرحلهٔ پیشین'in old else''
write(ROOT/'README.md','# پژوهشِ ۳ کوردیال جمعی گراف علا\n\n'+latest.replace('# آخرین وضعیت:','## آخرین وضعیت:').replace('(../','(research/')+'\n'+history)
write(BOOK/'LATEST.md',latest.replace('(../06_reports/'+PH+'/', '(').replace('(../01_proofs/', '('+(R/'01_proofs').as_posix()+'/').replace('(../02_code/', '('+(R/'02_code').as_posix()+'/'))
cp(W/'chapter_20_fa.md',BOOK/'cycle_lengths/chapter_20_fa.md')
for folder in['cycle_lengths','algorithms/internal_orientations']:
    write(BOOK/folder/'README.md',f'# {folder}\n\n[Project]({(BOOK/"project_cycle_lengths.pdf").as_posix()}) | [Appendix]({(BOOK/"appendix_cycle_lengths.pdf").as_posix()}) | [Proof]({(PROOF/"PROOF_arbitrary_lengths_fa.md").as_posix()}) | [Code]({(CODE/"README.md").as_posix()})\n\nUniform-sign cactus cycles may have every even length; the remaining structural assumptions are required. Internal-orientation enumeration is complete only for applicability of this sufficient criterion on fixed triple sets. Neither result proves every regular core solved.\n')
cp(W/'algorithm_registry.json',BOOK/'algorithms/algorithm_registry.json')
write(CHECKS/'publication.json',json.dumps({'status':'PUBLISHED','phase':PH,'canonical':canonical,'project_pages':51,'appendix_pages':99},indent=2,ensure_ascii=False))
print(json.dumps({'status':'PUBLISHED','canonical':canonical},ensure_ascii=True))
