در این بخش، روابط لازم برای انتخاب برچسب‌ها و روش مبادلهٔ یال با حفظ اختلاف‌ها آمده است. موانع حسابی این قسمت، عمدتاً موانع یک قالب مشخص‌اند و نباید غیرگریسفول بودن خود گراف خوانده شوند.

## متن کامل اثبات: PROOFS_FA_moment_guidance

# رابطهٔ جمعِ اختلاف‌ها و هدایتِ فرمول‌های جدید

این سند یک شرطِ لازم برای یک قالبِ مشخص را ثابت می‌کند. شرط به‌تنهایی گریسفول بودن یا وجودِ هستهٔ مناسب را ثابت نمی‌کند؛ پس از انتخابِ برچسب‌ها، گواهیِ کاملِ اختلاف‌ها همچنان لازم است.

## قالب

فرض کنید n زوج است و در بذرِ m=1 داریم:

```text
A=n(k+3)، B={0,...,n-1}
D=[n+1]+[2n+1+n*l : 0<=l<k-1].
```

از Cها، تعداد L رأس برچسبِ ثابت در [n,2n] دارند و بقیه برچسبِ nk+c با c>1 دارند. برچسب n+1 در C مجاز نیست، چون با D برخورد می‌کند. مجموعِ Cهای ثابت را S_L و مجموعِ ثابتِ c در Cهای بالا را S_H بنامید. همچنین tau=1 اگر برچسبِ ثابت n در C باشد و tau=0 در غیر این صورت.

## محاسبهٔ مجموع‌ها

همهٔ Cها از همهٔ Bها بزرگ‌ترند. چون درجهٔ هر رأس در هسته ۲ است، مجموعِ اختلاف‌های هسته برابر است با:

```text
2n(n-L)k + 2(S_L+S_H)-n(n-1).
```

مجموعِ اختلاف‌های AB برابر n^2*k+(5n^2+n)/2 است. مجموعِ اختلاف‌های متصل به D استثنایی برابر:

```text
n(n-L)k + S_L+S_H-n(n+1)+2*tau.
```

علتِ جملهٔ آخر این است که تنها C ثابتِ پایین‌تر از D استثنایی، در صورت وجود، n است؛ قدرمطلقِ اختلافِ آن یک اصلاحِ ۲تایی به جمعِ علامت‌دار اضافه می‌کند.

برای بخشِ تصاعدی D، مجموعِ اختلاف‌های یک C ثابتِ x برابر است با (k-1)(2n+1-x)+n(k-1)(k-2)/2. برای یک C بالا با برچسب nk+c، مجموع برابر است با (k-1)(nk+c-2n-1)-n(k-1)(k-2)/2.

اگر فرمول برای تمام k گریسفول باشد، مجموعِ همهٔ این عبارت‌ها باید با q(q+1)/2، برای q=n(k+3)، به‌صورت همانیِ چندجمله‌ای برابر باشد. مقایسهٔ ضریبِ k و جملهٔ ثابت، به‌ترتیب می‌دهد:

```text
S_H-S_L = n^2/2+nL-2L+3n/2
4S_L+2S_H-2L(n+1)+2*tau = 3n^2.
```

با حذف S_H نتیجه می‌شود:

```text
3S_L = n^2-3n/2+3L-tau.
```

چون n زوج است، 3n/2 بر ۳ بخش‌پذیر است؛ بنابراین tau با n^2 پیمانهٔ ۳ برابر است. در این قالب، اگر n بر ۳ بخش‌پذیر باشد، C ثابتِ n نباید انتخاب شود؛ در غیر این صورت باید انتخاب شود. این نتیجه از مجموعِ اختلاف‌هاست و به نوعِ افرازِ هسته وابسته نیست.

## کاهشِ انتخابِ Cهای ثابت

برای n=4L، اگر تعدادِ Cهای ثابت را همان L انتخاب کنیم و برچسبشان n+v باشد، رابطهٔ بالا به شکل زیر درمی‌آید:

```text
sum(v)=(4L^2-3L-tau)/3.
```

علاوه بر متمایز بودنِ vها و حذفِ v=1، باید از تکرارِ اختلاف‌ها جلوگیری شود. برای دو offset مثبت v,w>=2، اگر v+w=n+2 باشد، اختلافِ یکی از Cها با D استثنایی و اختلافِ دیگری با نخستین D تصاعدی برابر می‌شوند؛ پس چنین جفتی نامجاز است. وقتی tau=1 است، offsetهای ۲ و n نیز تکرارِ اختلاف ایجاد می‌کنند و حذف می‌شوند.

این قیود، انتخابِ مجموعهٔ C پایین را به مسئله‌ای کوچک و مستقل از m,k کاهش می‌دهند. سپس انتخابِ C بالا و اتصالِ هسته با گواهیِ کامل بررسی می‌شود. `moment_low_set_synthesis.py` همین روش را پیاده می‌کند. نه وجودِ عمومیِ مجموعهٔ مناسب و نه وجودِ عمومیِ اتصالِ مناسب از این شرط‌ها به‌تنهایی ثابت نشده است.

## شمارِ Cهای بالاییِ کوچک و بزرگ

در همین قالبِ m=1، ثابتِ c در C بالا بین ۲ و 3n-1 است؛ c=3n با A برخورد می‌کند. آغازِ تصاعدِ اختلافِ آن c-1 است، پس اندیسِ آغاز u فقط ۰، ۱ یا ۲ است. a را شمارِ Cهای بالا با u=0 و b را شمارِ آن‌ها با u=2 بگیرید. مجموعِ اندیس‌های آغاز، یعنی تعدادِ اختلاف‌های ثابتِ مکمل، باید 3L باشد: دو اختلافِ هسته و یک اختلافِ D استثنایی برای هر C ثابت. سهمِ Cهای ثابت در این مجموع tau و سهمِ Cهای بالا n-L-a+b است. پس:

```text
a-b=n-4L+tau.
```

همچنین هر C ثابتِ غیر از n، یک ثابتِ منفی در گروهِ اختلاف‌های nk+h لازم دارد. برچسب‌های بالاییِ u>=1 و AB نمی‌توانند آن را بسازند. یالِ استثناییِ هر C بالاییِ u=0 فقط حفرهٔ مربوط به باقی‌ماندهٔ خودش را پر می‌کند؛ بنابراین این L-tau حفرهٔ دیگر را یال‌های هستهٔ Cهای بالاییِ u=0 باید پر کنند. هرکدام فقط دو یال دارند، پس:

```text
a>=ceil((L-tau)/2).
```

برای انتخابِ L=n/4، نتیجه a-b=tau است و بنابراین a حداقلِ max(tau,ceil((L-tau)/2)) را دارد. این هم شرط لازم است، نه تضمینِ وجودِ اتصال. از این رابطه روشن می‌شود چرا نگه داشتنِ تنها یک C بالاییِ کوچک، با رشد n کافی نیست؛ قالب باید اجازهٔ افزایشِ تعدادِ گروه‌های کوچک و بزرگ را بدهد.

## نتیجهٔ عملیِ اثبات‌شده

برای n=12، رابطه اجازهٔ C پایینِ ۱۴،۱۵،۱۶ را می‌دهد و وجودِ برچسب ۱۲ را حذف می‌کند. با همین هدایت، فرمولِ تک‌دوری C24 و سه C8 پیدا شد. برای n=16 و n=20 نیز فرمولِ تک‌دوری به دست آمد. در اندازه‌های بزرگ‌تر، ابتدا گواهیِ چنددوری پیدا شد و سپس لمِ جابه‌جاییِ سه یال، دورها را ادغام کرد. تمام نتیجه‌های مثبت جداگانه با هویتِ کاملِ اختلاف‌ها تأیید شده‌اند؛ شرطِ جمع جای اثباتِ کامل را نگرفته است.


## متن کامل اثبات: PROOFS_FA_three_edge_core_trades

# لمِ جابه‌جاییِ سه یال، با حفظِ فرمول برای تمام پارامترها

فرض کنید یک خانوادهٔ گریسفول داریم که B برچسب‌های ثابت دارد و Cها برچسب‌های a_i*k+c_i دارند. همچنین همهٔ Cها برای تمام پارامترهای مجاز از همهٔ Bها بزرگ‌ترند. سه یالِ (b_1,c_1)، (b_2,c_2)، (b_3,c_3) را انتخاب کنید، با سه B و سه C متمایز و با شیبِ یکسانِ a برای این سه C.

آن‌ها را با (b_1,c_2)، (b_2,c_3)، (b_3,c_1) جایگزین کنید. فرض کنید هیچ یالِ تازه‌ای از قبل، خارج از سه یالِ حذف‌شده، وجود ندارد و چندمجموعهٔ زیر حفظ شود:

```text
{c_1-B_1, c_2-B_2, c_3-B_3}
  = {c_2-B_1, c_3-B_2, c_1-B_3}.
```

در این نمایش c_i ثابتِ برچسب C و B_i خودِ برچسب رأس B است، نه شمارهٔ رأس.

## اثبات

اختلافِ هر یالِ حذف‌شده برابر ak به‌علاوهٔ یکی از ثابت‌های سمتِ چپ است. اختلاف‌های تازه نیز ak به‌علاوهٔ ثابت‌های سمتِ راست‌اند. مثبت بودنِ تفریق‌ها از فرضِ بالاتر بودن C از B می‌آید. پس سه اختلاف برای تمام k، با احتسابِ تعدادِ تکرار، همان سه اختلافِ قبلی‌اند. همهٔ یال‌های دیگر و همهٔ برچسب‌های رأس‌ها دست‌نخورده‌اند؛ بنابراین تزریق، کران و پوششِ تمام اختلاف‌ها برای تمام m,k حفظ می‌شود.

هر یک از شش رأس یک یال از دست داده و یک یال گرفته است، پس درجه‌های هسته همچنان ۲ است. شرطِ نبودنِ یالِ تکراری، ساده بودنِ گراف را تضمین می‌کند. بنابراین هستهٔ تازه باز هم اجتماعِ دورهای زوج است، ولی تعداد و طولِ مؤلفه‌ها ممکن است عوض شود. با پیمایشِ دورها، شماره‌گذاری به قراردادِ b_i~c_i,c_(i+1) برگردانده می‌شود و فرمولِ صریحِ جدید به دست می‌آید.

## گواهی‌ها و کاربرد

`three_edge_core_trades.py` فقط شرطِ متناهیِ بالا و ساده ماندنِ گراف را بررسی می‌کند. زنجیرهٔ دقیقِ حذف/افزودنِ یال‌ها، همراه با گواهیِ مبنا، در `results/three_edge_core_trade_discovery.json` ذخیره است. `verify_three_edge_core_trades.py` همهٔ زنجیره‌ها را از ابتدا بازپخش و هویتِ اختلاف‌های خطی را مستقلاً بررسی می‌کند.

در این مرحله ۱۱ فرمولِ هستهٔ تازه از ۱۳ جابه‌جایی به دست آمد. به‌ویژه هسته‌های تک‌دوریِ n=24 و n=28 با یک جابه‌جایی از یک هستهٔ دو‌دوری، و هستهٔ تک‌دوریِ n=32 با یک جابه‌جایی از هستهٔ سه‌دوری به دست آمدند. بنابراین به جست‌وجوی مجددِ برچسب‌ها برای هر m,k نیازی نبود.

این یک لمِ عمومیِ کافی برای انتقالِ فرمول است؛ تضمین نمی‌کند که برای هر ورودی حتماً سه یالِ دارای این خاصیت وجود داشته باشد. ناموفق بودنِ یافتنِ چنین سه یالی، غیرگریسفول بودن را ثابت نمی‌کند.


## متن کامل اثبات: PROOFS_FA_arithmetic_obstructions

# اثباتِ ناممکن بودنِ چند قالبِ حسابی؛ نه ناممکن بودنِ خود گراف

این نتایج فقط دربارهٔ انتخابِ دو مجموعهٔ برچسبِ B,C به‌صورت تصاعد حسابی‌اند. گراف ممکن است با مجموعه‌های دیگر گریسفول باشد. این تمایز برای حذفِ جست‌وجوهای بی‌نتیجه ضروری است.

## گامِ برابر برای B و C همیشه ناممکن است

فرض کنید B={b+gi:0<=i<n} و C={c+gj:0<=j<n}. هر اختلافِ هسته به‌شکل |c-b+g(j-i)| است. چون j-i فقط ۲n-1 مقدار از -(n-1) تا n-1 دارد، حداکثر ۲n-1 اختلافِ ممکن وجود دارد. ولی هستهٔ ۲-منتظم دقیقاً ۲n یال دارد؛ اصل لانه‌کبوتری تکرارِ اختلاف را اجتناب‌ناپذیر می‌کند. پس هیچ m,k و هیچ افرازِ هسته، این قالبِ گامِ برابر را گریسفول نمی‌کند.

## n زوج، گامِ B فرد و گامِ C زوج

در B دقیقاً نیمی از برچسب‌ها زوج و نیمی فردند، و همهٔ Cها یک زوجیت دارند. هر C به دو B متصل است و هر B درجهٔ هسته‌ای ۲ دارد؛ بنابراین تعداد یال‌های فردِ هسته n است. AB برای هر رأس A دقیقاً n/2 اختلافِ فرد می‌دهد؛ سهمش mn/2 است. اگر u رأسِ D زوجیتِ مخالفِ C داشته باشند، سهمِ CD برابر nu است. در گریسفول بودن، چون q=n(m+k+2) زوج است، دقیقاً q/2 اختلاف فرد لازم داریم. پس:

```text
n+mn/2+nu = n(m+k+2)/2  =>  2u=k.
```

بنابراین k باید زوج باشد. پس این قالب با k فرد ناممکن است، مستقل از افراز هسته و ترتیب رأس‌ها.

با استدلالِ متقارن، اگر n زوج، گام B زوج و گام C فرد باشد، لازم است m زوج باشد.

## ملاحظهٔ روش‌شناختی

این اثبات‌ها را می‌توان پیش از اجرای حل‌کننده به‌عنوان حذفِ قطعیِ قالب به کار برد. به‌ویژه شکستِ قالبِ گام‌های برابر دیگر به جست‌وجوی عددی نیاز ندارد. هیچ‌یک مجوزِ غیرگریسفول خواندنِ گراف نیست؛ فرمول‌های موفقِ پروژه ممکن است C را اصلاً یک تصاعدِ یکتا نگیرند.


## متن کامل اثبات: PROOFS_FA_R_even_obstruction

# چرا دوبرابر کردنِ سادهٔ قالبِ R به n مضرب ۴ جواب نمی‌دهد؟

این یک مانع برای قالب است، نه اثباتِ غیرگریسفول بودنِ گراف. فرمولِ تازهٔ n=8 دقیقاً نمونه‌ای است که بیرونِ این قالب کار می‌کند.

فرض کنید n=2r، مجموعهٔ B برابر [0,2r-1] و D برابر {delta+r*l:0<=l<k} باشد. C پایین و بالا، هرکدام r رأس، این برچسب‌ها را داشته باشند:

```text
C پایین = rk+delta-r+1+u، برای 0<=u<r
C بالا  = 2rk+delta+r+1+u، برای 0<=u<r
```

این دقیقاً تنظیمی است که CD پایین را به [1,rk] و CD بالا را به [rk+2r+1,2r(k+1)] می‌برد. برای تکمیلِ همان تقسیم‌بندی، اختلاف‌های دو گروهِ هسته باید [rk+1,rk+2r] و [2r(k+1)+1,2r(k+2)] باشند.

برای k به‌اندازهٔ کافی بزرگ، تمام Cها از B بزرگ‌ترند. چون هر رأس در هسته درجهٔ ۲ دارد، مستقل از اینکه هسته یک دور باشد یا چند دور، مجموعِ اختلاف‌های هسته برابر 2*sum(C)-2*sum(B) است. از فرمول‌ها:

```text
مجموع واقعی = 6r^2*k+4r*delta-2r^2+4r.
مجموعِ دو بازهٔ مورد نیاز = 6r^2*k+8r^2+2r.
```

برابر کردنِ این دو عبارت می‌دهد:

```text
delta=(5r-1)/2.
```

اگر r زوج باشد، delta صحیح نیست؛ پس این قالبِ نامحدود در k ناممکن است. در نتیجه برای n مضرب ۴ نمی‌توان همان فرمول R را با دوبرابر کردنِ مستقیمِ پارامترها نگه داشت. تغییرِ شماره‌گذاریِ هسته هم این مانع را رفع نمی‌کند، چون استدلال فقط به درجهٔ ۲ و مجموعِ مجموعه‌های برچسب وابسته بود.

راهِ موفقِ این مرحله، تغییرِ خودِ قالب بود: در n=8، D شامل یک رأسِ استثناییِ ۹ و تصاعدِ گام ۸ با طول k-1 شد؛ در نتیجه تقسیمِ اختلاف‌ها تغییر کرد و محدودیتِ نیم‌صحیحِ بالا دیگر اعمال نمی‌شود. اثباتِ کامل در `PROOFS_FA_n8_connected_all_outer.md` است.


## متن کامل اثبات: PROOF_rejected_AP2

# Rejected template: a two-step arithmetic progression for C

**Proposition.** For n>=3, Ala(1,C_(2n),1), or indeed Ala(1,G,1) with any 2-regular bipartite core G, has no graceful labeling satisfying all three of:

    f(A)=4n,
    f(B)={0,1,...,n-1},
    f(C)={X,X+2,...,X+2n-2}.

The ordering of the labels on G is unrestricted. This is an obstruction to a labeling template, not to gracefulness of the graph.

**Proof.** Let the sole D-label be t. Injectivity forces X>=n and t>=n. The A-B differences already use [3n+1,4n], so the 3n other differences must be exactly [1,3n].

The value t is outside [X,X+2n-2]. Otherwise either t has the same parity as X and collides with a C-label, or it lies between two consecutive C-labels and gives difference one twice.

If X=n, t cannot be below C because t>=n; hence it is above all C. Every core difference is at most 3n-2. Therefore difference 3n must come from C-D, and its largest value t-X must equal 3n. This forces t=4n, colliding with A. Thus X>=n+1.

Now every core difference is at least two. Difference one must therefore occur in C-D. As t is outside the C interval, t is one unit beyond one endpoint. The C-D differences are consequently exactly the odd numbers 1,3,...,2n-1. Difference two must be a core difference, forcing X-(n-1)<=2 and hence X=n+1.

Because every B and C has core degree two and C>B, the sum of core differences is

    2 sum_C f - 2 sum_B f = 2nX+n(n-1)=3n^2+n.

The C-D differences sum to n^2. Thus the sum of all 3n remaining edge differences is 4n^2+n, while it would have to be

    1+...+3n = (9n^2+3n)/2.

Their difference is n(n+1)/2>0, a contradiction. QED.

This explains why trying to extend the k-even construction to k=1 merely by keeping C as a step-two progression cannot work. It is valid for arbitrary core cycle partitions, so that direction should not consume additional formula-search time under these normalization assumptions.


## متن کامل اثبات: PROOF_nonalpha_block_scaling_obstruction

# A necessary condition for a restricted scaling of the new n=4 seed

Date: 2026-11-14. This is an impossibility result for the specified labeling template only. It does not classify any Ala graph as nongraceful.

Start from the connected n=4 formula of PROOFS_n4_all_cores.md. Its C label set is {4,4k+3,4k+8,4k+9}. The small C label lies below all D labels, so this is not an eligible alpha seed. Attempt to scale it by an integer s>=1, replacing every B and C by s copies, keeping m,k fixed, with the following label sets (0<=a<s, 0<=delta<s):

    B'=[0,4s-1],
    C'_low={4s+delta+a},
    C'_high={s*c+delta-(s-1)+a : c in {4k+3,4k+8,4k+9}},
    D'_l=s(5+4l)+delta,
    A'_j=4s(k+3+j).

These AB and CD differences reproduce the s-element consecutive blocks of the original AB and CD differences. Any successful core would therefore have to reproduce the remaining core blocks. The old core differences sum to 24k+36. Their new blocks sum to

    s^2(24k+36)-4s(s-1)=(24k+32)s^2+4s.

Every C' exceeds every B', regardless of core adjacency. A 2-regular core's total difference sum must therefore be 2 sum(C')-2 sum(B'). Direct summation gives

    sum(C')=(12k+23)s^2+s+4s*delta,
    sum(B')=8s^2-2s,

and hence the core sum equals (24k+30)s^2+6s+8s*delta. Equating the required and actual sums yields

    delta=(s-1)/4.

Thus this template requires s=1 modulo four; in particular it cannot provide a general odd or even replication theorem. The congruence is not sufficient for success. Other label sets or other constructions remain possible for every excluded scaling factor. This calculation is why the new non-alpha n=4 formulas were not fed into the alpha lift lemmas.


## متن کامل اثبات: PROOFS_parity_necessary_test

# Why the standard parity tests do not produce nongraceful Ala cases

Date: 2026-11-14. This theorem concerns necessary conditions only. It neither constructs a graceful labeling nor proves that any presently unclassified graph is graceful.

In a graceful graph with q edges, the odd edge differences number O=ceil(q/2). They form exactly the edge cut between vertices assigned odd and even labels. The odd-labeled side S must therefore satisfy

    |delta(S)|=O,
    |S|<=ceil(q/2),
    |V minus S|<=floor(q/2)+1.

The last two bounds count available odd/even vertex labels in 0,...,q. We now prove that **every** Ala(m,G,k), m,k>=1,n>=3,t=2 has a cut satisfying all three requirements, regardless of the cycle partition of G.

Let s=m+k, q=n(s+2), V=s+2n. A subset containing a vertices of A, b of B, no C vertices and d of D has cut size

    n(a+d)+(m+2-2a)b.

Indeed AB contributes an+(m-2a)b, CD contributes nd, and the 2-regular core contributes 2b. No particular connections of the core are used.

## Case 1: s even

Take any s/2+1 outer vertices from A union D and no core vertices. Their cut size is n(s/2+1)=q/2=O. There are enough outer vertices because s>=2. Here |S|=s/2+1<=O. The spare capacity for the other side is

    (q/2+1)-(V-|S|)=(n-1)s/2-n+2>=1.

## Case 2: s odd and n even

One outer parameter is even. If k is even, take b=n/2, d=k/2, a=0, and no C. The cut size is n(m+k+2)/2=O. Now |S|=(n+k)/2<=O. Twice the spare even-label capacity is

    2*(q/2+1-(V-|S|))=(m-1)(n-2)+k(n-1)>=0.

If m is even instead, reverse the four layers: take n/2 C vertices and m/2 A vertices. The same proof applies with m,k exchanged.

## Case 3: s and n both odd

Suppose k is even, so m is odd. Take a=(m+1)/2, b=(n+1)/2, d=k/2 and no C. The cut size is

    n(s+1)/2+(n+1)/2=(q+1)/2=O.

Both vertex-label parity classes have capacity (q+1)/2. Here |S|=(s+n+2)/2, and the complementary size is (s+3n-2)/2. Their doubled spare capacities are (n-1)(s+1) and (n-1)s-n+3, respectively, both nonnegative since n>=3,s>=3. If m is even, reverse the layers.

This proves the cut/capacity theorem in all cases. parity_cut.py gives the selected vertices and checks the statement on actual core edge sets.

## Eulerian parity criterion

An Eulerian graceful graph must have q congruent to 0 or 3 modulo four, because its every cut is even and therefore O must be even. In Ala with positive outer parameters, all degrees are even exactly when n,m,k are all even: A,D have degree n, B degree m+2, C degree k+2. In that case q=n(m+k+2) is divisible by four automatically. Thus this Eulerian necessary condition also eliminates no admissible Ala parameter tuple.

These results explain why a failed search or the absence of a formula must not be presented as a nongracefulness proof. Stronger obstructions would need additional arguments. No genuine nongraceful parameter family is asserted here.


## راهنمای منابع

متن‌های این بخش از فایل‌های پژوهشی موجود گردآوری شده‌اند. منبع قابل ویرایش هر اثبات در پوشهٔ sources همراه همین گزارش است. ترتیب زمانیِ جمله‌های وضعیت با جدول گزارش نهایی تطبیق داده شود. متن‌های انگلیسی در پیوست، با زبان اصلی حفظ شده‌اند.
