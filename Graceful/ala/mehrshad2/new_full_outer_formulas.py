"""New fixed-core formulas valid for every positive pair m,k."""
import json
from pathlib import Path
from periodic_prefix import certify,construct as build
from general_t2 import verify
from proved_periodic_formulas import UnprovedCase
ROOT=Path(__file__).resolve().parent
PATH=ROOT/'results'/'new_full_outer_catalog.json'
def freeze():
 best={}
 def visit(x,source):
  if isinstance(x,list):
   for y in x:visit(y,source)
  elif isinstance(x,dict):
   if all(k in x for k in ['B_order','C_affine','D_start','parts','m0','B_step']):
    proof=certify(x)
    if proof and x['m0']==x['B_step']==1 and proof['k_min']==1:
     c={k:v for k,v in x.items() if k not in ['proof','source']};c.update(proof=proof,source=source);best.setdefault(tuple(c['parts']),c)
   for y in x.values():
    if isinstance(y,(list,dict)):visit(y,source)
 for name in ['single_stream_full_outer_discovery.json','n8_all_outer_discovery.json','n8_missing_core_discovery.json','even_n_full_outer_growth.json','n12_moment_guided_discovery.json','moment_guided_even_growth.json','moment_low_set_discovery.json','three_edge_core_trade_discovery.json','exact_n8_template_classification.json','uniform_low_set_discovery.json','uniform_low_core_trades.json']:
  if not (ROOT/'results'/name).exists():continue
  visit(json.loads((ROOT/'results'/name).read_text()),name)
 rows=sorted(best.values(),key=lambda c:(sum(c['parts']),c['parts']))
 PATH.write_text(json.dumps(rows,indent=2));return rows
def construct(m,k,parts):
 if type(m)!=int or type(k)!=int or min(m,k)<1:raise ValueError('positive integer m,k required')
 for c in json.loads(PATH.read_text()):
  if c['parts']==list(parts):return build(c,m,k)
 raise UnprovedCase('No all-outer certificate for this core in the new catalog')
def main():
 cs=freeze();checks=0
 lines=['# خانواده‌های تازه با هر دو پارامتر بیرونی نامحدود','','هر سطرِ این جدول برای تمام m,k مثبت معتبر است. n مجموع اجزای افراز است. هر جزء r یعنی دور C_(2r). در هر مؤلفه b_i به c_i و c_(i+1) با پیمانهٔ همان مؤلفه متصل است.','','فرمول مشترک:','','```text','A_j=n(k+3+j)، برای 0<=j<m','B_i=beta_i','C_i=a_i*k+c_i','D=[d] + [delta+n*l : 0<=l<k-1]','```','','وقتی k=1، بخشِ تصاعدی D تهی است.','']
 for c in cs:
  assert certify(c)==c['proof'] and 'A_affine' not in c
  for m in range(1,18):
   for k in range(1,24):assert verify(m,k,c['parts'],sum(build(c,m,k),[]));checks+=1
  for m,k in [(1000,997),(997,1000),(1,1000),(1000,1)]:assert verify(m,k,c['parts'],sum(build(c,m,k),[]));checks+=1
  bad=json.loads(json.dumps(c));bad['C_affine'][0][1]+=1;assert certify(bad) is None
  n=sum(c['parts']);prefix=c.get('D_affine',[[0,d] for d in c.get('D_fixed',[])])
  assert len(prefix)==1 and prefix[0][0]==0
  starts=[c['D_start']-v if a==0 else 2*n+v-c['D_start'] for a,v in c['C_affine']]
  starts=sorted(starts,key=lambda a:(a-1)%n)
  F=[];H=[]
  for start in starts:
   r=(start-1)%n+1;u=(start-r)//n;F.extend(r+n*j for j in range(u));H.extend(r+n*j for j in range(u-1,3))
  lines+=['## نیم‌طول دورها: '+str(c['parts']),'','```text','beta = '+str(c['B_order']),'(a_i,c_i) = '+str(c['C_affine']),'d = '+str(prefix[0][1])+', delta = '+str(c['D_start']),'آغازهای تصاعد اختلاف، به‌ترتیب باقی‌مانده = '+str(starts),'F = '+str(sorted(F)),'H = '+str(sorted(H)),'```','']
 lines+=['## اثبات مشترکِ نامحدود بودن','','برای m=1، هر C پایین با بخشِ تصاعدیِ D اختلاف‌هایی با آغاز delta-c_i و گام n می‌دهد. هر C بالا با برعکس کردنِ ترتیبِ D، اختلاف‌هایی با آغاز 2n+c_i-delta و گام n می‌دهد. تعداد هر تصاعد k-1 است. آغازها تمام باقی‌مانده‌های ۱ تا n را یک بار دارند.','','اگر آغازِ مربوط به r برابر r+nu باشد، اعدادِ خارج از این تصاعد در بازهٔ کاملِ [1,n(k+3)] عبارت‌اند از ثابت‌های r+nj برای 0<=j<u و اعداد nk+(r+nj) برای u-1<=j<=2. اجتماعِ ثابت‌ها همان F و اجتماعِ ضرایبِ ثابتِ گروه دوم همان H در جدول است. اختلاف‌های AB، هسته و D استثنایی با تفریق مستقیمِ جدول، دقیقاً F و nk+H را می‌دهند؛ پس همراه با تصاعدها، هر عدد ۱ تا q دقیقاً یک بار ظاهر می‌شود.','','برخوردِ برچسب‌ها، کران‌ها و علامتِ تفریق‌ها با برابری‌ها و نابرابری‌های خطیِ همین فرمول‌ها بررسی شده‌اند؛ گواهیِ دقیق برای همهٔ k>=1 برقرار است، نه فقط برای نمونه‌های آزمایش‌شده. periodic_prefix.certify این هویت‌های متناهی و شرط‌های رأس‌ها را بدون جست‌وجو بررسی می‌کند.','','برای هر A_j تازه، چون مجموعهٔ B برابر [0,n-1] است، n اختلافِ متوالیِ بعدی پدید می‌آید. رأس‌های تازه بالاتر از برچسب‌های قبلی‌اند؛ بنابراین لمِ افزودن، تمام m مثبت را ثابت می‌کند.','','این جدول قضیه‌ای برای هسته‌های نوشته‌شده است؛ هسته‌های دیگرِ همان n خودبه‌خود پوشش نمی‌گیرند. روشِ کشف، پیشنهادِ گواهی با MILP و سپس اثباتِ دقیقِ مستقل بود؛ به PySR نسبت داده نمی‌شود.']
 (ROOT/'documents/proofs/PROOFS_FA_new_full_outer.md').write_text('\n'.join(lines),encoding='utf-8')
 out=dict(certificates=len(cs),checks=checks,corruptions_rejected=len(cs),failures=0,parts=[c['parts'] for c in cs],scope='Every positive m,k for the listed cores, not just a finite sample')
 (ROOT/'results'/'new_full_outer_validation.json').write_text(json.dumps(out,indent=2));print(out)
if __name__=='__main__':main()
