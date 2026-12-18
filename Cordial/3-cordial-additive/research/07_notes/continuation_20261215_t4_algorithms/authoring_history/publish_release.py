from pathlib import Path
import ast,hashlib,json,shutil
W=Path(__file__).resolve().parent;WS=W.parents[1]
ROOT=Path('C:/0Me/IUST/Graceful/Cordial/3-cordial-additive');R=ROOT/'research'
BOOK=Path('C:/0Me/IUST/Graceful/Book/Mehrshad/3-cordial-additive');PH=W.name;O=WS/'outputs/3-cordial-additive'
def cp(a,b):b.parent.mkdir(parents=True,exist_ok=True);shutil.copy2(a,b)
def write(p,s):p.parent.mkdir(parents=True,exist_ok=True);p.write_text(s,encoding='utf8')
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def backup(p,folder):
    dest=folder/p.name
    if p.exists()and not dest.exists():cp(p,dest)
for f in W.rglob('*.py'):ast.parse(f.read_text(encoding='utf-8-sig'))
for check in ['validation.json','dispatch_validation.json']:
    assert json.loads((W/check).read_text())['status']=='PASS'
assert json.loads((W/'projective13_validation.json').read_text())['status']=='PASS'
for f in W.glob('*.py'):
    if f.name not in ['prepare_report.py','qa_release.py','publish_release.py']:cp(f,R/'02_code'/PH/f.name)
for name in ['family_bridge.cpp','family_bridge.exe','README.md','algorithm_registry.json']:cp(W/name,R/'02_code'/PH/name)
for f in (W/'dependencies').iterdir():
    if f.is_file():cp(f,R/'02_code'/PH/'dependencies'/f.name)
for name in ['PROOF_t4_profiles_fa.md','ALGORITHMS_fa.md','chapter_10_fa.md','chapter_11_fa.md']:cp(W/name,R/'01_proofs'/PH/name)
for name in ['projective13_positive.tsv','profile_witnesses.json']:cp(W/name,R/'03_certificates'/PH/name)
for name in ['projective13.json','projective13_matrix.txt']:cp(W/name,R/'04_graphs'/PH/name)
for name in ['validation.json','dispatch_validation.json','projective13_validation.json','projective13_search.json','build_result.json']:cp(W/name,R/'05_validation'/PH/name)
cp(W/'qa/pdf_validation.json',R/'05_validation'/PH/'pdf_validation.json')
write(R/'07_notes'/PH/'context_brief_fa.md',f'''# خلاصهٔ مرحلهٔ ۱۵ دسامبر ۲۰۲۶

درجهٔ چهار هنوز برای تمام هسته‌ها ثابت نشده است. قضیهٔ جدید: B با شمارش canonical(n)، تمام محله‌های C از نوع P_i=U+e_i یا Q_i=2U-2e_i؛ H تعداد Q، n=3q+s و g=q-s-H. اگر g>=H mod3، ساخت خطی C با شمارش canonical و core=(floor(4n/3)+s,floor(4n/3),floor(4n/3)) می‌دهد. outer با جدول عمومی کامل می‌شود. برهان بلوک‌های P_i,P_i,Q_i، سه‌تایی P012 و بافر شش‌رأسی را ببینید.

هستهٔ صفحهٔ تصویریِ مرتبهٔ سه (۱۳+۱۳ رأس، درجهٔ چهار) هیچ سه‌رنگ‌آمیزی بدون سه همسایهٔ هم‌رنگ نمی‌پذیرد؛ بنابراین روشِ محله برای همهٔ هسته‌ها عمومی‌شدنی نیست. خود هسته گواه مثبت دارد: B=0000011112222,C=0101000212212,Ecore=(18,17,17)، کنترل مستقل نه پایه PASS. آن را مثال منفی ننامید.

کد unified همهٔ خانواده‌های قبلاً ثابت‌شده را با dependencyهای ثابت و رابط C++ پوشش می‌دهد. exact_ala تصمیم‌گیری متناهی کامل برای همهٔ t است، نه اثباتِ وجودِ همهٔ t. بدون سقف پایان می‌یابد؛ با سقف UNKNOWN ممکن است. profile search exhausted هم NO graph نیست. known infinite degrees unchanged: 1,2,3,n-3,n-2,n-1,n. n<=10 finite certification unchanged. نخستین خانواده‌های عمومی باز n=11,t=4,5,6,7.

گزارش: پروژه ۳۱ صفحه و پیوست ۵۱ صفحه. جدید: فصل۱۰ شرط درجه۴، فصل۱۱ الگوریتم‌ها؛ فصل۹ همچنان شرطی. validation.json: ۳۹۹۰ گراف متحقق و ۶۳۸۴۰ outer walks، ۸۱ patch، ۳۴ exact-oracle comparisons؛ dispatch_validation.json: ۴۱۴۴ constructor walks و ۴۱۱۴ universal-outer walks. syntax جدید و dependencyها کنترل شده‌اند؛ این مرحله مدعی تکرار ممیزی کامل قدیمیِ ۶۷۱ فایل نیست.
''')
for name in ['project_20261215','appendix_20261215']:
    cp(O/(name+'.pdf'),R/'06_reports'/PH/(name+'.pdf'));cp(O/'source'/(name+'.html'),R/'06_reports'/PH/'source'/(name+'.html'))
    cp(O/(name+'.pdf'),BOOK/(name+'.pdf'));cp(O/'source'/(name+'.html'),BOOK/'source'/(name+'.html'))
for name in ['project_complete.md','build_project.mjs','prepare_report.py','qa_release.py','publish_release.py']:cp(W/name,R/'06_reports'/PH/'source'/name)
cp(WS/'work/logo.png',R/'06_reports'/PH/'source/logo.png')
cp(W/'project_complete.md',BOOK/'source/project_complete_20261215.md')
build=(W/'build_project.mjs').read_text(encoding='utf8')
build=build.replace("'outputs/3-cordial-additive'",repr(BOOK.as_posix()))
mapping={
 'work/continuation_20261215_t4_algorithms/project_complete.md':R/'06_reports'/PH/'source/project_complete.md',
 'work/logo.png':R/'06_reports'/PH/'source/logo.png',
 'work/tails.json':R/'02_code'/PH/'dependencies/tails.json',
 'work/continuation_20261209/PROOF_universal_outer_fa.md':R/'01_proofs/continuation_20261209/PROOF_universal_outer_fa.md',
 'work/continuation_20261209/PROOF_n10_complete_fa.md':R/'01_proofs/continuation_20261209/PROOF_n10_complete_fa.md',
 'work/continuation_20261212_t3_general/proof_complete_fa.md':R/'01_proofs/continuation_20261212_t3_general/PROOF_t3_all_n_fa.md',
 'work/continuation_20261214_project/PROOF_n_minus_3_fa.md':R/'01_proofs/continuation_20261214_project/PROOF_n_minus_3_fa.md',
 'work/continuation_20261214_project/audit_appendix_fa.md':R/'07_notes/continuation_20261214_project/audit_appendix_fa.md',
 'work/continuation_20261215_t4_algorithms/PROOF_t4_profiles_fa.md':R/'01_proofs'/PH/'PROOF_t4_profiles_fa.md',
 'work/continuation_20261215_t4_algorithms/ALGORITHMS_fa.md':R/'01_proofs'/PH/'ALGORITHMS_fa.md'}
for a,b in mapping.items():build=build.replace(a,b.as_posix())
build=build.replace("'work/continuation_20261215_t4_algorithms/build_result.json'","src+'/build_result_20261215.json'")
assert "read('work/"not in build
write(R/'06_reports'/PH/'source/build_project.mjs',build)
statuses={}
for target,source in [('پروژه.pdf','project_20261215.pdf'),('پیوست_اثبات‌ها_و_گواه‌ها.pdf','appendix_20261215.pdf')]:
    backup(BOOK/target,BOOK/'archive/20261215_before_update')
    try:cp(O/source,BOOK/target);assert sha(O/source)==sha(BOOK/target);statuses[target]='UPDATED_HASH_MATCH'
    except PermissionError:statuses[target]='LOCKED_USE_DATED_PDF'
latest=f'''# آخرین وضعیت: ۱۵ دسامبر ۲۰۲۶

پروژهٔ ۱۱ فصلی و پیوست مستقل ثبت شدند. فصل۱۰: درجهٔ چهار با شرطِ محله و بافر، معتبر برای هر اندازه در دامنهٔ شرط؛ فصل۱۱: الگوریتمِ برهان‌ها و تصمیم‌گیریِ کامل برای ورودی متناهی. فصل۹ هنوز اثبات بی‌قید تمام درجه‌ها نیست.

درجه‌های بی‌قیدِ حل‌شده برای هر هسته و تمام اندازه‌های بیرونی: 1,2,3,n-3,n-2,n-1,n. همهٔ درجه‌ها تا n<=10 نیز گواه جامع دارند. اولین خانواده‌های باز n=11,t=4,5,6,7 هستند. نمونهٔ منفیِ علا ثابت نشده است.

[پروژه](../06_reports/{PH}/project_20261215.pdf) | [پیوست](../06_reports/{PH}/appendix_20261215.pdf)

[قضیهٔ شرط‌دار چهار](../01_proofs/{PH}/PROOF_t4_profiles_fa.md) | [ثبت الگوریتم‌ها](../01_proofs/{PH}/ALGORITHMS_fa.md) | [راهنمای کد](../02_code/{PH}/README.md)

هستهٔ ۱۳ نقطه و ۱۳ خط نشان می‌دهد فرضِ محله عمومی نیست؛ خود آن گواه مثبت دارد. UNKNOWN و شکستِ شرط کافی، NO نیستند. الگوریتم تصمیم‌گیری کامل، اثبات مثبت بودن تمام tها نیست.
'''
for p in [ROOT/'README.md',R/'07_notes/LATEST_STATUS.md',BOOK/'LATEST.md']:
    backup(p,(BOOK/'archive/20261215_before_update') if p.parent==BOOK else R/'07_notes/status_archive/20261215_before_update')
write(R/'07_notes/LATEST_STATUS.md',latest)
old=(ROOT/'README.md').read_text(encoding='utf-8-sig');history=old[old.index('## نتیجهٔ مرحلهٔ پیشین'):] if '## نتیجهٔ مرحلهٔ پیشین' in old else ''
write(ROOT/'README.md','# پژوهشِ ۳ کوردیال جمعی گراف علا\n\n'+latest.replace('# آخرین وضعیت:','## آخرین وضعیت:').replace('(../','(research/')+'\n'+history)
write(BOOK/'LATEST.md',latest.replace('(../06_reports/'+PH+'/', '(').replace('(../01_proofs/', '(C:/0Me/IUST/Graceful/Cordial/3-cordial-additive/research/01_proofs/').replace('(../02_code/', '(C:/0Me/IUST/Graceful/Cordial/3-cordial-additive/research/02_code/'))
for section,files in [('t4/profile_construction',['chapter_10_fa.md','PROOF_t4_profiles_fa.md']),('algorithms',['chapter_11_fa.md','ALGORITHMS_fa.md','algorithm_registry.json'])]:
    for name in files:cp(W/name,BOOK/section/name)
    cp(W/'README.md',BOOK/section/'README.md')
manifest=[]
for category in ['01_proofs','02_code','03_certificates','04_graphs','05_validation','06_reports','07_notes']:
    for f in (R/category/PH).rglob('*'):
        if f.is_file():manifest.append({'path':f.relative_to(ROOT).as_posix(),'bytes':f.stat().st_size,'sha256':sha(f)})
write(R/'05_validation'/PH/'release_manifest.json',json.dumps({'files':manifest,'canonical':statuses},indent=2,ensure_ascii=False))
print(json.dumps({'published_files':len(manifest),'canonical':statuses},ensure_ascii=True))

