from pathlib import Path
from collections import Counter
import json
root=Path(__file__).resolve().parent
syntax=[]
for p in root.glob('*.py'):compile(p.read_text(encoding='utf-8-sig'),str(p),'exec');syntax.append(p.name)
gear=json.loads((root/'results'/'gear_triple_cover.json').read_text())
required=['documents/proofs/PROOFS_mixed_replication.md','documents/proofs/PROOFS_outer_extension.md','documents/proofs/PROOFS_gear_route.md','documents/research-notes/RESEARCH_LOG.md']
assert all((root/p).is_file() and (root/p).stat().st_size>0 for p in required)
a=json.loads((root/'results'/'mixed_replication_validation.json').read_text());b=json.loads((root/'results'/'outer_extension_validation.json').read_text());assert a['failures']==b['failures']==0
summary={'python_syntax_files':len(syntax),'mixed_checks':a['counts'],'outer_extension_checks':b['checks'],'gear_template_statuses':dict(Counter(x['status'] for x in gear)),'proof_documents_present':required,'full_objective_complete':False,'remaining':'Arbitrary n, arbitrary unequal cycle sizes, and unresolved outer parity cases lack a universal formula/proof.'}
(root/'results'/'continuation_validation.json').write_text(json.dumps(summary,indent=2),encoding='utf-8');print(json.dumps(summary,indent=2))
