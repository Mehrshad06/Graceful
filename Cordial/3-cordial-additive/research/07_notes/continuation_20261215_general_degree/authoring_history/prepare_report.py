from pathlib import Path
import json
W=Path(__file__).resolve().parent;WS=W.parents[1];PREV=WS/'work/continuation_20261215_t4_algorithms'
old=(PREV/'project_complete.md').read_text(encoding='utf8')
addition=(W/'chapter_12_fa.md').read_text(encoding='utf8')+'\n<!-- PAGE -->\n'+(W/'chapter_13_fa.md').read_text(encoding='utf8')
old=old.replace('<!-- PAGE -->\n## راهنمای نسخهٔ حاضر','<!-- PAGE -->\n'+addition+'\n<!-- PAGE -->\n## راهنمای نسخهٔ حاضر')
old=old.replace('ساختِ شرط‌دارِ درجهٔ چهار و فصلِ الگوریتم‌ها را می‌افزاید.','ساختِ شرط‌دارِ درجهٔ چهار، الگوریتم‌ها و دو فصلِ روش‌های عمومیِ تقارن و بلوک‌های درجه را در بر دارد.')
old=old.replace('مرحلهٔ جدید continuation_20261215_t4_algorithms است.','مرحلهٔ ساخت‌های عمومی continuation_20261215_general_degree است؛ مرحلهٔ الگوریتم‌های قبلی continuation_20261215_t4_algorithms است.')
old=old.replace('فصل پنجم و پیوست |','فصل پنجم، دوازدهم، سیزدهم و پیوست |')
(W/'project_complete.md').write_text(old,encoding='utf8')
table=json.loads((W/'small_fixed_tails.json').read_text())
tables=['# جدول کاملِ بخش‌های ثابتِ کوچک\n\nاعداد n و d در این پیوست اندازه و درجهٔ هستهٔ ثابت‌اند؛ با اندازه و درجهٔ کل هسته اشتباه نمی‌شوند. ستون‌ها چهار رشتهٔ رأسی و شمارش مستقیم رأس‌ها و یال‌ها هستند. برای n=2,d=1 تطابقِ همانی استفاده شده است؛ برای تطابق دیگر، رأس‌های C را طبق زوج‌ها بازنام‌گذاری کنید. رشته‌ها از چپ به راست خوانده می‌شوند. پایه‌های بیرونی یک تا سه‌اند؛ با افزودن 012 همهٔ اندازه‌ها پوشش داده می‌شوند.\n']
for index,(n,d)in enumerate([(0,0),(1,0),(1,1),(2,0),(2,1),(2,2)]):
    if index and index%2==0:tables.append('<!-- PAGE -->')
    tables.append(f'## $n={n}, d={d}$\n\n| $m$ | $k$ | $A$ | $B$ | $C$ | $D$ | $V$ | $E$ |\n|---|---|---|---|---|---|---|---|')
    for row in table:
        if (row['n'],row['t'])!=(n,d):continue
        seq=lambda key:''.join(map(str,row[key]))or'-'
        vec=lambda key:'$('+','.join(map(str,row[key]))+')$'
        tables.append('|'+ '|'.join([str(row['m']),str(row['k']),*[seq(key)for key in ['A','B','C','D']],vec('V'),vec('E')])+'|')
(W/'small_fixed_table_fa.md').write_text('\n\n'.join(tables),encoding='utf8')
# Markdown table rows need adjacent lines, not blank paragraphs.
content=(W/'small_fixed_table_fa.md').read_text(encoding='utf8').replace('|\n\n|','|\n|')
(W/'small_fixed_table_fa.md').write_text(content,encoding='utf8')
build=(PREV/'build_project.mjs').read_text(encoding='utf8')
build=build.replace("read('work/continuation_20261215_t4_algorithms/project_complete.md')","read('work/continuation_20261215_general_degree/project_complete.md')")
build=build.replace("'فصل یازدهم: الگوریتم‌ها و معنای کامل بودن'","'فصل یازدهم: الگوریتم‌ها و معنای کامل بودن','فصل دوازدهم: انتقالِ اثبات با تقارن و بلوک','فصل سیزدهم: فرمول بلوکیِ درجه‌های باقی‌مانده'")
build=build.replace('ویرایش یکپارچهٔ ۱۵ دسامبر ۲۰۲۶','ویرایش روش‌های عمومی، ۱۵ دسامبر ۲۰۲۶')
build=build.replace('const browser=await',"appendDoc('پیوست ذ: انتقالِ اثبات، صفحه‌های تصویری و بلوک‌ها',read('work/continuation_20261215_general_degree/PROOF_orbit_blocks_fa.md'));\nappendDoc('پیوست ر: فرمول عمومیِ محله‌ها',read('work/continuation_20261215_general_degree/PROOF_general_profiles_fa.md'));\nappendDoc('پیوست ز: گواه‌های کوچکِ بخش ثابت',read('work/continuation_20261215_general_degree/small_fixed_table_fa.md'));\nappendDoc('پیوست ژ: زمینه و گزارش بررسی',read('work/continuation_20261215_general_degree/literature_notes_fa.md')+'\\n\\n<!-- PAGE -->\\n\\n'+read('work/continuation_20261215_general_degree/validation_notes_fa.md'));\nconst browser=await")
build=build.replace("['project_20261215',main],['appendix_20261215',app]","['project_20261215_general',main],['appendix_20261215_general',app]")
build=build.replace('work/continuation_20261215_t4_algorithms/build_result.json','work/continuation_20261215_general_degree/build_result.json')
(W/'build_project.mjs').write_text(build,encoding='utf8')
qa=(PREV/'qa_release.py').read_text(encoding='utf8').replace('project_20261215.pdf','project_20261215_general.pdf').replace('appendix_20261215.pdf','appendix_20261215_general.pdf')
(W/'qa_release.py').write_text(qa,encoding='utf8')
registry=json.loads((PREV/'algorithm_registry.json').read_text())
for identifier,scope,implementation,proof in [
 ('ORBIT','ANY_T_STRUCTURAL_THEOREM','orbit_lift.py','PROOF_orbit_blocks_fa.md'),
 ('PG3','INFINITE_FAMILY_ALL_a_AND_OUTER_SIZES','projective_family.py','PROOF_orbit_blocks_fa.md'),
 ('COMPONENT_GROUPS','ANY_T_STRUCTURAL_THEOREM','block_partition.py','PROOF_orbit_blocks_fa.md'),
 ('SYMMETRIC_4_5','INFINITE_FAMILY_ALL_q_AND_OUTER_SIZES','symmetric_family.py','PROOF_orbit_blocks_fa.md'),
 ('PROFILE_1','CONDITIONAL_ALL_N_DEGREES_1_MOD_3','general_profiles.py','PROOF_general_profiles_fa.md'),
 ('PROFILE_2','CONDITIONAL_ALL_N_DEGREES_2_MOD_3','general_profiles.py','PROOF_general_profiles_fa.md'),
 ('PROFILE_0','UNIFORM_NEIGHBORHOOD_CONDITIONAL','general_profiles.py','PROOF_general_profiles_fa.md')]:
    registry.append({'id':identifier,'scope':scope,'implementation':implementation,'proof':W.name+'/'+proof})
(W/'algorithm_registry.json').write_text(json.dumps(registry,indent=2))

