from pathlib import Path
import os,json,hashlib,ast,collections
ROOT=Path(r'C:\0Me\IUST\Graceful')
OUT=Path(__file__).resolve().parent
SKIP={'pysr_runtime','__pycache__','.git','.venv','node_modules'}
rows=[]; corpus=[]
for folder,dirs,files in os.walk(ROOT/'Graceful'):
    dirs[:]=[d for d in dirs if d not in SKIP]
    for name in files:
        p=Path(folder)/name;b=p.read_bytes();rel=p.relative_to(ROOT).as_posix()
        r={'path':rel,'bytes':len(b),'sha256':hashlib.sha256(b).hexdigest(),'suffix':p.suffix}
        if p.suffix.lower() in {'.py','.cpp','.h','.md','.txt','.json','.csv','.sh','.html','.tex'}:
            s=b.decode('utf-8',errors='replace');r['characters']=len(s)
            if p.suffix in {'.md','.py','.cpp','.sh'}:corpus.append('\n\n===== '+rel+' =====\n'+s)
            if p.suffix=='.py':
                try:
                    tree=ast.parse(s);r['functions']=[n.name for n in tree.body if isinstance(n,(ast.FunctionDef,ast.ClassDef))];r['description']=ast.get_docstring(tree)
                    r['imports']=[n.module for n in ast.walk(tree) if isinstance(n,ast.ImportFrom)]
                except Exception as e:r['parse_error']=str(e)
            if p.suffix=='.md':r['headings']=[l for l in s.splitlines() if l.startswith('#')]
            if p.suffix=='.json':
                try:
                    v=json.loads(s);r['json_type']=type(v).__name__
                    if isinstance(v,dict):r['json_keys']=list(v)[:50];r['status']={k:v[k] for k in ['failures','checks','status','scope'] if k in v}
                except Exception as e:r['json_error']=str(e)
        rows.append(r)
(OUT/'inventory.json').write_text(json.dumps(rows,ensure_ascii=False,indent=2),encoding='utf-8')
(OUT/'research_corpus.txt').write_text(''.join(corpus),encoding='utf-8')
print(json.dumps({'files':len(rows),'bytes':sum(r['bytes'] for r in rows),'types':dict(collections.Counter(r['suffix'] for r in rows)),'parse_errors':[r['path'] for r in rows if 'parse_error' in r],'json_errors':[r['path'] for r in rows if 'json_error' in r]},ensure_ascii=False,indent=2))
