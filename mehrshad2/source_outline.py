from pathlib import Path
import json,re
root=Path(r'C:\Me\Graceful'); out=root/'mehrshad2'/'audit'
records=[]
for p in sorted(root.rglob('*')):
 if not p.is_file() or '.git' in p.parts or 'mehrshad2' in p.parts or p.suffix not in ['.cpp','.h','.hpp','.py','.md','.tex','.sh']:continue
 s=p.read_text(encoding='utf-8',errors='replace'); lines=s.splitlines()
 records.append({'path':str(p.relative_to(root)),'lines':len(lines),'head':lines[:14],'outline':[line[:240] for line in lines if re.match(r'^\s*(?:#{1,4}\s|(?:inline\s+)?(?:bool|int|void|Labeling|std::string|Profile|Graph)\s+\w+\s*\(|(?:struct|class|def)\s+|.*(?:Theorem|Lemma|قضیه|لم |FOUND|NOT graceful))',line)][:65]})
(out/'source_outline.json').write_text(json.dumps(records,ensure_ascii=False,indent=2),encoding='utf-8')
print('Source documents:',len(records),'Lines:',sum(r['lines'] for r in records))
print('All MD files:')
for r in records:
 if r['path'].endswith('.md'):print(r['path'],r['lines'])
