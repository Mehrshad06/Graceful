"""Copy the research repository into a documented, topic-based layout."""
import csv
import hashlib
import json
import re
import shutil
from collections import Counter
from pathlib import Path
from concurrent.futures import ThreadPoolExecutor

SOURCE=Path(r'C:\0Me\Graceful')
TARGET=Path(r'C:\0Me\IUST\Graceful')
ROUTES={
 'facts':'Book/references',
 '3cordial/mehrshad/Book':'Book/reference-notes',
 '3cordial/mehrshad/review':'Book/source-audits',
 '3cordial/mehrshad/3cordial_j':'Cordial/3-cordial-additive/research',
 '3cordial/mehrshad/3cordial':'Cordial/3-cordial/research',
 'Cordial/2-cordial':'Cordial/2-cordial/legacy',
 'Cordial/3-cordial':'Cordial/3-cordial/legacy',
 'Cordial/mehrshad':'Cordial/3-cordial-additive/legacy',
 'mehrshad2':'Graceful/ala/mehrshad2',
 'mehrshadanti':'Graceful/ala/mehrshadanti',
 'mehrshad':'Graceful/ala/mehrshad',
 'all_variations_of_labeling':'Graceful/crown/enumeration',
 'guess_check':'Graceful/crown/guess-check',
 'guesses':'Graceful/crown/conjecture-search',
 'bahar':'Graceful/visualization',
 'fixed_connected_method':'Graceful/circulant/fixed-connected',
 'testing_with_p':'Graceful/circulant/wavefront',
 'Users':'tools/archive/embedded-workspace',
 '.vscode':'.vscode',
}
EARLY={'a.cpp','a.exe','3cordial.txt','explanation.md'}

def destination(relative):
 s=relative.as_posix()
 for old,new in sorted(ROUTES.items(),key=lambda x:-len(x[0])):
  if s==old or s.startswith(old+'/'):return TARGET/new/s[len(old):].lstrip('/')
 if s.startswith('3cordial/') and relative.name in EARLY:return TARGET/'Cordial/3-cordial/early'/relative.name
 return TARGET/'Book/archive'/relative

def digest(path):
 h=hashlib.sha256()
 with path.open('rb') as f:
  for data in iter(lambda:f.read(1024*1024),b''):h.update(data)
 return h.hexdigest()

def write(path,text):
 path.parent.mkdir(parents=True,exist_ok=True)
 path.write_text(text,encoding='utf-8')

def main():
 if (TARGET/'tools/migration_manifest.json').exists():raise RuntimeError('Migration already completed')
 records=[]
 files=[file for file in SOURCE.rglob('*') if file.is_file() and '.git' not in file.relative_to(SOURCE).parts]
 def copy_one(file):
  rel=file.relative_to(SOURCE);dest=destination(rel)
  try:
   dest.parent.mkdir(parents=True,exist_ok=True)
   shutil.copy2(file,dest)
  except PermissionError as error:
   if 'pysr_runtime' not in rel.parts:raise
   return dict(source=rel.as_posix(),destination=dest.relative_to(TARGET).as_posix(),sha256=digest(file),bytes=file.stat().st_size,copy_error=str(error))
  original=digest(file)
  assert digest(dest)==original
  return dict(source=rel.as_posix(),destination=dest.relative_to(TARGET).as_posix(),sha256=original,bytes=file.stat().st_size)
 with ThreadPoolExecutor(max_workers=24) as pool:
  for index,record in enumerate(pool.map(copy_one,files),1):
   records.append(record)
   if index%2000==0:print('Verified',index,'of',len(files),flush=True)
 print('Copied and verified',len(records),'files',flush=True)
 shutil.copytree(SOURCE/'.git',TARGET/'.git',dirs_exist_ok=True)
 (TARGET/'tools').mkdir(exist_ok=True)
 shutil.copy2(__file__,TARGET/'tools'/'organize_repository.py')
 # Keep the runtime and historical byte-level inventories untouched. Rewrite
 # explicit project paths in editable source and documentation only.
 changed=[]
 source_text={'.py','.cpp','.hpp','.h','.md','.html','.tex','.json','.ps1','.sh','.bat'}
 for rec in records:
  path=TARGET/rec['destination']
  if rec.get('copy_error') or path.suffix.lower() not in source_text or any(x in path.parts for x in ('pysr_runtime','__pycache__','.git')):continue
  if path.stat().st_size>4*1024*1024 or 'inventory' in path.name or 'hashes' in path.name:continue
  try:text=path.read_text(encoding='utf-8-sig')
  except UnicodeError:continue
  updated=text
  for old,new in sorted(ROUTES.items(),key=lambda x:-len(x[0])):
   for root in (r'C:\0Me\Graceful',r'C:\Me\Graceful'):
    a=root+'\\'+old.replace('/','\\');b=str(TARGET/Path(new))
    for before,after in [(a,b),(a.replace('\\','/'),b.replace('\\','/')),(a.replace('\\','\\\\'),b.replace('\\','\\\\'))]:
     updated=updated.replace(before,after)
  # Markdown relative links follow the file's new location.
  original_file=SOURCE/rec['source']
  def relink(match):
   label,target=match.group(1),match.group(2)
   if re.match(r'\w+://|#|[A-Za-z]:',target):return match.group(0)
   try:
    old_target=(original_file.parent/target.split('#')[0]).resolve()
    relative=old_target.relative_to(SOURCE)
   except (ValueError,OSError):return match.group(0)
   if not old_target.exists():return match.group(0)
   import os
   new_target=destination(relative)
   link=os.path.relpath(new_target,path.parent).replace('\\','/')
   if '#' in target:link+='#'+target.split('#',1)[1]
   return '['+label+']('+link+')'
  if path.suffix=='.md':updated=re.sub(r'\[([^\]]*)\]\(([^)]+)\)',relink,updated)
  if updated!=text:write(path,updated);changed.append(rec['destination'])
 # Book contains collected scholarly documents. Companion copies stay with
 # programs that read local reports or require their original include layout.
 documents=[]
 for rec in records:
  p=TARGET/rec['destination'];name=p.name.lower()
  if rec.get('copy_error') or 'pysr_runtime' in p.parts or 'results' in p.parts or p.stat().st_size>20*1024*1024:continue
  category=None
  if p.suffix.lower()=='.pdf':category='papers'
  elif p.suffix.lower()=='.tex':category='paper-sources'
  elif p.suffix.lower()=='.md' and any(k in name for k in ('proof','theorem','formula','fact','analysis','conject','review','research_map','state','result')):
   category='conjectures' if any(k in name for k in ('conject','research_map','state')) else 'proofs-and-facts'
  if category and not rec['destination'].startswith('Book/'):
   dest=TARGET/'Book'/category/rec['destination']
   dest.parent.mkdir(parents=True,exist_ok=True);shutil.copy2(p,dest)
   documents.append((category,rec['destination'],dest.relative_to(TARGET).as_posix()))
 book=['# کتابخانهٔ پژوهش','', 'مقاله‌ها، اثبات‌ها، تحلیل‌ها و حدس‌های پروژه در این فهرست گردآوری شده‌اند. نسخه‌های همراه برنامه‌ها برای اجرای اسکریپت‌ها در شاخهٔ موضوعی خود باقی‌اند. مسیر منبع هر سند در جدول آمده است.','','| دسته | سند | منبع همراه کد |','|---|---|---|']
 for category,origin,doc in documents:
  book.append(f'| {category} | [{Path(doc).name}]({doc.removeprefix("Book/")}) | [منبع](../{origin}) |')
 write(TARGET/'Book'/'README.md','\n'.join(book)+'\n')
 descriptions={
 'Cordial':'کوردیال و مدل‌های سه‌برچسبی',
 'Cordial/2-cordial':'۲-کوردیال؛ برچسب رأس ۰ یا ۱ و برچسب یال قدرمطلق اختلاف',
 'Cordial/3-cordial':'۳-کوردیال تفاضلی یا ۳-equitable؛ برچسب یال قدرمطلق اختلاف',
 'Cordial/3-cordial-additive':'۳-کوردیال جمعی؛ برچسب یال جمع برچسب دو رأس پیمانهٔ ۳؛ نام قدیمی cordial_j',
 'Graceful':'پژوهش برچسب‌گذاری گریسفول',
 'Graceful/ala':'اعلاگراف؛ mehrshad شامل پژوهش اولیه و Graceful_Ala، mehrshad2 ادامهٔ اصلی و mehrshadanti گسترش‌های جدید است',
 'Graceful/crown':'گراف تاجی؛ شمارش، جست‌وجو و آزمون حدس‌ها',
 'Graceful/circulant':'حل‌کننده‌های هستهٔ دوری',
 'Graceful/visualization':'نمایش گراف و خروجی‌های تصویری',
 'tools':'ابزار مهاجرت، فهرست مسیرها و سوابق بررسی',
 }
 for folder,title in descriptions.items():
  p=TARGET/folder;p.mkdir(parents=True,exist_ok=True)
  links=[f'- [{c.name}]({c.name}/)' for c in sorted(p.iterdir()) if c.is_dir()]
  write(p/'README.md',f'# {title}\n\n'+ '\n'.join(links)+'\n\n[راهنمای اصلی]('+ '../'*len(Path(folder).parts)+'README.md)\n')
 # Every directory that contains project material gets a navigation README.
 folders={p.parent for p in TARGET.rglob('*') if p.is_file() and not any(s in p.parts for s in ('.git','pysr_runtime','__pycache__','.venv'))}
 for p in sorted(folders):
  if (p/'README.md').exists():continue
  children=sorted(p.iterdir());sub=[f'- [{c.name}]({c.name}/)' for c in children if c.is_dir()]
  files=[c.name for c in children if c.is_file()]
  write(p/'README.md',f'# {p.name}\n\nمسیر این بخش `{p.relative_to(TARGET).as_posix()}` است.\n\n'+ '\n'.join(sub)+'\n\n'+f'این پوشه {len(files)} فایل دارد. فایل‌های کد و خروجی‌های همراه از مسیر قبلی به این بخش منتقل شده‌اند.\n')
 write(TARGET/'README.md','''# Graceful & Cordial Lab

پژوهش فرمول‌ها، اثبات‌ها و الگوریتم‌های برچسب‌گذاری اعلاگراف و گراف تاجی.

| بخش | محتوا |
|---|---|
| [Book](Book/README.md) | مقاله‌های مرجع، اثبات‌ها، تحلیل‌ها و حدس‌ها |
| [Cordial / 2-cordial](Cordial/2-cordial/README.md) | مدل ۲-کوردیال |
| [Cordial / 3-cordial](Cordial/3-cordial/README.md) | مدل سه‌برچسبی تفاضلی |
| [Cordial / 3-cordial-additive](Cordial/3-cordial-additive/README.md) | مدل جمعی Z₃، با نام قدیمی cordial_j |
| [Graceful / ala](Graceful/ala/README.md) | فرمول‌ها و حل‌کننده‌های اعلاگراف |
| [Graceful / crown](Graceful/crown/README.md) | شمارش و جست‌وجوی گراف تاجی |
| [Graceful / circulant](Graceful/circulant/README.md) | حل‌کننده‌های هستهٔ دوری |
| [tools](tools/README.md) | نقشهٔ مسیرها و گزارش مهاجرت |

## اجرای پژوهش

پایتون را در پوشهٔ اسکریپت اجرا کنید. برای کدهای C++ از `g++ -O2 -static -std=c++17 file.cpp -o file.exe` استفاده کنید. محیط محلی PySR در `Graceful/ala/mehrshad2/pysr_runtime` است و در گیت نادیده گرفته می‌شود.

## سابقه و مسیرها

ساختار جدید از `C:/0Me/Graceful` به `C:/0Me/IUST/Graceful` کپی شده است. تاریخچه و origin مخزن اصلی حفظ شده‌اند. جدول کامل مسیر قدیمی و جدید در [migration_manifest.json](tools/migration_manifest.json) قرار دارد. نسخهٔ اولیهٔ همهٔ فایل‌ها با SHA-256 کنترل شده است. مقاله‌ها و گزارش‌های گردآوری‌شده در Book نسخهٔ مطالعه‌اند و منبع همراه کدشان در فهرست کتابخانه مشخص است.

مرجع GitHub پروژه [Mehrshad06/Graceful](https://github.com/Mehrshad06/Graceful) است.
''')
 write(TARGET/'.gitignore','''# Local scientific runtimes and generated caches
**/pysr_runtime/
**/__pycache__/
**/*.pyc
**/.venv/
''')
 write(TARGET/'tools'/'migration_manifest.json',json.dumps(dict(source=str(SOURCE),destination=str(TARGET),files=records,edited_path_files=changed,collected_documents=documents),ensure_ascii=False,indent=2))
 errors=[r for r in records if r.get('copy_error')]
 report=dict(files_copied=len(records)-len(errors),bytes_copied=sum(r['bytes'] for r in records if not r.get('copy_error')),path_files_updated=len(changed),book_documents=len(documents),sha256_verified=len(records)-len(errors),runtime_copy_errors=errors,source_untouched=True)
 write(TARGET/'tools'/'migration_validation.json',json.dumps(report,indent=2))
 print(json.dumps(report),flush=True)

if __name__=='__main__':main()
