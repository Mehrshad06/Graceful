"""Write the reproducible research report and complete finite-case proof."""
from pathlib import Path
import csv
import json

ROOT=Path(__file__).resolve().parent

def main():
    triples=json.loads((ROOT/'triple_types.json').read_text(encoding='utf-8'))
    stress=json.loads((ROOT/'stress_results.json').read_text(encoding='utf-8'))
    verification=json.loads((ROOT/'verification.json').read_text(encoding='utf-8'))
    quartic=json.loads((ROOT/'quartic_results.json').read_text(encoding='utf-8'))
    n6=json.loads((ROOT/'quartic_n6.json').read_text(encoding='utf-8'))
    exhaustive=list(csv.DictReader((ROOT/'exhaustive.csv').open()))
    assert not stress['failures'] and all(int(row['failed_sizes'])==0 for row in exhaustive)
    assert verification['status']==quartic['status']==n6['status']=='PASS'
    table='| ردیف | اندازهٔ هفت خانه | تعداد انتخاب از هفت خانه | شمار سه همسایگی | اندازهٔ اجتماع | اندازهٔ انتخاب |\n|---|---|---|---|---|---|\n'
    for i,item in enumerate(triples['canonical_witnesses'],1):
        def tup(key): return '`('+','.join(map(str,item[key]))+')`'
        table+=f"| {i} | {tup('cells')} | {tup('selected')} | {tup('counts')} | {item['union']} | {item['selected_size']} |\n"
    proof=r'''# اثبات وجود مجموعهٔ نیمه‌اندازهٔ بدون شکاف در هر گراف ۴‌منتظم

این یک اثبات متناهی جدول‌محور است؛ به آزمون تصادفی یا فرض تحقق مستقل همسایه‌ها متکی نیست. جدول کامل ۲۳ حالت در همین فایل آمده است. کامل‌بودن حالت‌بندی با دو شمارش مستقل و صحیح روی اعداد صحیح نیز کنترل شده است. این متن ادعای تقدم تاریخی در ادبیات ندارد.

## قضیه

فرض کنید H گراف دوبخشی سادهٔ ۴‌منتظم با دو بخش n رأسی B,C باشد؛ پس n≥4. مجموعه‌ای T⊆C با |T|=⌊n/2⌋ وجود دارد که مقادیر |N_H(b)∩T| بدون شکاف‌اند. انتخاب در زمان چندجمله‌ای از همسایگی‌های خود H انجام می‌شود.

**توجه:** این قضیه فقط اندازهٔ ⌊n/2⌋ را اثبات می‌کند. اندازهٔ ⌊n/2⌋−1 در فرضیهٔ قوی‌ترِ کاربر، موضوع یک ادعای جداگانه است و اینجا برای همهٔ گراف‌های ۴‌منتظم اثبات نشده است. همین اندازهٔ اول برای نتیجهٔ درجهٔ n−4 کافی است.

## لم متناهی سه مجموعهٔ چهارتایی

سه مجموعهٔ متمایز X,Y,Z با اندازهٔ چهار را در نظر بگیرید که حداقل یک جفتشان اختلاف یک‌طرفه‌ای با اندازهٔ دست‌کم دو دارد. هفت خانهٔ ون به ترتیب زیر شماره‌گذاری می‌شوند:

1. فقط X؛ 2. فقط Y؛ 3. X∩Y خارج Z؛ 4. فقط Z؛ 5. X∩Z خارج Y؛ 6. Y∩Z خارج X؛ 7. X∩Y∩Z.

اندازهٔ خانه‌ها را (a,b,d,c,e,f,j) بنویسید. دقیقاً داریم

\[
a+d+e+j=b+d+f+j=c+e+f+j=4.
\]

با تغییر ترتیب X,Y,Z، هر حالت مجاز در دقیقاً یکی از ۲۳ ردیف جدول زیر نماینده دارد. ستون انتخاب مشخص می‌کند چند عضو واقعی از هر خانه برداریم؛ شمار اشتراک سه مجموعه، با ترتیبی، ۱،۲،۳ خواهد شد.

در همهٔ ردیف‌ها به‌جز ردیف ۲۱، اگر u=|X∪Y∪Z| باشد، اندازهٔ انتخاب برابر ⌊u/2⌋ است. در ردیف ۲۱ اندازهٔ اجتماع ۱۰ و اندازهٔ انتخاب چهار است.

### چرا جدول کامل است؟

هر چهار عدد j,d,e,f در {0,1,2,3,4} است. سه عدد باقی‌مانده الزاماً

\[
a=4-j-d-e,\quad b=4-j-d-f,\quad c=4-j-e-f
\]

هستند. حذف مقادیر منفی، دقیقاً ۸۱ هفت‌تایی مرتب می‌دهد. شرط متمایزبودن سه مجموعه و وجود یک جفت با اختلاف حداقل دو را اعمال کنید و هفت‌تایی‌های حاصل را تحت شش جایگشت X,Y,Z یکی کنید؛ دقیقاً ۲۳ ردیف زیر باقی می‌ماند. این یک حالت‌بندی محدود با حدود صریح است، نه نمونه‌گیری. ستون انتخاب در هر ردیف مستقیماً بررسی می‌شود: هر مؤلفه بین صفر و اندازهٔ خانه است و جمع مؤلفه‌های مربوط به هر مجموعه، یکی از ۱،۲،۳ است.

برای بازبینی مستقل، برنامهٔ دوم به‌جای این معادلات، X={0,1,2,3} و Y با تمام اندازه‌های اشتراک ۰ تا ۴ را ثابت می‌کند و تمام مجموعه‌های چهارتایی Z از یک مجموعهٔ ۱۲ عضوی را می‌سازد. هر سه مجموعهٔ چهارتایی را می‌توان با تغییر نام عناصر در این فهرست قرار داد، زیرا اندازهٔ اجتماع حداکثر ۱۲ است. این شمارش نیز همان ۸۱ نوع مرتب و ۲۳ نوع مربوط را می‌دهد. جزئیات کامل در `triple_types.py` و `quartic_construct.py` موجود است.

TABLE_PLACEHOLDER

## اثبات قضیه

**حالت ۱: هر دو همسایگی حداکثر در یک عضو اختلاف یک‌طرفه دارند.** برای هر T، از برابری اندازهٔ همسایگی‌ها نتیجه می‌شود اختلاف دو شمار اشتراک حداکثر یک است. بنابراین هر T به اندازهٔ لازم بدون شکاف است. این حالت n=4 و n=5 را نیز پوشش می‌دهد.

**حالت ۲: جفتی U,V با |U\V|≥2 وجود دارد، ولی فقط دو همسایگی متمایز داریم.** اگر U∩V ناتهی باشد، رأس مشترک درجهٔ n دارد؛ پس n=4، که دو همسایگی چهارتایی متمایز را ناممکن می‌کند. بنابراین U,V مجزا هستند. هر کدام دقیقاً چهار بار تکرار می‌شوند تا درجهٔ ستون‌ها چهار شود، و هیچ ستون دیگری نمی‌تواند وجود داشته باشد. پس n=8 و H دو مؤلفهٔ K₄,₄ دارد. دو عضو از U و دو عضو از V برای T بردارید. همهٔ شمارها دو هستند.

**حالت ۳: علاوه بر U,V، همسایگی سومی W هم وجود دارد.** لم جدول را روی U,V,W اعمال کنید. در یک ردیف عادی، انتخاب داخلی T₀ اندازهٔ ⌊u/2⌋ دارد. با افزودن رأس‌های بیرون اجتماع، اندازه را به ⌊n/2⌋ برسانید. ظرفیت کافی است، زیرا

\[
0\le \lfloor n/2\rfloor-\lfloor u/2\rfloor\le n-u.
\]

این افزودن هیچ‌یک از سه شمار ۱،۲،۳ را تغییر نمی‌دهد. همهٔ شمارهای دیگر در {0,1,2,3,4} قرار دارند، بنابراین وجود هم‌زمان ۱،۲،۳ نبود شکاف را تضمین می‌کند.

**ردیف استثنایی ۲۱.** در این ردیف، U,V,W یک عضو مشترک دارند و خارج آن، سه مجموعهٔ سه‌عضویِ مجزا هستند؛ اجتماع اندازهٔ ۱۰ دارد. اگر n≥11 باشد، انتخاب چهارتایی جدول را با ⌊n/2⌋−4 عضو بیرون اجتماع کامل کنید. این تعداد مجاز است، چون

\[
0\le \lfloor n/2\rfloor-4\le n-10\qquad(n\ge11).
\]

اگر n=10 باشد، عضو مشترک فقط چهار همسایه در B دارد. پس یک همسایگی W′ وجود دارد که آن عضو را ندارد. U,V,W′ متمایزند، |U\V|=3 است و اشتراک سه‌تایی خالی است؛ بنابراین این سه مجموعه نمی‌توانند از نوع استثنایی باشند. جدول عادی روی آن‌ها جواب می‌دهد. برای n<10 نیز اجتماع ده‌عضوی ممکن نیست. همهٔ حالت‌ها پوشش داده شد. □

## نتیجهٔ قطعی برای درجهٔ n−4

اگر G درجهٔ n−4 داشته باشد، H=Kₙ,ₙ−G چهارمنتظم است. T را با قضیه بسازید.

- n زوج: r=p=n/2. میانگین e_H(S,T) برای |S|=p برابر n است. لم بدون‌شکاف، S با دقیقاً n یال می‌دهد. بنابراین (u,v,Δ_H)=(0,0,0) و با Δ_G=−uv−Δ_H سطر P حاصل می‌شود.
- n فرد: r=(n−1)/2 و p=(n+1)/2. میانگین برابر n−1/n است و سقف آن n است. باز S با دقیقاً n یال داریم؛ پس (u,v,Δ_H)=(1,−1,0) و روی G سطر Q با η=1 حاصل می‌شود.

هر دو سطر برای پایه‌های 22،12،11 و نیز 21 تکمیل بیرونی دارند. افزودن جفت برچسب‌های مخالف در A,D تمام m,k مثبت را می‌پوشاند. هیچ‌یک از خانواده‌های ممنوع I و II در t=n−4 رخ نمی‌دهد: در I، زوج‌بودن n باعث زوج‌بودن t می‌شود؛ در II، فردبودن n باعث فردبودن t می‌شود. در نتیجه **برای هر n≥4، هر اتصال‌دهندهٔ ثابت (n−4)-منتظم و تمام m,k≥1، گراف علا کوردیال است.** □

## ساخت برچسب‌ها

T را با جدول و S را با مسیر جمع‌های بدون شکاف یا برنامه‌ریزی پویا پیدا کنید. S و T رأس‌های یکِ B و C هستند. برای n زوج، روی A,D اختلاف‌های (x,y) را به ترتیب پایه‌های 22،12،11،21 برابر (0,0)،(1,0)،(1,−1)،(0,1) بگیرید. برای n فرد، به‌ترتیب (0,0)،(1,0)،(1,−1)،(0,−1) بگیرید. این‌ها دقیقاً سطرهای P و Q با η=1 هستند. سپس در هر بخش بیرونی به تعداد لازم جفت صفر–یک اضافه کنید.
'''.replace('TABLE_PLACEHOLDER',table)
    (ROOT/'proof_quartic_no_gap_fa.md').write_text(proof,encoding='utf-8')
    reduction=r'''# No-gap reduction and circulant connectors: complete proofs

All graphs here are simple and bipartite, with n vertices on each side and constant degree t, 0≤t≤n. The outer sizes m,k are positive. Write p=|B₁|, r=|C₁|, h=e(B₁,C₁), u=2p−n, v=2r−n and g=Δ_G=2t(p+r)−4h−nt. The convention is Δ=E₁−E₀.

## Interval lemma

Fix T⊆C, |T|=r, and sort a_i=|N(b_i)∩T| in nondecreasing order. Assume a_{i+1}−a_i≤1.

1. The minimum p-subset sum is a₁+⋯+a_p and the maximum is a_{n−p+1}+⋯+a_n.
2. Move the index set {1,…,p} to {n−p+1,…,n} by increasing one index by one whenever its successor is unoccupied, moving rightmost indices first.
3. Each move changes the sum by zero or one, so every integer between the two extremes occurs. The cases p=0,n are singletons.
4. The average over uniformly chosen p-subsets is (p/n)∑a_i=prt/n, using column regularity.
5. The integer interval therefore contains both floor(prt/n) and ceil(prt/n). □

Complementation preserves the hypothesis: a'_i=r−a_i. Its ordered support is the reverse reflection of the old support, so its consecutive gaps are identical.

## The five parity cases

In the following table, T must be no-gap at the displayed size r. The target h is guaranteed by the interval lemma.

| Condition | Row | p | r | Target h | Reason |
|---|---|---|---|---|---|
| n even, 4 divides nt | P | n/2 | n/2 | nt/4 | exact mean |
| n≡2 mod 4, t odd | R | n/2 | n/2−1 | t(n−2)/4 | exact mean |
| n odd, t odd | Q | (n+1)/2 | (n−1)/2 | (nt−η)/4 | floor if nt≡1, ceil if nt≡3 mod 4; η=1 or −1 respectively |
| n odd, t≡2 mod 4 | S | (n−1)/2 | (n−1)/2 | (t(n−2)+2)/4 | ceil of mean |
| n odd, 4 divides t | T | (n+1)/2 | (n−1)/2 | nt/4 | ceil of mean (also exact if t=0) |

For Q and T the mean is nt/4−t/(4n); for S it is t(n−2)/4+t/(4n). The bounds 0≤t≤n justify all floor/ceiling claims, including t=0,n. Substitution gives respectively (u,v,g)=(0,0,0),(0,−2,0),(1,−1,η),(−1,−1,−2),(1,−1,0).

The outer completions are those of Lemma 3.5. For base 21, P,Q,S,T use (x,y)=(0,1),(0,−η),(0,1),(0,1), respectively. Row R needs the reflected construction on Gᵀ. Consequently, a hypothesis only about the C-side of one particular connector does not by itself prove base 21 in case R. A hypothesis for every regular bipartite graph automatically also applies to Gᵀ.

The omitted base 11 entries in R,T are exactly Families I,II. In every other case, add opposite-label pairs in the outer parts to obtain all positive m,k. Thus no-gap existence for the relevant sizes on both orientations proves the full two-family classification. It is a sufficient reduction; no claim of necessity for cordiality is made.

## Complete theorem for circulant connectors

Let B=C=ℤ_n and join b_i to c_{i+d} for d in any fixed difference set D⊆ℤ_n. Then, for all positive m,k, Ala(m,G,k) is non-cordial exactly in the two families already proved in Propositions 3.6 and 3.7.

**Proof.** For any required r choose T={0,…,r−1}. The count a_i is |(i+D)∩T|=|D∩(T−i)|. Consecutive cyclic intervals T−i and T−i−1 lose one point and gain one, so |a_{i+1}−a_i|≤1, including the wraparound. A cyclic walk of integers with unit-or-zero steps visits every integer between its minimum and maximum. Hence the sorted row counts have no gap. The transpose is circulant with difference set −D, so the same reasoning supplies the reflected R case. Apply the five-case table and add outer opposite-label pairs. The two obstruction proofs apply to these graphs as well, completing necessity and sufficiency. n=1 is immediate or follows from the same formulas; a negative subset size is never requested. □

More generally, any connector for which the required sets admit a connected ordering of row counts with successive differences at most one satisfies the same sufficient reduction, provided the reflected R case is also available. This is a conditional statement, not an assertion that all connectors possess such an ordering.

The quartic no-gap proof and the new universal degree n−4 theorem are given in proof_quartic_no_gap_fa.md. Their finite-case table was independently checked by two enumerations. No claim of a universal no-gap theorem for arbitrary degree is made.
'''
    (ROOT/'proof_reduction_and_circulant_en.md').write_text(reduction,encoding='utf-8')
    totals={n:sum(int(row['labeled_matrices']) for row in exhaustive if int(row['n'])==n) for n in range(1,7)}
    counts_table='| n | تمام ماتریس‌های منظم برچسب‌دار، مجموع درجات | شکستِ وجود T |\n|---|---:|---:|\n'
    for n,total in totals.items(): counts_table+=f'| {n} | {total:,} | 0 |\n'
    report=r'''# گزارش حمله به حدس ۴.۱ با روش بدون شکاف

## نتیجهٔ روشن

**اثبات عمومی برای همهٔ درجات به دست نیامد؛ حدس کلی هنوز باز است.** در مقابل، نتایج کامل زیر به دست آمد:

1. برای هر گراف دوبخشی ساده و ثابت ۴‌منتظم، یک مجموعهٔ بدون شکاف با اندازهٔ ⌊n/2⌋ وجود دارد؛ اثبات کامل یک حالت‌بندی متناهی ۲۳ردیفی است.
2. از این قضیه، درجهٔ **t=n−4 برای هر اتصال‌دهندهٔ ثابت و تمام m,k مثبت** به‌طور کامل کوردیال است.
3. برای **تمام اتصال‌دهنده‌های چرخشی، در همهٔ درجات**، طبقه‌بندی دقیق دو خانوادهٔ ممنوع ثابت شد.

برای فرضیهٔ قوی‌ترِ وجود T در هر دو اندازهٔ خواسته‌شده و برای t دلخواه، هیچ مثال نقضی در آزمون‌ها پیدا نشد؛ این جمله اثبات عمومی نیست. در درجهٔ چهار نیز اثبات نظریِ ارائه‌شده فقط اندازهٔ ⌊n/2⌋ را پوشش می‌دهد، که برای نتیجهٔ n−4 کافی است.

نسخهٔ مقالهٔ v3 در این مرحله تغییر نکرده است. این پوشه یک خروجی پژوهشی مستقل برای بررسی و سپس انتقال کنترل‌شده به مقاله است؛ بازبینی تخصصی انسانی پیش از ارسال مقاله همچنان مفید است. ادعای تازگی تاریخی یا بسته‌شدن مسئله در کل ادبیات نمی‌کنیم.

## ۱. کنترل دقیق لم اولیه

لم پنج‌خطی درست است: با مرتب‌کردن شمارها، انتخاب p شاخص نخست را با جابه‌جایی‌های مجاز یک‌خانه‌ای به p شاخص آخر تبدیل کنید. هر گام جمع را صفر یا یک زیاد می‌کند، پس همهٔ اعداد صحیح بین کمینه و بیشینه حاصل می‌شوند. میانگین جمع‌ها برابر prt/n است و کف و سقف آن در همین بازه‌اند. انتخاب‌های p=0,n نیز تک‌عضوی‌اند.

متمم دوبخشی هم دقیقاً همان شکاف‌ها را دارد، چون شمارهای جدید r−r_b هستند. هیچ فرضی دربارهٔ استقلال همسایگی‌ها لازم نیست.

### تطبیق با پنج سطر مقاله

| شرط | سطر | p | r | h هدف |
|---|---|---|---|---|
| n زوج و 4∣nt | P | n/2 | n/2 | nt/4 |
| n≡2 (mod 4)، t فرد | R | n/2 | n/2−1 | t(n−2)/4 |
| n فرد، t فرد | Q | (n+1)/2 | (n−1)/2 | (nt−η)/4؛ η=1 برای nt≡1 و η=−1 برای nt≡3 |
| n فرد، t≡2 (mod 4) | S | (n−1)/2 | (n−1)/2 | (t(n−2)+2)/4 |
| n فرد، 4∣t | T | (n+1)/2 | (n−1)/2 | nt/4 |

در P و R هدف خودِ میانگین است؛ در Q کف یا سقف مناسب، و در S و T سقف میانگین است. شرح جبری کامل در `proof_reduction_and_circulant_en.md` آمده است. برای n=1 اندازهٔ منفی کنار گذاشته می‌شود و تنها r=0 مطرح است.

**دقت جهت:** در سطر R برای پایهٔ 21، ساخت منعکس‌شده روی Gᵀ لازم است. وجود T فقط روی سمت C یک گراف خاص، به‌تنهایی این گام را اثبات نمی‌کند. اگر فرضیه برای همهٔ گراف‌های منظم برقرار باشد، روی ترانهاده نیز برقرار است. در قضیهٔ چرخشی، ترانهاده هم چرخشی است و این مسئله کاملاً حل می‌شود. در درجهٔ n−4 فقط P,Q استفاده می‌شوند، بنابراین این نگرانی اصلاً پیش نمی‌آید.

## ۲. آزمون جامع و فشار محاسباتی

### تمام ماتریس‌های منظم تا n=6

اسکریپت C++ تمام ماتریس‌های دودویی مرتب با مجموع سطر و ستون برابر t را بدون حذف همریختی تولید می‌کند. هر سطر از تمام کلمات وزن t انتخاب می‌شود؛ هر پیشوندی که نتواند مجموع نهایی ستون را بسازد حذف می‌شود. در نتیجه هر ماتریس مجاز دقیقاً یک‌بار دیده می‌شود. برای هر ماتریس، وجود T در هر دو اندازهٔ معتبر با شمارش تمام زیرمجموعه‌ها بررسی می‌شود. شکست گزارش‌شده صفر است.

EXHAUSTIVE_TABLE

جمع: **EXHAUSTIVE_TOTAL ماتریس**. برای n≤5، شمارش مستقل پایتون نیز همان تعدادها و همان نتیجه را به دست آورد. نتیجهٔ تفصیلی هر درجه در `exhaustive.csv` است.

### طرح‌ها، گراف‌های ناهمبند و نمونه‌های تصادفی

در مجموع **STRESS_TOTAL گراف** شامل **RANDOM_TOTAL نمونهٔ تصادفی** تست شدند؛ برای هر n=8..20 و هر 4≤t≤n−4، چهل نمونه تولید شد. این نمونه‌ها با جابه‌جایی دو یال، درجه‌ها را دقیقاً حفظ می‌کنند. توزیع یکنواخت نیست و ادعای ناهمریخت‌بودن یا استقلال آماری نمونه‌ها نداریم. ماتریس کامل هر ورودی و Tهای شاهد در `stress_results.json` ذخیره شده‌اند.

آزمون‌های ساختاری شامل صفحهٔ فانو و متممش، PG(2,3) و متممش، طرح‌های (11,5,2)،(11,6,3)،(15,7,3)،(15,8,4)، ابرمکعب‌های Q₂ تا Q₆، اجتماع بلوک‌های کامل یا چرخشیِ هم‌درجه و blow-up گراف‌های دوبخشی هستند. پارامترهای وقوع و تعداد اشتراک جفت ردیف‌های طرح‌ها با محاسبه کنترل شدند. برای n=7..16، بلوک‌های ناهمبند هم‌درجه با اندازه‌های متفاوت آزموده شدند. اجتماع مؤلفه‌های دارای درجات متفاوت، گراف t-منتظم نمی‌سازد و عمداً چنین ورودی نامعتبری استفاده نشد.

هیچ مثال نقضی برای وجود T در دو اندازه پیدا نشد. هر انتخاب شاهد با حساب مستقل مجدداً بررسی شد: **INTERVALS طیف جمع با اندازهٔ ثابت** و **DIRECT_WITNESSES برچسب‌گذاری پایه** مستقیماً کنترل شدند. در تمام این موارد، متمم نیز دقیقاً با همان T بدون شکاف بود. یک آزمون مستقل روی **CIRCULANTS مجموعهٔ اختلاف چرخشی**، یعنی تمام انتخاب‌های اختلاف برای n≤14، نیز موفق بود.

### کنترل اثبات جدید درجهٔ چهار و متمم آن

کامل‌بودن جدول ون به دو روش مستقل کنترل شد: معادلات هفت خانه و شمارش سه مجموعهٔ واقعی روی دوازده عنصر. هر دو دقیقاً ۸۱ نوع مرتب و ۲۳ نوع مربوط تا جایگشت ردیف‌ها دادند. همهٔ انتخاب‌های جدول با حساب صحیح بررسی شدند.

ساخت صریح روی **QUARTIC_GRAPHS ورودی** شامل تمام ماتریس‌های چهارمنتظم n=4,5، تمام ۲۲ نمایندهٔ پیشین تا n=7، نمونه‌های همبند و ناهمبند و نمونه‌های تصادفی تا n=100 اجرا شد. **QUARTIC_WITNESSES شاهد پایه برای متمم‌ها** مستقیماً روی یال‌ها بازشماری شد. هر چهار شاخهٔ برهان، از جمله ترمیم استثنای n=10، واقعاً اجرا شدند. این تعداد شامل تکرار بعضی گراف‌ها در مجموعه‌های آزمون مختلف است و تعداد همریختی‌ها نیست.

افزون بر این، ساخت جدید روی **تمام ۶۷٬۹۵۰ ماتریس چهارمنتظم برچسب‌دار n=6** اجرا شد؛ **۲۷۱٬۸۰۰ شاهد متمم** در چهار پایه بازشماری شد و مغایرت صفر بود. خلاصه و هش ترتیبی شاهدها در `quartic_n6.json` آمده است. این آزمون‌ها برهان متناهی و استدلال ظرفیت را کنترل می‌کنند؛ جایگزین آن‌ها نیستند.

## ۳. چرا چند روش ساده، به‌تنهایی اثبات عمومی نیستند؟

### مثال مشخص صفحهٔ فانو

در فانو، T را یک خط سه‌عضوی بگیرید. شمارهای هفت ردیف به ترتیب بازنام‌گذاری برابر (3,1,1,1,1,1,1) است. حمایت {1,3} شکاف دارد. برای |S|=4 فقط جمع‌های ۴ و ۶ ممکن است، درحالی‌که سطر Q به h*=5 نیاز دارد. پس برای یک T دلخواه، نه رسیدن به میانگین تضمین است و نه حتی رسیدن به هدف میانی.

بااین‌حال این **مثال نقض وجود T بدون شکاف نیست**: یک سه‌تایی غیرخطی، شمارهای (2,2,2,1,1,1,0) می‌دهد که بدون شکاف‌اند و هدف را می‌سازند.

برای هر سه‌تایی T در فانو، مجموع مربع شمارها دقیقاً ۱۵ و دامنهٔ max−min دقیقاً ۲ است. بنابراین انتخاب خط هم یک کمینهٔ سراسری برای هر دو تابع است، با وجود شکاف و شکست h*. کمینه‌کردن این دو تابع بدون قاعدهٔ تکمیلی برای انتخاب بین کمینه‌ها، اثبات مطلوب را نمی‌دهد. تمام ۳۵ سه‌تایی و شمارهای واقعی در `verification.json` ثبت شده‌اند.

همچنین می‌توان از یک T دو‌عضویِ بدون شکاف، با افزودن رأس سومِ همان خط، به انتخاب شکاف‌دار رسید. پس «هر افزودن یا هر جابه‌جایی، خاصیت را حفظ می‌کند» غلط است؛ این مثال وجودِ یک راهبرد هوشمندانهٔ دیگر را رد نمی‌کند.

تجزیه به تطابق‌ها نیز به‌خودی‌خود کافی نیست: هر تطابق شمارهای صفر و یک دارد، ولی جمع سطر‌به‌سطر چند شمار بدون شکاف ممکن است شکاف بسازد؛ همان انتخاب خط در گراف وقوع فانو این نکته را نشان می‌دهد. اثبات استقرایی باید انتخاب مشترک T را کنترل کند، نه اینکه در هر تطابق T جداگانه بگیرد.

روش احتمالی در این مرحله فقط برای پیدا کردن شاهد به کار رفت. هیچ کران احتمالاتیِ یکنواختی برای همهٔ ماتریس‌های ثابت که احتمال موفقیت را مثبت ثابت کند به دست نیامد. شکست روش‌های ساده، اثباتِ ناممکن‌بودن روش‌های قوی‌تر یا نادرست‌بودن حدس نیست.

## ۴. نتایج اثباتی و پوشش جدید

اثبات کامل درجهٔ چهار و n−4، همراه تمام ۲۳ ردیف و حالت‌های n=4,5,8,10، در `proof_quartic_no_gap_fa.md` آمده است. وجود ۱،۲،۳ میان شمارهای ردیف، تمام شکاف‌های ممکن درجهٔ چهار را می‌بندد. استثنای n=10 با درجهٔ واقعی ستون مشترک حل می‌شود؛ هیچ همسایه‌ای مستقل یا فرضی انتخاب نمی‌شود. حالت دو مؤلفهٔ K₄,₄ نیز جدا پوشش داده شده است.

برای اتصال‌دهندهٔ چرخشی با مجموعهٔ اختلاف دلخواه D، T یک بازهٔ متوالی است. با حرکت ردیف، بازهٔ ترجمه‌شده فقط یک عضو از دست می‌دهد و یک عضو می‌گیرد؛ پس شمارها در ترتیب دوری با گام حداکثر یک تغییر می‌کنند. بنابراین بدون شکاف‌اند. این اثبات برای تمام درجات و تمام اندازه‌های T درست است، نه فقط نمونه‌های آزموده‌شده. ترانهاده نیز با اختلاف‌های −D چرخشی است. طبقه‌بندی دقیق برای همهٔ m,n,k,t در این خانواده نتیجه می‌شود.

### جدول وضعیت برای اتصال‌دهندهٔ دلخواه ثابت

فرض‌ها: m,n,k≥1، گراف ساده، 0≤t≤n. خانوادهٔ I: m,k,t فرد و n≡2 (mod 4). خانوادهٔ II: m,n,k فرد و 4∣t.

| دامنه | وضعیت | دلیل |
|---|---|---|
| هر درجه، خانوادهٔ I یا II | غیرکوردیال، اثبات کامل | موانع پاریتی نسخهٔ v3 |
| t در D′ₙ و بیرون دو خانواده | کوردیال، اثبات کامل | قضایای v3 به‌اضافه نتیجهٔ جدید n−4 |
| هر n≤9 و هر درجهٔ مجاز، بیرون دو خانواده | کوردیال، اثبات کامل | D′ₙ همهٔ درجات را می‌پوشاند |
| n≥10، 5≤t≤n−5، بیرون دو خانواده | هنوز اثبات عمومی نداریم | فرضیهٔ وجود T مناسب یا یک شرط ضعیف‌تر هنوز اثبات نشده |
| هر درجه، اتصال‌دهندهٔ چرخشی، بیرون دو خانواده | کوردیال، اثبات کامل | قضیهٔ بازهٔ دوری در این گزارش |

در این جدول

\[
\mathcal D'_n=\{0,1,2,3,4,n-4,n-3,n-2,n-1,n\}\cap[0,n].
\]

تفکیک بازهٔ باز بر حسب بیرونی‌ها: اگر حداقل یکی از m,k زوج باشد، در n≥10 و 5≤t≤n−5 همچنان سؤال وجود شاهد باز است. اگر هر دو فرد باشند، ابتدا دو خانوادهٔ ممنوع را کنار بگذارید؛ تمام حالت‌های باقیمانده در همین بازه نیز هنوز اثبات عمومی ندارند. برای n زوج، خانوادهٔ II رخ نمی‌دهد و خانوادهٔ I فقط n≡2 (mod 4)، t فرد است. برای n فرد، خانوادهٔ I رخ نمی‌دهد و خانوادهٔ II فقط 4∣t است. این تفکیک تمام پارامترها را پوشش می‌دهد.

کوچک‌ترین درجهٔ باقی‌مانده n=10,t=5 است. در آن، پایهٔ 11 عضو خانوادهٔ I و غیرکوردیال است؛ مثبت‌بودن پایه‌های 22،12،21 برای هر گراف ثابت هنوز در قضیهٔ عمومی اثبات نشده، هرچند در نمونه‌های این گزارش شاهد دارد.

## ۵. فایل‌ها و بازتولید

- `proof_quartic_no_gap_fa.md`: اثبات کامل جدول‌محور و نتیجهٔ n−4 با ساخت برچسب‌ها.
- `proof_reduction_and_circulant_en.md`: لم پنج‌خطی، پنج حالت و اثبات کامل چرخشی به انگلیسی.
- `exhaustive.cpp` و `exhaustive.csv`: شمارش جامع تا n=6.
- `search.py` و `stress_results.json`: آزمون‌های فشار، همهٔ ماتریس‌ها و Tهای شاهد.
- `verify.py` و `verification.json`: کنترل مستقل طیف‌ها، شاهدها، چرخشی‌ها و مانع فانو.
- `triple_types.py` و `triple_types.json`: جدول کامل نوع‌های ون و انتخاب‌های صریح.
- `quartic_construct.py`: ساخت قطعی T و شمارش مستقل کامل‌بودن جدول.
- `verify_quartic.py` و `quartic_results.json`: کنترل مستقیم نتیجهٔ n−4.
- `verify_n6.py` و `quartic_n6.json`: بررسی جامع ساخت جدید در n=6.
- `make_reports.py`: تولید همین گزارش از نتایج کنترل‌شده.

اجرا از همین پوشه: ابتدا `g++ -std=c++20 -O3 exhaustive.cpp -o exhaustive.exe` و سپس `./exhaustive.exe > exhaustive.csv`. بعد به‌ترتیب `py search.py`، `py triple_types.py`، `py verify.py`، `py verify_quartic.py`، `py verify_n6.py` و `py make_reports.py`. کتابخانهٔ استاندارد پایتون برای همهٔ این کدهای جدید کافی است. `verify_quartic.py` برای افزودن نمونه‌های قبلی، JSON ثبت‌شدهٔ v3 را می‌خواند. کدهای جدید هیچ نمونه‌ای را از بیرون شبکه دریافت نمی‌کنند. محاسبات شاخه‌ای و دقیق روی CPU انجام شدند؛ شتاب‌دهی GPU برای این پیاده‌سازی‌ها مزیت عملی ندارد.

گزارش فقط نتایج واقعاً اثبات‌شده را قضیه می‌نامد. نبود مثال نقض در آزمون‌های سنگین، مجوز حذف حدس عمومی از مقاله نیست.
'''
    replacements={'EXHAUSTIVE_TABLE':counts_table,'EXHAUSTIVE_TOTAL':f'{sum(totals.values()):,}',
        'STRESS_TOTAL':str(stress['graphs']),'RANDOM_TOTAL':str(sum(x['name'].startswith('random_') for x in stress['records'])),
        'INTERVALS':str(verification['counters']['exact_interval_spectra']),
        'DIRECT_WITNESSES':str(verification['counters']['direct_witnesses']),
        'CIRCULANTS':str(verification['circulant_difference_sets']),
        'QUARTIC_GRAPHS':str(quartic['graphs']),
        'QUARTIC_WITNESSES':str(quartic['counts']['complement_witnesses'])}
    for key,value in replacements.items(): report=report.replace(key,value)
    (ROOT/'report_fa.md').write_text(report,encoding='utf-8')
    print('Wrote report_fa.md and two complete proof documents.')

if __name__=='__main__': main()
