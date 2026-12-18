from pathlib import Path
import json
W=Path(__file__).resolve().parent;P=W.parent/'continuation_20261218_cycle_blocks'
s=(P/'project_complete.md').read_text(encoding='utf8')
s=s.replace('<!-- PAGE -->\n## راهنمای نسخهٔ حاضر','<!-- PAGE -->\n'+(W/'chapter_20_fa.md').read_text(encoding='utf8')+'\n<!-- PAGE -->\n## راهنمای نسخهٔ حاضر')
s=s.replace('مرحلهٔ فعال continuation_20261218_cycle_blocks است؛','مرحلهٔ فعال continuation_cycle_lengths است؛ محدودیتِ طولِ دورهای هم‌علامت در فصل بیستم حذف شد. مرحلهٔ قبلی continuation_20261218_cycle_blocks است؛')
s=s.replace('| هر درجه با شرطِ بلوکی و دورهای سازگار | تمام $m,k>0$ | فصل نوزدهم |','| هر درجه با شرطِ بلوکی و کاکتوسِ هم‌علامت | تمام $m,k>0$؛ طولِ زوجِ دلخواه | فصل نوزدهم و بیستم |')
(W/'project_complete.md').write_text(s,encoding='utf8')
b=(P/'build_project.mjs').read_text(encoding='utf8')
b=b.replace("read('work/continuation_20261218_cycle_blocks/project_complete.md')","read('work/continuation_cycle_lengths/project_complete.md')")
b=b.replace("'فصل نوزدهم: بستنِ دورها با یک تعویض'","'فصل نوزدهم: بستنِ دورها با یک تعویض','فصل بیستم: دورهای هم‌علامت با هر طول'")
b=b.replace('ویرایشِ دورهای سازگارِ بلوکی، ۱۸ دسامبر ۲۰۲۶','ویرایشِ دورهای هم‌علامت با طولِ دلخواه')
b=b.replace('const browser=await',"appendDoc('پیوست ک: دورهای هم‌علامت با طولِ دلخواه و جهتِ رشته‌ها',read('work/continuation_cycle_lengths/PROOF_arbitrary_lengths_fa.md'));\nappendDoc('پیوست گ: کنترلِ تمام طول‌های زوج و جهت‌ها',read('work/continuation_cycle_lengths/validation_notes_fa.md'));\nconst browser=await")
b=b.replace("['project_20261218_cycle_blocks',main],['appendix_20261218_cycle_blocks',app]","['project_cycle_lengths',main],['appendix_cycle_lengths',app]")
b=b.replace('work/continuation_20261218_cycle_blocks/build_result.json','work/continuation_cycle_lengths/build_result.json')
(W/'build_project.mjs').write_text(b,encoding='utf8')
q=(P/'qa_release.py').read_text(encoding='utf8').replace('project_20261218_cycle_blocks.pdf','project_cycle_lengths.pdf').replace('appendix_20261218_cycle_blocks.pdf','appendix_cycle_lengths.pdf')
(W/'qa_release.py').write_text(q,encoding='utf8')
r=json.loads((P/'algorithm_registry.json').read_text());r.extend([
 {'id':'ARBITRARY_LENGTH_UNIFORM_SIGN_CACTUS','degree':'1..n','scope':'ALL_POSITIVE_OUTER_SIZES_UNDER_TRIPLET_BLOCK_CACTUS_UNIFORM_SIGN_CYCLES_AND_TOTAL_WEIGHT_0_MOD_3_NO_CYCLE_LENGTH_RESTRICTION','implementation':'arbitrary_cycles.py / construct_extended.py','implementation_phase':W.name,'proof':W.name+'/PROOF_arbitrary_lengths_fa.md'},
 {'id':'COMPLETE_INTERNAL_ORIENTATION_RECOGNITION','degree':'1..n','scope':'COMPLETE_RECOGNITION_OF_THE_SUFFICIENT_CRITERION_FOR_FIXED_TRIPLE_SETS_ALL_INTERNAL_ORDERS_WITH_UNLIMITED_ORIENTATIONS_NOT_A_GENERAL_EXISTENCE_THEOREM','implementation':'orientations.py','implementation_phase':W.name,'proof':W.name+'/PROOF_arbitrary_lengths_fa.md'}])
(W/'algorithm_registry.json').write_text(json.dumps(r,indent=2))
