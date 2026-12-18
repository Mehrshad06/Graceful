from pathlib import Path
import ast,json,hashlib,shutil,re
W=Path(__file__).resolve().parent;WS=W.parents[1];PH=W.name
ROOT=Path('C:/0Me/IUST/Graceful/Cordial/3-cordial-additive');R=ROOT/'research'
BOOK=Path('C:/0Me/IUST/Graceful/Book/Mehrshad/3-cordial-additive');O=WS/'outputs/3-cordial-additive'
def cp(a,b):b.parent.mkdir(parents=True,exist_ok=True);shutil.copy2(a,b)
def write(p,s):p.parent.mkdir(parents=True,exist_ok=True);p.write_text(s,encoding='utf8')
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def backup(p,folder):
    if p.exists()and not(folder/p.name).exists():cp(p,folder/p.name)
for n in ['circulant_validation.json','periodic_validation.json','probe_validation.json','release_validation.json']:assert json.loads((W/n).read_text())['status']=='PASS'
qa=json.loads((W/'qa/pdf_validation.json').read_text());assert [r['pages']for r in qa]==[45,82]and not any(r['empty_page']for r in qa)
code=R/'02_code'/PH;proof=R/'01_proofs'/PH;cert=R/'03_certificates'/PH;graphs=R/'04_graphs'/PH;checks=R/'05_validation'/PH;notes=R/'07_notes'/PH
syntax=[]
for n in ['circulant_all_degrees.py','quartic_family.py','solve_core.py','validate_circulant.py','validate_periodic.py','validate_probes.py']:
    ast.parse((W/n).read_text());syntax.append(n);cp(W/n,code/n)
for n in ['periodic_phases.json','README.md','algorithm_registry.json']:cp(W/n,code/n)
for n in ['profile_probe','profile_probe_odd','profile_probe_mod2']:
    cp(W/(n+'.cpp'),code/'exploration'/(n+'.cpp'));cp(W/(n+'.exe'),code/(n+'.exe'))
write(code/'exploration/README.md','These diagnostics test the completion of prescribed B labels only. FIXED_B_OBSTRUCTION and NO_FIXED_B_COMPLETION are not negative Ala graphs. The same three inputs have positive nine-base certificates. Compile from the parent code directory with g++ -std=c++17 -O2 exploration/profile_probe.cpp -o profile_probe.exe, and similarly for the odd/mod2 variants. validate_probes.py independently exhausts C labels, realizes the regular graph, then verifies positive certificates with a different B.\n')
for n in ['PROOF_circulant_all_n_fa.md','PROOF_periodic_repair_fa.md','chapter_16_fa.md','chapter_17_fa.md']:cp(W/n,proof/n)
for n in ['circulant_samples.json','periodic_samples.json','fixed_B_obstructions.json','cyclic_n11_simple_example.json','composition_sample.json','parity_obstruction_rows.json']:cp(W/n,cert/n)
for n in ['circulant_validation.json','periodic_validation.json','probe_validation.json','release_validation.json','build_result.json']:cp(W/n,checks/n)
cp(W/'qa/pdf_validation.json',checks/'pdf_validation.json')
write(checks/'syntax_validation.json',json.dumps({'status':'PASS','files':syntax},indent=2))
example=json.loads((W/'cyclic_n11_simple_example.json').read_text());write(graphs/'cyclic_n11_t4.json',json.dumps(example['input'],indent=2))
import sys
sys.path.insert(0,str(W));from quartic_family import family
for q in [2,4]:
    for comp in [False,True]:write(graphs/f'quartic_q{q}_{"complement"if comp else"original"}.json',json.dumps(family(q,comp),indent=2))
for i,row in enumerate(json.loads((W/'fixed_B_obstructions.json').read_text()),1):write(graphs/f'fixed_B_diagnostic_{i}.json',json.dumps(row['input'],indent=2))
write(graphs/'README.md','All inputs are positive Ala examples. The fixed_B_diagnostic files carry an intentionally uncompletable prescribed B coloring; positive all-outer certificates are in 03_certificates. Cyclic offsets and the periodic-family metadata describe the exact supplied indexing.\n')
for n in ['validation_notes_fa.md']:cp(W/n,notes/n)
context='''# خلاصهٔ ادامه: هستهٔ گردشی و ترمیمِ دوره‌ای

مرحلهٔ فعال continuation_20261216_small_bases است. قضیهٔ تازه: برای هر هستهٔ cyclic-offset با n>=1 و S ناتهی زیرمجموعهZ_n و t=|S|، تمام m,k>0 حل شده‌اند. این، همهٔ هسته‌های منتظم دلخواه نیست. اندیس صفر: eta=1 اگر n%3=2 وگرنه0، B_i=(i+eta)%3، C_j=(((j+tau)%n)+eta)%3. n%3=0:tau0. n%3=1:z=#offsets(s+tau modn)%3=2 باید floor(t/3) شود. n%3=2:z=#offsets با باقیمانده1 بایدceil(t/3) شود. tau+=3 همهٔ برش‌ها را می‌گردد؛ z حداکثر1عوض می‌شود و میانگین tq/n یاt(q+1)/n هدف را بینmin/max می‌گذارد. n1مستقیم. هستهcounts canonical(n) هرطرف و kappa=(K+r,K,K),nt=3K+r. پس81residue completion قبلی همهٔm,k را می‌دهد.

برای S={0,...,t-1} فرمول بسته:tau=n-1 فقط اگر n%3=2 وt%3=1، وگرنه0. اندیس1: n%3=0/1 رویB,C تکرار012؛ n%3=2,t%3=0/2 رویهردو120؛ باقی B120 وC=2followed120. اینها rawcorelabels هستند؛ outercompletion دو globalshift رنگی جدا می‌دهد. نمونه n11t4m=k1 A=D0,B12012012012,C21201201201,V8each,E22each. برای Sدلخواه findshiftO(n+t), نهجست‌وجوی3^n. متمم هم cyclicاست اما ممکن استtauجدید بخواهد.

خانوادهٔF_q,q>=2,n3q+1,4reg: Bگروه‌هاq+1,q,q؛ Cگروه‌هاq-1,q+1,q+1. B0_i بهدوC1_i,i+1 ودوC2_i,i+1 وصل؛ برایB1 فهرستC0+C2 طول2q، هرجایگاهj بهB1_jmodq وB1_(j+1)modq؛ برایB2 فهرستC0+C1. badB گروه‌هاconstant0,1,2؛ profiles(0,2,2),(2,0,2),(2,2,0) باcountsq-1,q+1,q+1. بااینbadB هیچcompletion m=k1برایتمامqنیست: momenta+d=2jmod3 وparitye0+e_(a-d)+ea+ed=U+ejmod2 هیچ9زوجی ندارد. این NOT negativegraphاست. positiveFq درهرگروهlabel(i+phase)%3؛ qmod0 B000,C201؛ qmod1 B100,C002؛ qmod2 B002,C000. middle(q+1,q,q)،core(4q+2,4q+1,4q+1). exact12AP+10boundaryformula ⇒q+=3 givescore+=12U،سهbaseq3,4,2. همانmiddleبرایمتممdegree n4 givescore=n(q-1)U. composeoriginalquarticcomponents via matchingphasepairs triple00,11,22؛rem1 00؛rem2 12,21 ⇒canonicalmiddle+concentratedcore. فقطexactconstructedfamily،notallrealizationsprofilehist.

کدsolve_core.py:offsetinputیاindexedcyclic→قضیهگردشی؛exactperiodicfamilytagباactualadjacencycheck→periodic؛otherwise previousconstruct_any. UNKNOWN !=NO. optionalunlimited exhaustivefinite یکinput راdecideمی‌کند،نهقضیههمهGها. verifyهرYES راallvertex/edgewalkمی‌کند. commonlibs در siblingcontinuation_20261216_unrestricted_outer وearlierphases.

تست‌ها2036alloffsetsets n<=10،18432fullwalk،162largercoreتا1001،81residue،816delta؛periodic5103formula،720fullwalk،39badBprofile،9parity؛3fixedBdiagnostics15309Cexhaustions+27positivebases. Fullgenericarbitrary-coretheorem هنوزباز. قبلاًallG all t برایm,k>=n min(t,n-t) ثابت؛unconditionaldegrees1,2,3,n-3,n-2,n-1,n وn<=10finiteallcore محفوظ. genericfirstremaining n11 t4,5,6,7 کوچکouter؛negativeAla نداریم. پروژه17فصل45صفحه،پیوست82صفحه. proofs01code02cert03graphs04validation05reports06notes07. برایادامهsmallouterallG focus،fixedBانتخاب راuniversallysufficientفرضنکن.
'''
write(notes/'context_brief_fa.md',context)
origins=[]
for phase in ['continuation_20261216_unrestricted_outer','continuation_20261215_general_degree','continuation_20261215_t4_algorithms']:
    for f in (R/'02_code'/phase).rglob('*'):
        if f.is_file()and f.suffix in ['.py','.cpp','.hpp','.json','.exe']and'__pycache__'not in f.parts:origins.append({'path':f.relative_to(R).as_posix(),'sha256':sha(f)})
write(code/'DEPENDENCY_ORIGINS.json',json.dumps({'note':'Shared published sibling dependencies, not copied or rewritten in this release','files':origins},indent=2))
for n in ['prepare_report.py','qa_release.py','publish_release.py','check_release.py']:cp(W/n,notes/'authoring_history'/n)
write(notes/'authoring_history/README.md',f'Workspace authoring helpers depend on the original layout at {WS.as_posix()}. Use research/06_reports/{PH}/source/build_project.mjs for the independent published renderer.\n')
for name in ['project_20261216_small_bases','appendix_20261216_small_bases']:
    for base in [R/'06_reports'/PH,BOOK]:cp(O/(name+'.pdf'),base/(name+'.pdf'));cp(O/'source'/(name+'.html'),base/'source'/(name+'.html'))
SRC=R/'06_reports'/PH/'source';cp(W/'project_complete.md',SRC/'project_complete.md');cp(WS/'work/logo.png',SRC/'logo.png');cp(W/'project_complete.md',BOOK/'source/project_complete_20261216_small_bases.md')
b=(W/'build_project.mjs').read_text(encoding='utf8').replace("'outputs/3-cordial-additive'",repr(BOOK.as_posix()))
b=b.replace(repr('work/'+PH+'/build_result.json'),"src+'/build_result_20261216_small_bases.json'")
for ref in set(re.findall(r"'(work/[^']+)'",b)):
    path=Path(ref);phase=path.parent.name;name=path.name
    if ref=='work/logo.png':dest=SRC/'logo.png'
    elif ref=='work/tails.json':dest=R/'02_code/continuation_20261215_t4_algorithms/dependencies/tails.json'
    elif name=='project_complete.md':dest=SRC/name
    elif name=='proof_complete_fa.md':dest=R/'01_proofs/continuation_20261212_t3_general/PROOF_t3_all_n_fa.md'
    elif name in ['audit_appendix_fa.md','literature_notes_fa.md','validation_notes_fa.md']:dest=R/'07_notes'/phase/name
    else:dest=R/'01_proofs'/phase/name
    assert dest.exists(),dest
    b=b.replace(ref,dest.as_posix())
assert'work/'not in b
write(SRC/'build_project.mjs',b)
write(SRC/'README.md','Run node build_project.mjs. ALA_REPORT_OUTPUT selects output; CODEX_NODE_MODULES selects marked/playwright dependencies. All inputs resolve to published research paths; HTML embeds fonts and logo. New proofs complete all cyclic cores and the explicit periodic quartic family; arbitrary regular cores remain unresolved for all small outer sizes.\n')
archive=BOOK/'archive/20261216_before_small_bases_update';canonical={}
for target,dated in [('پروژه.pdf','project_20261216_small_bases.pdf'),('پیوست_اثبات‌ها_و_گواه‌ها.pdf','appendix_20261216_small_bases.pdf')]:
    backup(BOOK/target,archive)
    try:cp(O/dated,BOOK/target);assert sha(O/dated)==sha(BOOK/target);canonical[target]='UPDATED_HASH_MATCH'
    except PermissionError:canonical[target]='LOCKED_USE_DATED_PDF'
latest=f'''# آخرین وضعیت: هسته‌های گردشی و ترمیمِ دوره‌ای، ۱۶ دسامبر ۲۰۲۶

**قضیهٔ کاملِ تازه:** تمام هسته‌های گردشیِ دوبخشی برای هر n>=1، هر 1<=t<=n، هر مجموعهٔ آفست و تمام m,k>0 سه‌کوردیال جمعی‌اند. برای آفست‌های متوالی، فرمولِ خام فقط سه حالتِ تکرار012 یا120 و یک تغییرِ ابتدای C دارد. برای آفست‌های دلخواه، جابه‌جایی دوری با حداکثر n گام پیدا می‌شود. این برهان خانوادهٔ فصل سوم را برای همهٔ اندازه‌ها کامل می‌کند.

فصل۱۷ یک خانوادهٔ صریحِ نامتناهیِ درجهٔ۴، متمم‌های آن با درجهٔn-4 و اجتماعِ مؤلفه‌های مشخص‌شده را نیز برای همهٔ اندازه‌های بیرونی حل می‌کند. انتخابِ متعادلِ قبلیِ B در همین خانواده تکمیل‌ناپذیر است، اما انتخابِ دوره‌ایِ تازه با سه ردیف فرمول جواب می‌دهد. این مانع فقط مربوط به انتخابِ ثابتِ B است و نمونهٔ منفیِ گراف نیست.

**حکمِ تمام هسته‌های منتظمِ دلخواه برای همهٔ اندازه‌های بیرونی هنوز کامل نشده است.** قضیهٔ قبلی برای هر هسته و هر درجه با m,k>=n*min(t,n-t)، درجه‌های بی‌قید1,2,3,n-3,n-2,n-1,n و گواه جامعِ n<=10 حفظ شدند. شش نوعِ پایهٔ کوچک برای همهٔ هسته‌ها همچنان هدفِ باقی‌مانده‌اند. اولین خانواده‌های عمومیِ باز n11,t4,5,6,7 هستند؛ نمونهٔ منفیِ علا ثابت نشده است.

پروژه:۱۷فصل،۴۵صفحه. پیوست:۸۲صفحه. شاهدهای گردشی و دوره‌ای مستقل با پیمایشِ تمام رأس‌ها و یال‌ها کنترل شدند. گزارش‌ها و حدودِ آزمایش در پوشهٔ05_validation ثبت است؛ برهانِ نامتناهی بر لم و استقرا تکیه دارد.

[پروژه](../06_reports/{PH}/project_20261216_small_bases.pdf) | [پیوست](../06_reports/{PH}/appendix_20261216_small_bases.pdf)

[برهان گردشی](../01_proofs/{PH}/PROOF_circulant_all_n_fa.md) | [ترمیمِ دوره‌ای](../01_proofs/{PH}/PROOF_periodic_repair_fa.md) | [کد و اجرا](../02_code/{PH}/README.md)

ورودی اصلی solve_core.py است؛ روش‌های تازه و قبلی را یکپارچه می‌کند. شکستِ تشخیصِ شماره‌گذاریِ گردشی یا نبودِ معیارِ کافی، NO نیست. نه گواهِ پایه، فقط همان هسته را برای همهٔ اندازه‌های بیرونی ثابت می‌کند. نسخه‌های قبلی محفوظ‌اند.
'''
for p in [ROOT/'README.md',R/'07_notes/LATEST_STATUS.md',BOOK/'LATEST.md']:backup(p,archive if p.parent==BOOK else R/'07_notes/status_archive/20261216_before_small_bases_update')
write(R/'07_notes/LATEST_STATUS.md',latest)
old=(ROOT/'README.md').read_text(encoding='utf-8-sig');history=old[old.index('## نتیجهٔ مرحلهٔ پیشین'):]if'## نتیجهٔ مرحلهٔ پیشین'in old else''
write(ROOT/'README.md','# پژوهشِ ۳ کوردیال جمعی گراف علا\n\n'+latest.replace('# آخرین وضعیت:','## آخرین وضعیت:').replace('(../','(research/')+'\n'+history)
write(BOOK/'LATEST.md',latest.replace('(../06_reports/'+PH+'/', '(').replace('(../01_proofs/', '('+(R/'01_proofs').as_posix()+'/').replace('(../02_code/', '('+(R/'02_code').as_posix()+'/'))
for folder,n in [('circulant/all_degrees','chapter_16_fa.md'),('t4/periodic_repair','chapter_17_fa.md')]:
    cp(W/n,BOOK/folder/n)
    write(BOOK/folder/'README.md',f'# {folder}\n\n[Project]({(BOOK/"project_20261216_small_bases.pdf").as_posix()}) | [Appendix]({(BOOK/"appendix_20261216_small_bases.pdf").as_posix()}) | [Code]({(code/"README.md").as_posix()})\n\nSee the exact scope in the chapter: the cyclic theorem covers all cyclic-offset cores; the quartic theorem covers its explicit constructed family and stated complements/unions. Neither claims every arbitrary regular core is solved.\n')
cp(W/'algorithm_registry.json',BOOK/'algorithms/algorithm_registry.json')
write(checks/'publication.json',json.dumps({'status':'PUBLISHED','canonical':canonical,'project_pages':45,'appendix_pages':82,'phase':PH},indent=2,ensure_ascii=False))
print(json.dumps({'status':'PUBLISHED','canonical':canonical},ensure_ascii=True))
