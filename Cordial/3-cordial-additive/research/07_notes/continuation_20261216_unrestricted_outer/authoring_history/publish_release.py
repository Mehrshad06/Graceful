from pathlib import Path
import ast,json,hashlib,shutil,re
W=Path(__file__).resolve().parent;WS=W.parents[1];PH=W.name;ROOT=Path('C:/0Me/IUST/Graceful/Cordial/3-cordial-additive');R=ROOT/'research';BOOK=Path('C:/0Me/IUST/Graceful/Book/Mehrshad/3-cordial-additive');O=WS/'outputs/3-cordial-additive'
def cp(a,b):b.parent.mkdir(parents=True,exist_ok=True);shutil.copy2(a,b)
def write(p,s):p.parent.mkdir(parents=True,exist_ok=True);p.write_text(s,encoding='utf8')
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def backup(p,folder):
    if p.exists()and not(folder/p.name).exists():cp(p,folder/p.name)
for name in ['universal_validation.json','all_outer_validation.json']:assert json.loads((W/name).read_text())['status']=='PASS'
syntax=[]
for f in W.glob('*.py'):ast.parse(f.read_text(encoding='utf-8-sig'));syntax.append(f.name)
for f in W.glob('*.py'):
    if f.name not in ['prepare_report.py','qa_release.py','publish_release.py','final_checks.py']:cp(f,R/'02_code'/PH/f.name)
for name in ['core_bridge.cpp','core_bridge.exe','README.md','algorithm_registry.json']:cp(W/name,R/'02_code'/PH/name)
for name in ['PROOF_unrestricted_outer_fa.md','PROOF_nine_bases_fa.md','chapter_14_fa.md','chapter_15_fa.md']:cp(W/name,R/'01_proofs'/PH/name)
for name in ['unrestricted_n11_witnesses.json','worked_example.json','all_outer_n11_certificates.json','all_outer_certificates.json']:cp(W/name,R/'03_certificates'/PH/name)
for row in json.loads((W/'unrestricted_n11_witnesses.json').read_text()):write(R/'04_graphs'/PH/f"n11_t{len(row['input']['adjacency'][0])}.json",json.dumps(row['input'],indent=2))
for name in ['universal_validation.json','all_outer_validation.json','build_result.json']:cp(W/name,R/'05_validation'/PH/name)
cp(W/'qa/pdf_validation.json',R/'05_validation'/PH/'pdf_validation.json');cp(W/'validation_notes_fa.md',R/'07_notes'/PH/'validation_notes_fa.md')
write(R/'07_notes'/PH/'context_brief_fa.md',f'''# خلاصهٔ ادامه، ۱۶ دسامبر ۲۰۲۶

نتیجهٔ جدید بدون فرض ساختاری روی هسته: برای هر G سادهٔ دوبخشی t-reg و هر 1<=t<=n، با d=min(t,n-t)، اگر m,k>=n*d و مثبت باشند، Ala سه‌کوردیال جمعی است. برای d<=3 از برهان‌های بی‌قید قبلی؛ برای d>=4 داریم x=n*d>=32 و ساخت تازه با L=max(ceil(2x/3)+10,ceil(x/3)+13)<=x. حکمِ تمام اندازه‌های بیرونی هنوز کامل نیست.

ساختِ n>=6،0<t<n: n=3p+epsilon با epsilon=-1,0,1؛ gamma=(p+epsilon,p,p) و beta=gamma+(-2,1,1). مجموع عددی رنگ‌های هر بخش mod3 صفر است. روی G یا متممِ درجهٔ d با حداکثر دو تعویض B، وزن‌های w=A^T B mod3 را غیرثابت می‌کنیم. دو وزن برابر a و یک وزن متفاوت b را برای سه C کنار می‌گذاریم، بقیه را با gamma-U رنگ می‌کنیم، فقط 012/120/201 امتحان می‌شوند. kappa mod3=uU+t*epsilon*e0 و چرخش، u را با ضریب b-a ناصفر عوض می‌کند. V=c(m+2n+k),E=c(n(m+k+t)),S=V-beta-gamma. alpha_i=[p(m+k)+epsilon*S_i+m+kappa_i-E_i]/3,delta=S-alpha. یکی از سه چرخش همهٔ کسرها را صحیح می‌کند. کران‌ها نامنفی بودن را تضمین می‌کنند. A,D از قطعات رنگی با تعداد alpha,delta ساخته می‌شوند؛ شمارش یالی دقیقاً E. متممِ کامل با beta*gamma کنترل می‌شود، نیاز به هم‌ریختی یا محلهٔ خاص نیست.

نه پایهٔ m,k=1,2,3 برای یک G دقیقاً معادلِ جواب برای همهٔ m,k>0 است (افزودن012). برای قضیهٔ جهانیِ همهٔ هسته‌ها، با ترانهاده و وارون کردن ترتیب لایه‌ها فقط شش جفت unordered کافی‌اند؛ برای یک G ثابت، گواه همچنان نه پایه می‌خواهد. certify_all_outer با unlimited یک الگوریتم کاملِ متناهیِ تصمیم برای همین خاصیت است؛ اثباتِ مثبت بودنِ همهٔ Gها نیست. نبودِ معیار کافی NO نیست؛ فقط exhaustive full exact می‌تواند COUNTEREXAMPLE بدهد.

آزمون‌ها: همهٔ 4477 هستهٔ برچسب‌دار سادهٔ منظم تاn5 درنه پایه؛618 ورودیِ switchشده تاn121؛43767 پیمایش در validation_universal؛162 ترکیبِ باقی‌مانده و جهتِ هسته/متمم. 94 ورودی، گواهِ نه پایه گرفتند و1128 base/lift walks PASS. همهٔ94 گواه در03_certificates ذخیره شد. نمونه n11t4m=k44: beta1,5,5;gamma3,4,4;alpha14,15,15;delta18,13,13;V36,37,37;E338,337,337. شرط قدیمی m+k+t divisible3 لازم نیست.

پروژه ۱۵ فصل/۴۱ صفحه و پیوست۷۳ صفحه. فصل۱۴ قضیهٔ بیرونی کافی، فصل۱۵ گواه نه پایه و شش نوعِ باقی‌مانده. درجه‌های بی‌قید برای همهٔ m,k همان1,2,3,n-3,n-2,n-1,n و n<=10 finitecert حفظ شد. generic n11 t4,5,6,7 هنوز برای پایه‌های کوچکِ تمام هسته‌ها بازند، با وجود گواه‌های مثبتِ نمونه. نمونهٔ منفی علا نداریم. کد اصلی {PH}/construct_any.py؛ وضعیت پارامتر parameter_status.py؛ برهان اصلی PROOF_unrestricted_outer_fa.md.
''')
for name in ['prepare_report.py','qa_release.py','publish_release.py']:cp(W/name,R/'07_notes'/PH/'authoring_history'/name)
write(R/'07_notes'/PH/'authoring_history/README.md',f'Historical helpers require the original workspace layout at {WS.as_posix()}. The independent published renderer is research/06_reports/{PH}/source/build_project.mjs. Computational code is research/02_code/{PH}.\n')
for name in ['project_20261216','appendix_20261216']:
    for base in [R/'06_reports'/PH,BOOK]:cp(O/(name+'.pdf'),base/(name+'.pdf'));cp(O/'source'/(name+'.html'),base/'source'/(name+'.html'))
SRC=R/'06_reports'/PH/'source';cp(W/'project_complete.md',SRC/'project_complete.md');cp(WS/'work/logo.png',SRC/'logo.png');cp(W/'project_complete.md',BOOK/'source/project_complete_20261216.md')
build=(W/'build_project.mjs').read_text(encoding='utf8').replace("'outputs/3-cordial-additive'",repr(BOOK.as_posix()))
build=build.replace(repr('work/'+PH+'/build_result.json'),"src+'/build_result_20261216.json'")
for ref in set(re.findall(r"'(work/[^']+)'",build)):
    path=Path(ref);phase=path.parent.name;name=path.name
    if ref=='work/logo.png':dest=SRC/'logo.png'
    elif ref=='work/tails.json':dest=R/'02_code/continuation_20261215_t4_algorithms/dependencies/tails.json'
    elif name=='project_complete.md':dest=SRC/name
    elif name=='proof_complete_fa.md':dest=R/'01_proofs/continuation_20261212_t3_general/PROOF_t3_all_n_fa.md'
    elif name in ['audit_appendix_fa.md','literature_notes_fa.md','validation_notes_fa.md']:dest=R/'07_notes'/phase/name
    else:dest=R/'01_proofs'/phase/name
    assert dest.exists(),dest
    build=build.replace(ref,dest.as_posix())
assert'work/'not in build
write(SRC/'build_project.mjs',build)
write(SRC/'README.md','Run node build_project.mjs. ALA_REPORT_OUTPUT selects output; CODEX_NODE_MODULES selects marked/playwright dependencies after a runtime update. All report inputs resolve to published research paths; HTML embeds fonts and logo. Historical workspace helpers are in the dated notes/authoring_history folder.\n')
canonical={}
for target,dated in [('پروژه.pdf','project_20261216.pdf'),('پیوست_اثبات‌ها_و_گواه‌ها.pdf','appendix_20261216.pdf')]:
    backup(BOOK/target,BOOK/'archive/20261216_before_update')
    try:cp(O/dated,BOOK/target);assert sha(O/dated)==sha(BOOK/target);canonical[target]='UPDATED_HASH_MATCH'
    except PermissionError:canonical[target]='LOCKED_USE_DATED_PDF'
latest=f'''# آخرین وضعیت: ۱۶ دسامبر ۲۰۲۶

پروژهٔ ۱۵ فصلی و پیوست مستقل ثبت شدند. **قضیهٔ تازه برای هر هسته و هر درجه:** اگر d=min(t,n-t) و m,k>=n*d باشند (با مثبت بودن m,k)، علا سه‌کوردیال جمعی است. فرض تقارن یا نوع محله لازم نیست و شرط قدیمیِ بخش‌پذیریِ m+k+t حذف شده است. کرانِ دقیق‌ترِ L نیز در فصل۱۴ و برهان ثبت است.

برای تمام اندازه‌های بیرونیِ یک هسته، نه پایه کافی و لازم‌اند. ۹۴ ورودیِ نمونه گواهِ کاملِ نه پایه گرفتند و همهٔ گواه‌ها ذخیره شدند؛ هر گواه همهٔ اندازه‌های بیرونیِ همان هسته را اثبات می‌کند. این، اثباتِ تمام هسته‌های آن درجه نیست. برای قضیهٔ جهانی، هدفِ باقی‌مانده به شش نوعِ کوچک با اندازه‌های بیرونی۱تا۳ کاهش می‌یابد.

**حلِ بی‌قید تمام tها و تمام m,k>0 هنوز کامل نشده است.** درجه‌های بی‌قید قبلی1,2,3,n-3,n-2,n-1,n و گواه جامعِ n<=10 حفظ شدند. اولین خانواده‌های عمومیِ باز برای پایه‌های کوچک n=11,t=4,5,6,7 هستند. مثال منفیِ علا ثابت نشده است.

[پروژه](../06_reports/{PH}/project_20261216.pdf) | [پیوست](../06_reports/{PH}/appendix_20261216.pdf)

[برهانِ هستهٔ دلخواه](../01_proofs/{PH}/PROOF_unrestricted_outer_fa.md) | [نه پایه و تصمیم کامل](../01_proofs/{PH}/PROOF_nine_bases_fa.md) | [کد و اجرا](../02_code/{PH}/README.md)

parameter_status.py وضعیتِ عمومیِ n,t,m,k را نشان می‌دهد. construct_any.py برای ورودی دلخواه، روش‌ها را جمع می‌کند؛ certify_all_outer.py با --unlimited تصمیم‌گیریِ کاملِ متناهی برای یک هسته است. UNKNOWN و شکستِ معیار کافی، NO نیستند. نسخه‌های قبلی در بایگانی محفوظ‌اند.
'''
for p in [ROOT/'README.md',R/'07_notes/LATEST_STATUS.md',BOOK/'LATEST.md']:backup(p,BOOK/'archive/20261216_before_update'if p.parent==BOOK else R/'07_notes/status_archive/20261216_before_update')
write(R/'07_notes/LATEST_STATUS.md',latest)
old=(ROOT/'README.md').read_text(encoding='utf-8-sig');history=old[old.index('## نتیجهٔ مرحلهٔ پیشین'):]if'## نتیجهٔ مرحلهٔ پیشین'in old else''
write(ROOT/'README.md','# پژوهشِ ۳ کوردیال جمعی گراف علا\n\n'+latest.replace('# آخرین وضعیت:','## آخرین وضعیت:').replace('(../','(research/')+'\n'+history)
write(BOOK/'LATEST.md',latest.replace('(../06_reports/'+PH+'/', '(').replace('(../01_proofs/', '('+(R/'01_proofs').as_posix()+'/').replace('(../02_code/', '('+(R/'02_code').as_posix()+'/'))
for folder,name in [('unrestricted_outer','chapter_14_fa.md'),('core_certificates','chapter_15_fa.md')]:
    cp(W/name,BOOK/folder/name)
    write(BOOK/folder/'README.md',f'''# {folder}

[Current project](../project_20261216.pdf) | [Technical appendix](../appendix_20261216.pdf)

[Proof and code]({(R/'02_code'/PH/'README.md').as_posix()}) | [All 94 finite-core all-outer certificates]({(R/'03_certificates'/PH/'all_outer_certificates.json').as_posix()})

The all-core theorem has the explicit outer-size condition. An individual nine-base certificate proves all outer sizes for its own core. Universal positivity for every small outer base and every core has not been established.
''')
cp(W/'algorithm_registry.json',BOOK/'algorithms/algorithm_registry.json')
write(R/'05_validation'/PH/'syntax_validation.json',json.dumps({'status':'PASS','files':syntax},indent=2))
print(json.dumps({'status':'PUBLISHED','canonical':canonical},ensure_ascii=True))
