from pathlib import Path
import json
W=Path(__file__).resolve().parent;P=W.parent/'continuation_20261216_unrestricted_outer'
main=(P/'project_complete.md').read_text(encoding='utf8')
extra='\n<!-- PAGE -->\n'.join((W/f'chapter_{i}_fa.md').read_text(encoding='utf8')for i in [16,17])
main=main.replace('<!-- PAGE -->\n## راهنمای نسخهٔ حاضر','<!-- PAGE -->\n'+extra+'\n<!-- PAGE -->\n## راهنمای نسخهٔ حاضر')
main=main.replace('حکمِ عمومیِ همهٔ درجه‌ها هنوز باز است.','دو فصل تازه، تمام درجه‌های هسته‌های گردشی و یک خانوادهٔ نامتناهیِ درجهٔ چهار را برای همهٔ اندازه‌های بیرونی کامل می‌کنند. حکمِ عمومیِ تمام هسته‌ها هنوز باز است.')
main=main.replace('وضعیت فعال در LATEST_STATUS.md است؛','مرحلهٔ فعال continuation_20261216_small_bases است. وضعیت فعال در LATEST_STATUS.md است؛')
main=main.replace('| درجه‌های دیگر |','| هر درجه با هستهٔ گردشی | همهٔ اندازه‌ها و تمام $m,k>0$ | فصل شانزدهم |\n| درجه‌های دیگر |')
(W/'project_complete.md').write_text(main,encoding='utf8')
b=(P/'build_project.mjs').read_text(encoding='utf8')
b=b.replace("read('work/continuation_20261216_unrestricted_outer/project_complete.md')","read('work/continuation_20261216_small_bases/project_complete.md')")
b=b.replace("'فصل پانزدهم: گواهِ نه پایه و هدفِ باقی‌مانده'","'فصل پانزدهم: گواهِ نه پایه و هدفِ باقی‌مانده','فصل شانزدهم: تمام درجه‌ها برای هسته‌های گردشی','فصل هفدهم: ترمیمِ دوره‌ایِ یک خانوادهٔ درجهٔ چهار'")
b=b.replace('ویرایشِ قضیهٔ هستهٔ دلخواه، ۱۶ دسامبر ۲۰۲۶','ویرایشِ هسته‌های گردشی و ترمیمِ دوره‌ای، ۱۶ دسامبر ۲۰۲۶')
b=b.replace('const browser=await',"appendDoc('پیوست ض: تمام اندازه‌ها و درجه‌های هستهٔ گردشی',read('work/continuation_20261216_small_bases/PROOF_circulant_all_n_fa.md'));\nappendDoc('پیوست ط: مانعِ انتخاب ثابت و ترمیمِ دوره‌ای',read('work/continuation_20261216_small_bases/PROOF_periodic_repair_fa.md'));\nappendDoc('پیوست ظ: کنترلِ اثبات‌های تازه',read('work/continuation_20261216_small_bases/validation_notes_fa.md'));\nconst browser=await")
b=b.replace("['project_20261216',main],['appendix_20261216',app]","['project_20261216_small_bases',main],['appendix_20261216_small_bases',app]")
b=b.replace('work/continuation_20261216_unrestricted_outer/build_result.json','work/continuation_20261216_small_bases/build_result.json')
(W/'build_project.mjs').write_text(b,encoding='utf8')
q=(P/'qa_release.py').read_text(encoding='utf8').replace('project_20261216.pdf','project_20261216_small_bases.pdf').replace('appendix_20261216.pdf','appendix_20261216_small_bases.pdf')
(W/'qa_release.py').write_text(q,encoding='utf8')
r=json.loads((P/'algorithm_registry.json').read_text())
for id,impl,proof,scope in [
 ('CIRCULANT_ALL_N','circulant_all_degrees.py / solve_core.py','PROOF_circulant_all_n_fa.md','ALL_CYCLIC_OFFSET_CORES_ALL_N_T_POSITIVE_M_K'),
 ('QUARTIC_PERIODIC','quartic_family.py / solve_core.py','PROOF_periodic_repair_fa.md','EXPLICIT_QUARTIC_FAMILY_AND_COMPLEMENTS_ALL_Q_GE_2_POSITIVE_M_K'),
 ('QUARTIC_COMPOSE','quartic_family.py:compose','PROOF_periodic_repair_fa.md','DISJOINT_UNIONS_OF_THE_EXPLICIT_QUARTIC_FAMILY_ALL_POSITIVE_M_K')]:
 r.append(dict(id=id,degree='1..n'if id.startswith('CIRCULANT')else'4 or n-4'if id=='QUARTIC_PERIODIC'else'4',scope=scope,implementation=impl,implementation_phase=W.name,proof=W.name+'/'+proof))
(W/'algorithm_registry.json').write_text(json.dumps(r,indent=2))
