from pathlib import Path
import ast,json,hashlib,shutil,re
W=Path(__file__).resolve().parent;WS=W.parents[1];PH=W.name
ROOT=Path('C:/0Me/IUST/Graceful/Cordial/3-cordial-additive');R=ROOT/'research';BOOK=Path('C:/0Me/IUST/Graceful/Book/Mehrshad/3-cordial-additive');O=WS/'outputs/3-cordial-additive'
def cp(a,b):b.parent.mkdir(parents=True,exist_ok=True);shutil.copy2(a,b)
def write(p,s):p.parent.mkdir(parents=True,exist_ok=True);p.write_text(s,encoding='utf8')
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def backup(p,where):
    if p.exists()and not(where/p.name).exists():cp(p,where/p.name)
reports=['general_validation.json','field_validation.json','symmetric_family_validation.json','projective_validation.json']
for name in reports:assert json.loads((W/name).read_text())['status']=='PASS'
syntax=[]
for p in W.glob('*.py'):ast.parse(p.read_text(encoding='utf-8-sig'));syntax.append(p.name)
exclude={'prepare_report.py','qa_release.py','publish_release.py','final_checks.py'}
for p in W.glob('*.py'):
    if p.name not in exclude:cp(p,R/'02_code'/PH/p.name)
for name in ['small_fixed_tails.json','README.md']:cp(W/name,R/'02_code'/PH/name)
registry=json.loads((W/'algorithm_registry.json').read_text())
for row in registry:row['implementation_phase']=PH if row['proof'].startswith(PH+'/')else'continuation_20261215_t4_algorithms'
write(R/'02_code'/PH/'algorithm_registry.json',json.dumps(registry,indent=2))
for name in ['PROOF_orbit_blocks_fa.md','PROOF_general_profiles_fa.md','chapter_12_fa.md','chapter_13_fa.md','small_fixed_table_fa.md']:cp(W/name,R/'01_proofs'/PH/name)
for name in ['projective13_orbit_witness.json','symmetric_n11_samples.json']:cp(W/name,R/'03_certificates'/PH/name)
for name in ['projective13_orbit_input.json','general_samples.json']:cp(W/name,R/'04_graphs'/PH/name)
for row in json.loads((W/'symmetric_n11_samples.json').read_text()):write(R/'04_graphs'/PH/f"symmetric_n11_t{row['input']['t']}.json",json.dumps(row['input'],indent=2))
from general_profiles import construct
certs=[]
for inp in json.loads((W/'general_samples.json').read_text()):
    result=construct(inp['adjacency'],inp['B'],4,7);assert result['status']=='YES';certs.append({'input':inp,'output':result})
write(R/'03_certificates'/PH/'general_profile_witnesses.json',json.dumps(certs,indent=2))
for name in reports+['build_result.json']:cp(W/name,R/'05_validation'/PH/name)
cp(W/'qa/pdf_validation.json',R/'05_validation'/PH/'pdf_validation.json')
for name in ['literature_notes_fa.md','validation_notes_fa.md']:cp(W/name,R/'07_notes'/PH/name)
write(R/'07_notes'/PH/'context_brief_fa.md',f'''# خلاصهٔ روش‌های عمومی، ۱۵ دسامبر ۲۰۲۶

فصل۱۲ انتقال با خودریختی phi^3=id: زیرگراف ثابت یک شاهد ۳کوردیال دارد؛ هر مدار تازه 012، هر مدار یالی تازه سه رنگ یک‌بار، پس V/E هرکدام مضربی از U اضافه می‌گیرند. برای علا، phi فقط روی B,C و بیرونی‌ها ثابت. بخش‌های ثابت هم‌اندازه <=2، به خاطر درجه‌ها mod3، زیرهسته تهی/تطابق/کامل دارند؛ 54 پایه m,k=1..3 + لم افزودن012، تمام بیرونی‌ها را اثبات می‌کند. بدون ثابت n=3q، A_i=i mod3 و D_j=(m+j) mod3 با اندیس صفر. وجود phi برای هر هسته ادعا نشده است.

PG(2,3^a) برای هر a>=1: n=3^(2a)+3^a+1,t=3^a+1. T=(1 1 0;0 1 1;0 0 1)، روی خطوط inverse transpose، T^3=I در مشخصه3؛ یک نقطه و یک خط ثابتِ متلاقی. ثابتِ کل علا همان هسته تطابق1، قبلاً ثابت. نتیجه همهٔ این صفحه‌ها و تمامm,k، بدون label search. کد میدان استاندارد purePython، irreducible trial. کنترل a=1,2,3 تاn757. مثالPG13 که فرضprofile4 را نمی‌پذیرفت اینجا ساختاری حل شد؛ نه مثال منفی.

سه گروه مساوی از مؤلفه‌های t-reg باn=3q: B گروهi تمامi و C همانگروه با (i+j)mod3؛ شمارشB,C=qU وcore=tqU. گروه‌ها هم‌ریخت لازم نیستند. DP تقسیم اندازه‌ها O(r*q^2). متمم نیز با همان لیبل‌ها در حالتuniform middle/core حل می‌شود. برایphi با ثابت، متمم همانمدارها ولی جدولِ بخش ثابت تازه می‌خواهد.

خانوادهصریح n=3q+2,q>=2: F3reg با ثابت2ودرجهثابت0، +M0 ->degree4, +M1->degree5، همهphiدوریfreecolors؛ متمم‌ها n-4,n-5. همهm,k. برایn11 چهار درجه4,5,6,7 فقط در این خانواده، نه همههسته‌ها.

فصل13: t=3h+1 باP=hU+e_i,Q=(h+1)U-2e_i,H=#Q,g=q-h*s-H>=Hmod3؛ t=3h+2 باP=hU+2e_i,Q=(h+1)U-e_i,H=#P,g=q-H(s0),q-2h-1-H(s1),q-h-H(s2)>=Hmod3. اسکلت‌ها و بلوک‌ها درproof؛ Ccanonical وcoreconcentrated، outerpatch. برایt=3h فرضuniformneighborhood hU کافی، خودشn%3=0 را لازم می‌کند. همهفرض‌ها شرطی‌اند؛ رنگBcanonical بایددادهشود.

گامِ بی‌قیدِ باز: عامل‌بندی هال داریم ولی رنگ‌های مشترک و سهمuniformعامل‌های افزوده تضمین نشده. سازگاری، لم مفقود است؛ تجزیهبهتطابق بهتنهایی اثبات نیست. known unconditional degree classes unchanged:1,2,3,n-3,n-2,n-1,n؛ n<=10 finitecert unchanged. اولینخانواده‌های بدونفرضباز n11 t4..7، با وجود نمونه‌های ساختاری تازه. UNKNOWN نه NO.

پروژه۱۳فصل/۳۷صفحه، پیوست۶۵صفحه. newcode {PH}. عمومی22561profileinputs/225610outerwalks؛1771orbit،714component،66uniform؛1590symmetric؛30PG؛20439field triples؛98updated formula checks. مدار و بلـوک، برهان‌اند؛ شمارش‌ها راستی‌آزماییِ کد.
''')
for name in ['prepare_report.py','qa_release.py','publish_release.py']:cp(W/name,R/'07_notes'/PH/'authoring_history'/name)
write(R/'07_notes'/PH/'authoring_history/README.md',f'Historical workspace authoring helpers, requiring the original layout at {WS.as_posix()}. Supported independent report rebuild: research/06_reports/{PH}/source/build_project.mjs. Supported computational CLI: research/02_code/{PH}/construct_general.py.\n')
for name in ['project_20261215_general','appendix_20261215_general']:
    for root in [R/'06_reports'/PH,BOOK]:cp(O/(name+'.pdf'),root/(name+'.pdf'));cp(O/'source'/(name+'.html'),root/'source'/(name+'.html'))
SRC=R/'06_reports'/PH/'source';cp(W/'project_complete.md',SRC/'project_complete.md');cp(WS/'work/logo.png',SRC/'logo.png')
cp(W/'project_complete.md',BOOK/'source/project_complete_20261215_general.md')
build=(W/'build_project.mjs').read_text(encoding='utf8').replace("'outputs/3-cordial-additive'",repr(BOOK.as_posix()))
mapping={
 'work/logo.png':SRC/'logo.png','work/tails.json':R/'02_code/continuation_20261215_t4_algorithms/dependencies/tails.json',
 'work/continuation_20261215_general_degree/project_complete.md':SRC/'project_complete.md',
 'work/continuation_20261209/PROOF_universal_outer_fa.md':R/'01_proofs/continuation_20261209/PROOF_universal_outer_fa.md',
 'work/continuation_20261209/PROOF_n10_complete_fa.md':R/'01_proofs/continuation_20261209/PROOF_n10_complete_fa.md',
 'work/continuation_20261212_t3_general/proof_complete_fa.md':R/'01_proofs/continuation_20261212_t3_general/PROOF_t3_all_n_fa.md',
 'work/continuation_20261214_project/PROOF_n_minus_3_fa.md':R/'01_proofs/continuation_20261214_project/PROOF_n_minus_3_fa.md',
 'work/continuation_20261214_project/audit_appendix_fa.md':R/'07_notes/continuation_20261214_project/audit_appendix_fa.md'}
for phase,names in [
 ('continuation_20261215_t4_algorithms',['PROOF_t4_profiles_fa.md','ALGORITHMS_fa.md']),
 (PH,['PROOF_orbit_blocks_fa.md','PROOF_general_profiles_fa.md','small_fixed_table_fa.md'])]:
    for name in names:mapping[f'work/{phase}/{name}']=R/'01_proofs'/phase/name
for name in ['literature_notes_fa.md','validation_notes_fa.md']:mapping[f'work/{PH}/{name}']=R/'07_notes'/PH/name
for a,b in mapping.items():build=build.replace(a,b.as_posix())
build=build.replace(repr('work/'+PH+'/build_result.json'),"src+'/build_result_20261215_general.json'")
assert 'work/'not in build
write(SRC/'build_project.mjs',build)
write(SRC/'README.md','Run node build_project.mjs. ALA_REPORT_OUTPUT changes the output directory; CODEX_NODE_MODULES selects the marked/playwright runtime dependencies. Chrome path is configured in the script. Inputs are all published absolute research paths, independent of the original working directory. HTML embeds fonts/logo. Historical workspace helpers are in the dated notes/authoring_history folder.\n')
statuses={}
for canonical,dated in [('پروژه.pdf','project_20261215_general.pdf'),('پیوست_اثبات‌ها_و_گواه‌ها.pdf','appendix_20261215_general.pdf')]:
    backup(BOOK/canonical,BOOK/'archive/20261215_before_general_update')
    try:cp(O/dated,BOOK/canonical);assert sha(O/dated)==sha(BOOK/canonical);statuses[canonical]='UPDATED_HASH_MATCH'
    except PermissionError:statuses[canonical]='LOCKED_USE_DATED_PDF'
latest=f'''# آخرین وضعیت: روش‌های عمومی، ۱۵ دسامبر ۲۰۲۶

پروژهٔ ۱۳ فصلی و پیوست مستقل به‌روز شدند. فصل۱۲: انتقال اثبات با تقارنِ سه‌دوری، صفحه‌های تصویریِ PG(2,3^a)، سه گروهِ مؤلفه و خانواده‌های صریحِ درجات4,5,n-5,n-4 درn=3q+2. فصل۱۳: تعمیمِ فرمول محله‌ها به درجه‌های3h+1 و3h+2 و شرطِ محلهٔ یکنواخت برای3h.

روشِ مدار برای هر درجه در دامنهٔ فرضِ تقارن و شاهدِ بخش ثابت، برهانِ نامتناهی دارد. خانوادهٔ صفحه‌ها برای همهٔ a>=1 و همهٔm,k>0 ثابت شد، شامل درجات4,10,28,... . خانوادهٔ صریحn=3q+2 برای تمامq>=2 و اندازه‌های بیرونی ثابت است. شرط‌های محله همچنان باید بررسی شوند؛ وجودشان برای هر هسته ادعا نشده است.

**حکمِ بی‌قید همهٔ هسته‌های همهٔ tها هنوز ثابت نشده است.** درجه‌های بی‌قیدِ قبلی همان1,2,3,n-3,n-2,n-1,n هستند؛ گواهِ متناهی همهٔدرجه‌ها تاn<=10 حفظ شد. اولین خانواده‌های بدون فرضِ حل‌نشده n=11,t=4,5,6,7 هستند، هرچند از هر چهار درجه، خانوادهٔ ساختاریِ تازهٔ اثبات‌شده داریم. مثال منفیِ علا ثابت نشده است.

[پروژه](../06_reports/{PH}/project_20261215_general.pdf) | [پیوست](../06_reports/{PH}/appendix_20261215_general.pdf)

[تقارن و صفحه‌های تصویری](../01_proofs/{PH}/PROOF_orbit_blocks_fa.md) | [فرمول محله‌ها](../01_proofs/{PH}/PROOF_general_profiles_fa.md) | [کد و اجرا](../02_code/{PH}/README.md)

سازگاریِ رنگ‌ها در عامل‌بندی هنوز لمِ باز است. شکستِ یک فرض کافی یا UNKNOWN، جواب منفی نیست. اسناد قدیمی و نسخهٔ قبلیِ پروژه در بایگانی تاریخ‌دار محفوظ‌اند.
'''
for path in [ROOT/'README.md',R/'07_notes/LATEST_STATUS.md',BOOK/'LATEST.md']:backup(path,BOOK/'archive/20261215_before_general_update'if path.parent==BOOK else R/'07_notes/status_archive/20261215_before_general_update')
write(R/'07_notes/LATEST_STATUS.md',latest)
old=(ROOT/'README.md').read_text(encoding='utf-8-sig');history=old[old.index('## نتیجهٔ مرحلهٔ پیشین'):]if'## نتیجهٔ مرحلهٔ پیشین'in old else''
write(ROOT/'README.md','# پژوهشِ ۳ کوردیال جمعی گراف علا\n\n'+latest.replace('# آخرین وضعیت:','## آخرین وضعیت:').replace('(../','(research/')+'\n'+history)
book_latest=latest.replace('(../06_reports/'+PH+'/', '(').replace('(../01_proofs/', '('+(R/'01_proofs').as_posix()+'/').replace('(../02_code/', '('+(R/'02_code').as_posix()+'/')
write(BOOK/'LATEST.md',book_latest)
for folder,name in [('symmetry','chapter_12_fa.md'),('profiles','chapter_13_fa.md')]:cp(W/name,BOOK/'general_degree'/folder/name)
for folder in ['symmetry','profiles','projective_planes']:
    write(BOOK/'general_degree'/folder/'README.md',f'''# {folder}

[Current project](../../project_20261215_general.pdf) | [Technical appendix](../../appendix_20261215_general.pdf)

[Proof and scope]({(R/'01_proofs'/PH/('PROOF_general_profiles_fa.md'if folder=='profiles'else'PROOF_orbit_blocks_fa.md')).as_posix()}) | [Code and reproduction]({(R/'02_code'/PH/'README.md').as_posix()})

These are structural infinite families or explicit sufficient premises. A universal theorem for every regular core has not been proved. All positive outputs are verified independently.
''')
cp(R/'02_code'/PH/'algorithm_registry.json',BOOK/'algorithms/algorithm_registry.json')
write(R/'05_validation'/PH/'syntax_validation.json',json.dumps({'status':'PASS','files':syntax},indent=2))
print(json.dumps({'status':'PUBLISHED','canonical':statuses},ensure_ascii=True))
