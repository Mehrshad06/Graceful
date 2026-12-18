from pathlib import Path
import json
W=Path(__file__).resolve().parent;WS=W.parents[1];old=WS/'work/continuation_20261214_project'
text=(old/'project_complete.md').read_text(encoding='utf8')
text=text.replace('<!-- PAGE -->\n## راهنمای نسخهٔ حاضر', '<!-- PAGE -->\n'+(W/'chapter_10_fa.md').read_text(encoding='utf8')+'\n<!-- PAGE -->\n'+(W/'chapter_11_fa.md').read_text(encoding='utf8')+'\n<!-- PAGE -->\n## راهنمای نسخهٔ حاضر')
text=text.replace('این نسخهٔ یکپارچه، روش‌های قبلی را حفظ می‌کند و دو فصلِ کاملِ درجهٔ سه و درجهٔ n−3، همراه با فصلِ معیار درجهٔ دلخواه به آن می‌افزاید.','این ویرایش، فصل‌های قبلی را حفظ می‌کند و ساختِ شرط‌دارِ درجهٔ چهار و فصلِ الگوریتم‌ها را می‌افزاید. حکمِ عمومیِ همهٔ درجه‌ها هنوز باز است.')
text=text.replace('وضعیت فعال در LATEST_STATUS.md است؛','مرحلهٔ جدید continuation_20261215_t4_algorithms است. وضعیت فعال در LATEST_STATUS.md است؛')
(W/'project_complete.md').write_text(text,encoding='utf8')
build=(old/'build_project.mjs').read_text(encoding='utf8')
build=build.replace('v26-1210-742-0_26.1210.742.0','v26-1214-906-0_26.1214.906.0')
build=build.replace("const deps=runtime+'/dependencies/node/node_modules';","const deps=process.env.CODEX_NODE_MODULES || runtime+'/dependencies/node/node_modules';")
build=build.replace("const out=path.resolve('outputs/3-cordial-additive');","const out=path.resolve(process.env.ALA_REPORT_OUTPUT || 'outputs/3-cordial-additive');")
build=build.replace("read('work/continuation_20261214_project/project_complete.md')","read('work/continuation_20261215_t4_algorithms/project_complete.md')")
build=build.replace("'فصل نهم: درجهٔ دلخواه؛ قاعدهٔ مشترک و مرز نتیجه'","'فصل نهم: درجهٔ دلخواه؛ قاعدهٔ مشترک و مرز نتیجه','فصل دهم: درجهٔ چهار؛ ساختِ شرط‌دار','فصل یازدهم: الگوریتم‌ها و معنای کامل بودن'")
build=build.replace('ویرایش یکپارچهٔ ۱۴ دسامبر ۲۰۲۶','ویرایش یکپارچهٔ ۱۵ دسامبر ۲۰۲۶')
build=build.replace('const browser=await',"appendDoc('پیوست خ: برهان ساختِ شرط‌دارِ درجهٔ چهار',read('work/continuation_20261215_t4_algorithms/PROOF_t4_profiles_fa.md'));\nappendDoc('پیوست د: ثبت الگوریتم‌ها و برهان درستی',read('work/continuation_20261215_t4_algorithms/ALGORITHMS_fa.md'));\nconst browser=await")
build=build.replace("['project_20261214',main],['appendix_20261214',app]","['project_20261215',main],['appendix_20261215',app]")
build=build.replace("work/continuation_20261214_project/build_result.json","work/continuation_20261215_t4_algorithms/build_result.json")
(W/'build_project.mjs').write_text(build,encoding='utf8')
registry=[
('T1','1','UNCONDITIONAL_ALL_N','construct_ala.py:matching','PROOF_t1_fa.md'),
('T2','2','UNCONDITIONAL_ALL_N','family_bridge.cpp / dependencies/sum_family.hpp','PROOF_t2_dense_fa.md'),
('T3','3','UNCONDITIONAL_ALL_N','dependencies/ala_constructor.py','continuation_20261212_t3_general/PROOF_t3_all_n_fa.md'),
('NM3','n-3 >= 1','UNCONDITIONAL_ALL_N','dependencies/complement_cubic.py','continuation_20261214_project/PROOF_n_minus_3_fa.md'),
('DENSE','n-2,n-1,n >= 1','UNCONDITIONAL_ALL_N','family_bridge.cpp / dependencies/sum_family.hpp','PROOF_t2_dense_fa.md'),
('OUTER','1..n with explicit outer hypotheses','CONDITIONAL_ALL_N','construct_ala.py:universal','continuation_20261209/PROOF_universal_outer_fa.md'),
('T4_PROFILE','4 with B/profile/buffer hypotheses','CONDITIONAL_ALL_N','profile4.py','continuation_20261215_t4_algorithms/PROOF_t4_profiles_fa.md'),
('SMALL','1..n, n<=10','FINITE_CERTIFICATION','earlier complete witness collections; exact_ala.py can decide an instance','continuation_20261209/PROOF_n10_complete_fa.md'),
('EXACT','1..n, every finite input','COMPLETE_DECISION_NOT_EXISTENCE_THEOREM','exact_ala.py','continuation_20261215_t4_algorithms/ALGORITHMS_fa.md')]
(W/'algorithm_registry.json').write_text(json.dumps([dict(zip(['id','degree','scope','implementation','proof'],r)) for r in registry],indent=2),encoding='utf8')
qa=(old/'qa_release.py').read_text(encoding='utf8').replace('20261214','20261215')
(W/'qa_release.py').write_text(qa,encoding='utf8')
