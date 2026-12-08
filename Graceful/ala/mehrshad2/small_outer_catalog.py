"""Exact finite core tables with k=2 or3 and every m>=1."""
import json
from pathlib import Path
from general_t2 import verify,partitions
from proved_periodic_formulas import reverse_components,UnprovedCase
ROOT=Path(__file__).resolve().parent
PATH=ROOT/'results'/'small_outer_catalog.json'
def freeze():
 cs=[]
 for name in ['two_outer_frontier_completed.json','two_outer_larger_completed.json']:
  for r in json.loads((ROOT/'results'/name).read_text()):
   if not r['seed']:continue
   s=r['seed'];f=s['labels'];n=sum(r['parts']);k=r['k']
   assert verify(1,k,r['parts'],f) and sorted(f[1:n+1])==list(range(n))
   cs.append(dict(parts=r['parts'],k=k,A0=f[0],B=f[1:n+1],C=f[n+1:2*n+1],D=f[2*n+1:]))
 for n,ks in [(7,[2,3]),(8,[2,3]),(9,[2,3]),(11,[2]),(12,[2])]:
  for k in ks:assert {tuple(c['parts']) for c in cs if sum(c['parts'])==n and c['k']==k}==set(partitions(n))
 PATH.write_text(json.dumps(cs,indent=2));return cs
def construct(m,k,parts):
 n=sum(parts)
 for c in json.loads(PATH.read_text()):
  if c['parts']!=list(parts):continue
  for size,fixed,rev in [(m,k,False),(k,m,True)]:
   if fixed!=c['k']:continue
   q0=n*(c['k']+3);L=[[c['A0']]+[q0+n*j for j in range(1,size)],c['B'],c['C'],c['D']]
   return reverse_components(L,parts) if rev else L
 raise UnprovedCase('No proved small-outer table row covers this case')
def main():
 cs=freeze();checks=0
 lines=['# جدولِ فارسیِ فرمول‌های تازه با اندازهٔ بیرونی ۲ یا ۳','','برای هر سطر، k مقدار ثابتِ جدول و m هر عدد مثبت است. B,C,D عیناً از جدول گرفته می‌شوند و فرمول A عبارت است از:','','```text','A_0 = a0','A_j = n(k+3)+nj، برای 1<=j<m','```','','برای جابه‌جاییِ m,k، چهار لایه را برعکس و شاخص‌ها را در هر مؤلفه به -i تبدیل کنید. هر جزءِ افراز، نیم‌طولِ یک دور است.','','| نیم‌طول‌های دورها | k | a0 | B | C | D |','|---|---|---|---|---|---|']
 for c in cs:
  n=sum(c['parts']);lines.append('|'+str(c['parts'])+'|'+str(c['k'])+'|'+str(c['A0'])+'|'+str(c['B'])+'|'+str(c['C'])+'|'+str(c['D'])+'|')
  for m in list(range(1,52))+[1000]:
   L=construct(m,c['k'],c['parts']);assert verify(m,c['k'],c['parts'],sum(L,[]));assert verify(c['k'],m,c['parts'],sum(reverse_components(L,c['parts']),[]));checks+=2
 lines+=['','## اثبات','','برای m=1، همهٔ برچسب‌ها متمایز و در [0,q0] هستند و اختلاف‌های جدول طبق اتصالِ هر مؤلفه دقیقاً [1,q0] است؛ q0=n(k+3). این گواهیِ متناهی با تفریق مستقیم بررسی می‌شود. چون مجموعهٔ B دقیقاً [0,n-1] است، هر A_j تازه اختلاف‌های [q0+(j-1)n+1,q0+jn] را می‌دهد. این بازه‌ها جدا و متوالی‌اند؛ تزریق و کران هم از بالاتر بودن برچسب‌های تازه حفظ می‌شود. پس هر سطر برای تمام m، بدون نیاز به جست‌وجوی تازه، ثابت است.','','جدول برای n=7,8,9 تمام هسته‌ها و k=2,3 و برای n=11,12 تمام هسته‌ها و k=2 را دارد. سطرهای اضافی دامنهٔ مثبتِ مشخصِ خودشان را دارند؛ نبودِ سطر برای موردی دیگر، اثباتِ غیرگریسفول بودن نیست.']
 (ROOT/'documents/proofs/PROOFS_FA_small_outer_catalog.md').write_text('\n'.join(lines),encoding='utf-8')
 out=dict(certificates=len(cs),checks=checks,failures=0,scope='Exact fixed-k formulas for every m; component reversal gives symmetric ranges')
 (ROOT/'results'/'small_outer_catalog_validation.json').write_text(json.dumps(out,indent=2));print(out)
if __name__=='__main__':main()
