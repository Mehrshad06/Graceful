from pathlib import Path
import json
W=Path(__file__).resolve().parent;WS=W.parents[1];PREV=WS/'work/continuation_20261215_general_degree'
main=(PREV/'project_complete.md').read_text(encoding='utf8')
extra=(W/'chapter_14_fa.md').read_text(encoding='utf8')+'\n<!-- PAGE -->\n'+(W/'chapter_15_fa.md').read_text(encoding='utf8')
main=main.replace('<!-- PAGE -->\n## راهنمای نسخهٔ حاضر','<!-- PAGE -->\n'+extra+'\n<!-- PAGE -->\n## راهنمای نسخهٔ حاضر')
main=main.replace('دو فصلِ روش‌های عمومیِ تقارن و بلوک‌های درجه را در بر دارد.','روش‌های عمومیِ تقارن و بلوک‌های درجه، قضیهٔ هستهٔ دلخواه با اندازهٔ بیرونیِ کافی و گواه‌های نه‌پایه‌ای را در بر دارد.')
main=main.replace('مرحلهٔ ساخت‌های عمومی continuation_20261215_general_degree است؛','مرحلهٔ قضیهٔ بدون فرض ساختاری continuation_20261216_unrestricted_outer است؛ مرحلهٔ ساخت‌های عمومی continuation_20261215_general_degree است؛')
main=main.replace('| درجه‌های دیگر |','| هر $t$ با $m,k\\ge n\\min(t,n-t)$ | تمام هسته‌ها | فصل چهاردهم |\n| درجه‌های دیگر |')
main=main.replace('نخستین مجموعهٔ باقی‌مانده از نظر این طبقه‌بندی،','برای حکمِ همهٔ اندازه‌های بیرونی، نخستین مجموعهٔ باقی‌مانده از نظر این طبقه‌بندی،')
(W/'project_complete.md').write_text(main,encoding='utf8')
build=(PREV/'build_project.mjs').read_text(encoding='utf8')
build=build.replace('v26-1214-906-0_26.1214.906.0','v26-1215-108-0_26.1215.108.0')
build=build.replace("read('work/continuation_20261215_general_degree/project_complete.md')","read('work/continuation_20261216_unrestricted_outer/project_complete.md')")
build=build.replace("'فصل سیزدهم: فرمول بلوکیِ درجه‌های باقی‌مانده'","'فصل سیزدهم: فرمول بلوکیِ درجه‌های باقی‌مانده','فصل چهاردهم: هر هسته و هر درجه با بیرونیِ کافی','فصل پانزدهم: گواهِ نه پایه و هدفِ باقی‌مانده'")
build=build.replace('ویرایش روش‌های عمومی، ۱۵ دسامبر ۲۰۲۶','ویرایشِ قضیهٔ هستهٔ دلخواه، ۱۶ دسامبر ۲۰۲۶')
build=build.replace('const browser=await',"appendDoc('پیوست س: قضیهٔ عمومی برای هستهٔ دلخواه',read('work/continuation_20261216_unrestricted_outer/PROOF_unrestricted_outer_fa.md'));\nappendDoc('پیوست ش: نه پایه و تصمیم‌گیریِ کامل',read('work/continuation_20261216_unrestricted_outer/PROOF_nine_bases_fa.md'));\nappendDoc('پیوست ص: گزارش کنترلِ مرحلهٔ تازه',read('work/continuation_20261216_unrestricted_outer/validation_notes_fa.md'));\nconst browser=await")
build=build.replace("['project_20261215_general',main],['appendix_20261215_general',app]","['project_20261216',main],['appendix_20261216',app]")
build=build.replace('work/continuation_20261215_general_degree/build_result.json','work/continuation_20261216_unrestricted_outer/build_result.json')
(W/'build_project.mjs').write_text(build,encoding='utf8')
qa=(PREV/'qa_release.py').read_text(encoding='utf8').replace('project_20261215_general.pdf','project_20261216.pdf').replace('appendix_20261215_general.pdf','appendix_20261216.pdf')
(W/'qa_release.py').write_text(qa,encoding='utf8')
registry=json.loads((PREV/'algorithm_registry.json').read_text())
for row in registry:row.setdefault('implementation_phase','continuation_20261215_general_degree'if row['proof'].startswith('continuation_20261215_general_degree/')else'continuation_20261215_t4_algorithms')
registry.extend([
 {'id':'ALL_CORES_LARGE_OUTER','degree':'1..n','scope':'ALL_CORES_ALL_DEGREES_WITH_OUTER_SIZE_BOUND','implementation':'universal_outer.py / construct_any.py','implementation_phase':W.name,'proof':W.name+'/PROOF_unrestricted_outer_fa.md'},
 {'id':'NINE_BASE_RECOGNITION','degree':'1..n','scope':'COMPLETE_DECISION_FOR_ONE_CORE_ALL_OUTER_SIZES_WITH_UNLIMITED_ENUMERATION','implementation':'certify_all_outer.py / verify_all_outer.py','implementation_phase':W.name,'proof':W.name+'/PROOF_nine_bases_fa.md'}])
(W/'algorithm_registry.json').write_text(json.dumps(registry,indent=2))
