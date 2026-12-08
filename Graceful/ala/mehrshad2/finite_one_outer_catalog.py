"""Search-free one-outer formulas for complete n=7,8,9,11,12,13 core tables."""
import json
from pathlib import Path
from general_t2 import partitions,verify,build_edges
from proved_periodic_formulas import reverse_components
ROOT=Path(__file__).resolve().parent
PATH=ROOT/'results'/'finite_one_outer_catalog.json'
def freeze():
 rows=[]
 for name in ['n7_one_outer_seeds.json','n8_n9_one_outer_seeds.json','remaining_frontier_one_outer_completed.json']:
  for s in json.loads((ROOT/'results'/name).read_text()):
   assert s['status']=='FOUND';n=s['n'];f=s['labels']
   assert verify(1,1,s['parts'],f) and f[0]==4*n and sorted(f[1:n+1])==list(range(n))
   corecd=build_edges(1,1,s['parts'])[n:]
   assert sorted(abs(f[a]-f[b]) for a,b in corecd)==list(range(1,3*n+1))
   rows.append(dict(n=n,parts=s['parts'],B=f[1:n+1],C=f[1+n:1+2*n],D=f[-1]))
 for n in [7,8,9,11,12,13]:assert {tuple(r['parts']) for r in rows if r['n']==n}==set(partitions(n))
 PATH.write_text(json.dumps(rows,indent=2));return rows
def construct(m,k,parts):
 if min(m,k)!=1 or m<1 or k<1:raise ValueError('one positive outer size must be 1')
 n=sum(parts)
 c=next((r for r in json.loads(PATH.read_text()) if r['n']==n and r['parts']==list(parts)),None)
 if c is None:raise ValueError('outside the frozen n=7,8,9,11,12,13 tables')
 size=m if k==1 else k;L=[[(4+j)*n for j in range(size)],c['B'],c['C'],[c['D']]]
 return L if k==1 else reverse_components(L,parts)
def main():
 rows=freeze();checks=0
 lines=['# اثبات و جدولِ فارسی: تمام هسته‌های n=7,8,9,11,12,13 با یک اندازهٔ بیرونی ۱','','برای k=1، برچسب‌ها عبارت‌اند از A_j=(4+j)n؛ B و C و تنها برچسب D از جدول زیر گرفته می‌شوند. مجموعهٔ B در هر سطر دقیقاً [0,n-1] است، ولی ترتیبش ممکن است متفاوت باشد. هر جزءِ افراز نیم‌طول یک دور است و اتصال در هر مؤلفه b_i~c_i,c_(i+1) با پیمانهٔ همان مؤلفه است.','','| n | نیم‌طول دورها | B | C | D |','|---|---|---|---|---|']
 for c in rows:
  n=c['n'];parts=c['parts'];lines.append('|'+str(n)+'|'+str(parts)+'|'+str(c['B'])+'|'+str(c['C'])+'|'+str(c['D'])+'|')
  for a in list(range(1,102))+[1000]:
   for m,k in [(a,1),(1,a)]:assert verify(m,k,parts,sum(construct(m,k,parts),[]));checks+=1
 lines+=['','## اثبات','','هر سطر، برچسب‌های متمایز در [0,4n] دارد. تفریق مستقیمِ جدول برای ۲n یال هسته و n یال CD دقیقاً [1,3n] را، بدون تکرار، می‌دهد. یال‌های A_0 به B بازهٔ [3n+1,4n] را می‌سازند. هر A_j تازه نیز [ (3+j)n+1,(4+j)n ] را می‌دهد. این بازه‌ها جدا و متوالی‌اند؛ پس همهٔ اختلاف‌های ۱ تا q=n(m+3) یک بار ظاهر می‌شوند. برچسب‌های تازه بالاتر از برچسب‌های بذرند و بزرگ‌ترینشان q است؛ تزریق و کران حفظ می‌شود.','','جدول تمام افرازهای ۷، ۸، ۹، ۱۱، ۱۲ و ۱۳ به اجزای حداقل ۲ را دارد، پس همهٔ هسته‌ها پوشش دارند. برای m=1 و هر k، چهار لایه را برعکس و شاخص‌ها را در هر مؤلفه به -i تبدیل می‌کنیم. این یکریختی اختلاف‌ها را حفظ می‌کند.','','بنابراین برای هر n در {7,8,9,11,12,13} و هر هستهٔ مجاز، min(m,k)=1 برای تمام اندازه‌های مثبت اثبات شد. جدول، دادهٔ متناهیِ بخشی از اثبات است؛ لمِ افزودن دامنهٔ نامتناهی را می‌دهد. نتیجهٔ کلی برای n دلخواه از این جدول به‌تنهایی حاصل نمی‌شود. این نتیجه از جست‌وجوی دقیق است و به PySR نسبت داده نمی‌شود.']
 (ROOT/'documents/proofs/PROOFS_FA_finite_one_outer.md').write_text('\n'.join(lines),encoding='utf-8')
 out=dict(core_certificates=len(rows),checks=checks,failures=0,n_values=[7,8,9,11,12,13],scope='Complete core coverage for these n and min(m,k)=1; not an arbitrary-n theorem')
 (ROOT/'results'/'finite_one_outer_validation.json').write_text(json.dumps(out,indent=2));print(out)
if __name__=='__main__':main()
