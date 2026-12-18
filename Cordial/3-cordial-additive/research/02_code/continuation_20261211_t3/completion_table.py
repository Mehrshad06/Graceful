"""Generate and verify the finite outer-layer formula, independently in Python."""
from pathlib import Path
import itertools,json,argparse
p=argparse.ArgumentParser(__doc__);p.add_argument('--output-dir',required=True)
HERE=Path(p.parse_args().output_dir).resolve();HERE.mkdir(parents=True,exist_ok=True)
def comps(n):return [(a,b,n-a-b) for a in range(n+1) for b in range(n-a+1)]
def conv(a,b):return tuple(sum(a[i]*b[(j-i)%3] for i in range(3))for j in range(3))
def balanced(v):return max(v)-min(v)<=1
rows=[]
for dual,r,s,l in itertools.product([False,True],range(3),range(3),range(3)):
    eps=0 if s==0 else 1 if s==1 else -1
    match=None
    for a,d,b,c in itertools.product(comps(r or 3),comps(l or 3),range(3),range(3)):
        beta=tuple(eps if i==b else 0 for i in range(3));gamma=tuple(eps if i==c else 0 for i in range(3))
        V=tuple(a[i]+d[i]+beta[i]+gamma[i] for i in range(3))
        x,y=conv(a,beta),conv(gamma,d)
        E=tuple(x[i]+y[i]+int(dual and s!=0 and i==(b+c)%3) for i in range(3))
        if balanced(V) and balanced(E):
            match={'dual':dual,'r':r,'s':s,'l':l,'a':a,'d':d,'b':b,'c':c,'V_res':V,'E_res':E};break
    assert match is not None
    rows.append(match)
(HERE/'outer_completion_table.json').write_text(json.dumps(rows,indent=2),encoding='utf8')
text='\n\n<!-- PAGE -->\n# جدول فرمول‌های تکمیلِ لایه‌های بیرونی\n\n'
text+='این جدول برای هستهٔ دارای شمارش یالی دقیقاً برابر است. $r=m\\bmod3$، $s=n\\bmod3$ و $\\ell=k\\bmod3$ هستند. در اندازه‌های پایه، باقی‌ماندهٔ صفر یعنی سه رأس. رشته‌های $X,Y$ از چپ به راست‌اند و $b,c$ به همهٔ برچسب‌های دو لایهٔ میانی اضافه می‌شوند.\n\n'
text+='| $r$ | $s$ | $\\ell$ | $X$ | $Y$ | $b$ | $c$ |\n|---|---|---|---|---|---|---|\n'
for x in rows:
    if x['dual'] or x['s']==0:continue
    def word(v):return ''.join(str(i)*v[i] for i in range(3))
    text+=f"|{x['r']}|{x['s']}|{x['l']}|{word(x['a'])}|{word(x['d'])}|{x['b']}|{x['c']}|\n"
text+='\nبرای $s=0$ فرمول سادهٔ متن اصلی کافی است؛ هر دو لایهٔ میانی یکنواخت‌اند و برچسب‌های $A,D$ را در مجموع از رشتهٔ پیوستهٔ $012012\\ldots$ می‌گیریم. جدول کامل ۵۴ سطره، شامل شمارش‌های باقیماندهٔ خود هسته و مکمل، در `outer_completion_table.json` است. بعضی شمارش‌های باقیمانده منفی‌اند؛ این‌ها پس از حذف جملهٔ یکنواخت محاسبه شده‌اند و تعداد واقعی منفی نیست.\n'
(HERE/'completion_table_fa.md').write_text(text,encoding='utf8')
print('PASS 54 independently generated normal/complement outer completion cases')
