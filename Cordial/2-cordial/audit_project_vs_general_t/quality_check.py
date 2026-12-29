from pathlib import Path
import json,re,hashlib
P=Path(__file__).resolve().parent
assert len(list((P/'render').glob('page-*.png')))==73
for fn in ['counterexamples.json','t4_verification.json','general_search_results.json']:
 assert json.loads((P/fn).read_text())['status']=='PASS'
for fn in ['report_fa.md','proof_t4_en.md','proof_t4_fa.md','page_by_page_fa.md']:
 text=(P/fn).read_text(encoding='utf8')
 for target in re.findall(r'\]\(([^)]+)\)',text):
  if not target.startswith(('https://','http://')):assert (P/target).is_file(),target
assert len(re.findall(r'^\| \d+ \|',(P/'page_by_page_fa.md').read_text(encoding='utf8'),re.M))==73
t4=json.loads((P/'t4_verification.json').read_text())
assert t4['counts']['graphs']==724 and t4['counts']['witnesses']==4232
assert t4['counts']['parameter_orders']==99997
c=json.loads((P/'counterexamples.json').read_text())
assert len(c['fano']['even_n10_rows'])==10 and len(c['fano']['even_n12_rows'])==12
for key,n in [('even_n10_rows',10),('even_n12_rows',12)]:
 R=c['fano'][key]
 assert all(len(x)==3 for x in R) and all(sum(j in x for x in R)==3 for j in range(n))
files={
 'project_pdf':Path(r'C:/0Me/IUST/Graceful/Book/Kiana_Kermanshahian/پروژه.pdf'),
 'original_article_pdf':Path(r'C:/0Me/IUST/Graceful/Book/Kiana_Kermanshahian/Ala_Graph_elsarticle_clean.pdf'),
 'current_manuscript_en':P.parent/'revised_paper_final/Ala_Graph_revised_en.tex',
 'current_manuscript_fa':P.parent/'revised_paper_final/Ala_Graph_revised_fa.tex'}
manifest={k:dict(path=str(v),sha256=hashlib.sha256(v.read_bytes()).hexdigest()) for k,v in files.items()}
(P/'source_manifest.json').write_text(json.dumps(manifest,ensure_ascii=False,indent=2),encoding='utf8')
print('PASS: 73 page renders, 73 audit entries, exact certificate totals, links and regularity checked')
