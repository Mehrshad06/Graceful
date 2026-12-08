"""Rational reconstruction followed by an exact identity and graph proof gate."""
import json
from fractions import Fraction
from pathlib import Path
import sympy as sp
from audit_t2 import R
from general_t2 import verify
ROOT=Path(__file__).resolve().parent
def main():
 data=json.loads((ROOT/'results'/'pysr_research_status.json').read_text());assert data['status']=='COMPLETED'
 n,k,i=sp.symbols('n k i');expected=n*(k+3)/2-i;accepted=[]
 for row in data['equations']:
  if row['loss']>1e-8:continue
  poly=sp.Poly(sp.expand(sp.sympify(row['expression'],locals={'n':n,'k':k,'i':i})),n,k,i)
  expr=0;valid=True
  for powers,c in poly.terms():
   f=Fraction(float(c)).limit_denominator(64)
   if abs(float(c)-float(f))>1e-6:valid=False;break
   expr+=sp.Rational(f.numerator,f.denominator)*n**powers[0]*k**powers[1]*i**powers[2]
  if valid and sp.simplify(expr-expected)==0:accepted.append(dict(raw=row['expression'],raw_loss=row['loss'],rational_formula=str(expr),exact_identity=True))
 assert accepted,'No exact rational reconstruction; do not claim symbolic recovery'
 checks=0
 for nn in [34,38,62,102,202]:
  h=(nn-2)//4;r=nn//2
  for mm in [1,7,19]:
   for kk in [1,11,31]:
    L=R(mm,nn,kk)
    for idx in range(h+1,h+r+1):
     label=sp.expand(expected).subs({n:nn,k:kk,i:idx});assert label.is_Integer;L[2][idx]=int(label)
    assert verify(mm,kk,[nn],sum(L,[]));checks+=1
 out=dict(accepted=accepted,heldout_graph_checks=checks,proof='Exact identity with the R middle branch; PROOFS_FA_COLLECTION.md R theorem',scope='Successful PySR control and proof pipeline, not a new all-graph classification')
 (ROOT/'results'/'pysr_exact_control_certificate.json').write_text(json.dumps(out,indent=2))
 text='''# نتیجهٔ واقعیِ اجرای PySR و اثباتِ فرمولِ بازیابی‌شده

PySR نسخهٔ 2.7.2 واقعاً اجرا شد. ۵۰۴ سطر از شاخهٔ میانی C برای هستهٔ تک‌دوری، n=2 mod4، n<=30 و k<=8 دادهٔ آموزش بودند. مدل از عملگرهای +، -، ضرب و تقسیم استفاده کرد. خروجی خام اعشاری است و به‌تنهایی اثبات محسوب نمی‌شود.

یکی از پیشنهادهای کم‌خطا ساختارِ زیر را داشت:

```text
'''+accepted[-1]['raw']+'''
```

پس از بسط چندجمله‌ای و بازسازیِ ضرایب گویا با مخرج حداکثر ۶۴ و خطای هر ضریب کمتر از 10^-6، فرمول زیر به دست آمد:

```text
C_i = n*k/2 + 3*n/2 - i = n*(k+3)/2-i.
```

این بازسازی صرفاً یک پیشنهادِ دقیق‌تر بود؛ سپس تفاضلِ نمادینِ آن با فرمولِ اثبات‌شدهٔ شاخهٔ میانی R، دقیقاً صفر شد. بنابراین روی دامنهٔ n=4w+2، w>=1 و w+1<=i<=3w+1، همان اثباتِ پوشش بازه‌ها در PROOFS_FA_COLLECTION.md اعمال می‌شود. این فرمول برای آن شاخه و تمام پارامترهای مجاز ثابت است؛ ادعای فرمول برای همهٔ هسته‌ها یا همهٔ شاخه‌ها نیست.

فرمولِ گویا برای برچسب‌گذاریِ کل گراف در ۴۵ حالتِ خارج از آموزش، شامل n=202 و k=31 و m=19، نیز بدون خطا بررسی شد. این آزمون‌ها مکملِ همانیِ نمادین و اثبات بازه‌ها هستند.

این یک کنترلِ موفقِ مسیرِ «داده ← PySR ← فرمول گویا ← اثبات» است؛ چون خانوادهٔ R قبلاً اثبات شده بود، بازیابی آن را قضیهٔ تازه نمی‌نامیم. نتایج تازهٔ n=5 و n=7,8,9 از جست‌وجوی دقیقِ بذر و لمِ افزودن به دست آمده‌اند و جداگانه اثبات دارند.

دادهٔ آموزش: results/pysr_training_R_low.csv؛ خروجی خام: results/pysr_research_status.json؛ گواهی دقیق: results/pysr_exact_control_certificate.json؛ همهٔ فرمول‌های مسیر پارتو در results/pysr_runs ذخیره‌اند.
'''
 (ROOT/'documents/research-notes/PYSR_RESULT_FA.md').write_text(text,encoding='utf-8');print('Exact rational reconstruction accepted;',checks,'held-out graphs passed')
if __name__=='__main__':main()
