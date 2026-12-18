"""Print only requested PDF pages or matching snippets from the local cached survey."""
import argparse, gzip, json, sys
from pathlib import Path
sys.stdout.reconfigure(encoding='utf-8')
p=argparse.ArgumentParser(__doc__)
p.add_argument('--pages', type=int, nargs='+')
p.add_argument('--query')
p.add_argument('--limit', type=int, default=8)
p.add_argument('--context', type=int, default=400)
a=p.parse_args()
if not a.pages and not a.query: p.error('provide --pages or --query')
count=0
with gzip.open(Path(__file__).with_name('survey_pages.jsonl.gz'),'rt',encoding='utf-8') as f:
    for line in f:
        item=json.loads(line); page=item['pdf_page']; text=item['text']
        if a.pages and page not in a.pages: continue
        pos=text.casefold().find(a.query.casefold()) if a.query else 0
        if pos<0: continue
        if a.query: text=text[max(0,pos-a.context):pos+len(a.query)+a.context]
        print(f'\nPDF_PAGE {page}\n{text}')
        count+=1
        if not a.pages and count>=a.limit: break
