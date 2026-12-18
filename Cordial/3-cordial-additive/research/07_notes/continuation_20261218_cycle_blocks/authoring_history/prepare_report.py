from pathlib import Path
import json
W=Path(__file__).resolve().parent;P=W.parent/'continuation_20261216_twisted_blocks'
s=(P/'project_complete.md').read_text(encoding='utf8')
s=s.replace('<!-- PAGE -->\n## راهنمای نسخهٔ حاضر','<!-- PAGE -->\n'+(W/'chapter_19_fa.md').read_text(encoding='utf8')+'\n<!-- PAGE -->\n## راهنمای نسخهٔ حاضر')
s=s.replace('مرحلهٔ فعال continuation_20261216_twisted_blocks است؛','مرحلهٔ فعال continuation_20261218_cycle_blocks است؛ معیارِ دورهای سازگار در فصل نوزدهم اضافه شد. مرحلهٔ قبلی continuation_20261216_twisted_blocks است؛')
s=s.replace('| درجه‌های دیگر |','| هر درجه با شرطِ بلوکی و دورهای سازگار | تمام $m,k>0$ | فصل نوزدهم |\n| درجه‌های دیگر |')
(W/'project_complete.md').write_text(s,encoding='utf8')
b=(P/'build_project.mjs').read_text(encoding='utf8')
b=b.replace("read('work/continuation_20261216_twisted_blocks/project_complete.md')","read('work/continuation_20261218_cycle_blocks/project_complete.md')")
b=b.replace("'فصل هجدهم: سه‌تایی‌ها بدونِ فرضِ تقارن'","'فصل هجدهم: سه‌تایی‌ها بدونِ فرضِ تقارن','فصل نوزدهم: بستنِ دورها با یک تعویض'")
b=b.replace('ویرایشِ بلوک‌های سه‌تاییِ نامتقارن، ۱۸ دسامبر ۲۰۲۶','ویرایشِ دورهای سازگارِ بلوکی، ۱۸ دسامبر ۲۰۲۶')
b=b.replace('const browser=await',"appendDoc('پیوست ف: دورهای سازگار و مرزِ روشِ فازها',read('work/continuation_20261218_cycle_blocks/PROOF_cycle_blocks_fa.md'));\nappendDoc('پیوست ق: گزارش کنترلِ دورهای سازگار',read('work/continuation_20261218_cycle_blocks/validation_notes_fa.md'));\nconst browser=await")
b=b.replace("['project_20261218_twisted_blocks',main],['appendix_20261218_twisted_blocks',app]","['project_20261218_cycle_blocks',main],['appendix_20261218_cycle_blocks',app]")
b=b.replace('work/continuation_20261216_twisted_blocks/build_result.json','work/continuation_20261218_cycle_blocks/build_result.json')
b=b.replace('<section class="sheet">${md(part)', '<section class="sheet${part.includes("نقشهٔ نتیجه‌ها")?" resultmap":""}">${md(part)')
b=b.replace('.toc p{margin-bottom:2mm;font-size:10.7pt;line-height:1.7}', '.toc p{margin-bottom:2mm;font-size:10.7pt;line-height:1.7}.resultmap{font-size:10.7pt;line-height:1.8}.resultmap table{font-size:9.5pt}')
(W/'build_project.mjs').write_text(b,encoding='utf8')
q=(P/'qa_release.py').read_text(encoding='utf8').replace('project_20261218_twisted_blocks.pdf','project_20261218_cycle_blocks.pdf').replace('appendix_20261218_twisted_blocks.pdf','appendix_20261218_cycle_blocks.pdf')
(W/'qa_release.py').write_text(q,encoding='utf8')
r=json.loads((P/'algorithm_registry.json').read_text())
r.extend([{'id':'CACTUS_CYCLE_TRIPLET_BLOCKS','degree':'1..n','scope':'ALL_POSITIVE_OUTER_SIZES_UNDER_TRIPLET_BLOCK_AND_CACTUS_UNIFORM_SIGN_CYCLES_LENGTH_0_MOD_6_TOTAL_WEIGHT_0_MOD_3','implementation':'cycle_blocks.py / construct_with_cycles.py','implementation_phase':W.name,'proof':W.name+'/PROOF_cycle_blocks_fa.md'},
 {'id':'CYCLE_BLOCK_FAMILIES','degree':'4,5,n-5,n-4; t at n=3t','scope':'EXPLICIT_CYCLE_BLOCK_FAMILIES_ALL_PARAMETERS_ALL_POSITIVE_OUTER_SIZES','implementation':'make_cycle_examples.py:examples / degree_family','implementation_phase':W.name,'proof':W.name+'/PROOF_cycle_blocks_fa.md'}])
(W/'algorithm_registry.json').write_text(json.dumps(r,indent=2))
