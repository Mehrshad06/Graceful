# خلاصه‌ی جامعِ ریپازیتوریِ `C:\Me\Graceful` (برای یادآوری در آینده)

> **تاریخ نگارش:** ۲۰۲۶-۰۹-۳۰ — نوشته‌شده بعد از خواندنِ کلِ ریپو (کدها، README ها، مقاله‌ها، نتایج).
> **کاربرد:** هر وقت خواستی کار را ادامه دهیم، اول همین فایل را بخوان. بخش ۹ «وضعیت کارِ جدید» است.
> ریموت گیت: `https://github.com/Mehrshad06/Graceful.git` — نویسنده‌های کامیت: Mehrshad، aghiaghdasi،
> AminPaykani (Mohammad Amin Paykani)، soroushxy. در README کدها «code writer: bahar» و «amin» هم آمده.
> بازه‌ی زمانی کامیت‌ها: ۲۰۲۶-۰۸-۲۴ تا ۲۰۲۶-۰۹-۲۵.

---

## ۰. نقشه‌ی سریع

| پوشه | موضوع | نتیجه‌ی اصلی |
|---|---|---|
| `facts/` | مقاله‌ها و لم‌های پایه | تعریف گراف علا، مقاله‌ی کاهنی (t=1)، قضیه‌ی رزا |
| `all_variations_of_labeling/` | جست‌وجوی کاملِ همه‌ی برچسب‌ها برای گرافِ تاجی | تعداد جواب n=3,4,5 → 54, 138, 114 |
| `guess_check/`, `guesses/` | فیکس‌کردن چند رأس و آزمودن حدس‌ها | حدس «u متوالی» (guess1) |
| `bahar/` | رسمِ نمودار فراوانی برچسب‌ها (raylib) | ابزار دیداری |
| `fixed_connected_method/`, `testing_with_p/` | حل‌کننده‌ی wavefront روی هسته‌ی circulant | برچسب n=7 (t=6) و n=8 پیدا شد |
| `mehrshad/` | تحلیل کاملِ گرافِ تاجی (کارِ من) | گراف = crown `K_{n+1,n+1}−I`؛ n=9 گریسفول **نیست** |
| `Cordial/` | کوردیال، ۳-کوردیال، ۳-equitable گراف علا | دسته‌بندی t=1 و t کلی + دو PDF فارسی |
| **`mehrshad/Graceful_Ala/`** | **کارِ جدید: گریسفول‌بودنِ گراف علا (t=1 سپس t بزرگ‌تر)** | این پوشه؛ خلاصه در `summary/` |

---

## ۱. تعریف‌ها (دو گرافِ متفاوت در این ریپو هست — قاطی نشود!)

### ۱.۱ گراف علای کلی `Ala(m, G, k)`
منبع: Alaeiyan, *Phys. Scr.* **100** (2025) 055201, Definition 1 (فایل
`facts/Characteristics_and_eigenvalues_of_the_newly_defin_250404_131455.pdf`).

- `G` یک گراف دوبخشیِ **t-منتظم** با بخش‌های `B`, `C` (هرکدام n رأس)، `t < n`.
- `A` (m رأس) و `D` (k رأس) مجموعه‌های مستقل جدید، در تعریف اصلی `1 ≤ m ≤ k`.
- یال‌ها: `A–B` کامل (`K_{m,n}`)، هسته‌ی `G` بین `B–C`، و `C–D` کامل (`K_{n,k}`).
- `|V| = m + 2n + k`،  `|E| = q = n(m + t + k)`.
- درجه‌ها: `deg a = n`، `deg b = m + t`، `deg c = t + k`، `deg d = n`.
- گراف دوبخشی است با `X = A ∪ C` و `Y = B ∪ D`.
- تقارنِ وارونگیِ لایه‌ها: `Ala(m, G, k) ≅ Ala(k, Gᵀ, m)`.
- در مقاله‌ی کاهنی به‌جای k حرف `v` آمده: `Ala(m, G_match, v)`.

### ۱.۲ گرافِ اصلیِ ریپو (گراف «تاجی» / crown-core)
رأس‌ها: `A` بالا، `u_0..u_{n-1}`، `v_0..v_{n-1}`، `B` پایین. یال‌ها: `A–u_i`، `B–v_j`، `u_i–v_j` برای `i ≠ j`.
- این همان `Ala(1, K_{n,n} − PM, 1)` با **t = n − 1** است (نه t=1!).
- `|V| = 2n+2`، `m = |E| = n² + n`، گراف n-منتظم.
- **کشفِ من (mehrshad/ANALYSIS.md):** این گراف دقیقاً گراف تاجی `Cr(N) = K_{N,N} − I` با `N = n+1` است
  (`X = {A, v_i}`، `Y = {B, u_i}`؛ یال‌های غایب `A–B` و `u_i–v_i` یک تطابق کامل‌اند).
  پس `Aut = S_{n+1} × Z_2` (مرتبه `2(n+1)!`).

### ۱.۳ برچسب‌گذاری گریسفول
تابع یک‌به‌یک `f : V → {0,…,q}` که `{|f(x) − f(y)| : xy ∈ E} = {1,…,q}`.

---

## ۲. پوشه‌ی `facts/` — مقاله‌ها و لم‌ها

| فایل | محتوا |
|---|---|
| `Iliya Kaheni.pdf/.txt` | **Alaeiyan & Kaheni, "Graceful labeling for Ala Graphs with Perfect-Matching Cores" (2026)** — مهم‌ترین مرجعِ کارِ جدید (بخش ۸). |
| `Characteristics_and_eigenvalues_…pdf` | مقاله‌ی Phys. Scr. 2025 (تعریف گراف علا، اویلری/همیلتونی، مقادیر ویژه، رأس‌تراگذری ⟺ `m=k=1` و `G` (n−1)-منتظم). |
| `Rome1966.pdf` (اسکن؛ txt خالی است) | مقاله‌ی Rosa 1966 — قضیه‌ی زوجیت: گراف اویلری با `q ≡ 1,2 (mod 4)` گریسفول نیست. |
| `necessarytree.pdf/.txt` | A. Vietri, شرط‌های لازم برای برچسب گریسفول (تعمیم رزا با توابع متقارن مقدماتی). |
| `e495fea…pdf` | Kaneria et al. 2014 (گراف‌های ستاره‌ای؛ تعریف cordial و 3-equitable). |
| `README.md` | لم‌های تیم برای گرافِ تاجی: (۱) جابه‌جایی رأس‌ها + بازآرایی متناظر؛ (۲) برچسب 0 و q حتماً مجاورند؛ (۳) پس WLOG `A=0, u_0=m`؛ (۴) رزا ⇒ n=4k+2 جواب ندارد. |

---

## ۳. کارهای گریسفول روی گراف تاجی (قبل از من، توسط تیم)

### `all_variations_of_labeling/`
- `all1/all.cpp` (bahar): بک‌ترک روی «کدام یال هر تفاضل را می‌سازد» (تفاضل q یک راه، q−1 دو راه، …) + چکِ ایزومورفیسم در انتها. `O(m!·n)`.
- `all2/all.cpp`, `all2v2.cpp` (bahar): فیکس `A=0, u_0=m`، ترتیب پیمایش `B v_0 u_1 v_1 …`، شکستن تقارن `v_1<…<v_{n-1}`، هرسِ آنی. خروجی `output/3,4,5.txt` → **54, 138, 114 جواب**.
- `n5&n7/main7.cpp` (amin): حل‌کننده‌ی بیت‌ماسک + MRV + checkpoint برای n=7.
- `probability_used/`: `n3/n4/n5.cpp`، `n7_probability_wavefront_FIXED.cpp` (AminPaykani، روش soroush + احتمال)، `analyze_graceful.py` و پوشه‌ی `graceful_analysis/` (آمار برچسب‌ها و فراوانی تفاضل‌ها، CSV)، `solutions_n7.txt` (جواب n=7 پیدا شد).

### `guess_check/` و `guesses/`
- `guess_check/guesscheck.cpp` (bahar): فیکس دستی چند رأس و شمارش بقیه؛ `fix1/` حالتِ `0 … n(n+1) … n·n`.
- `guesses/guess1/guess1.cpp` (bahar): حدسِ `A=0`، `u` نزولیِ متوالی از `n²+n`؛ دید «بازه‌ی n-تایی با یک غایب» برای هر `v_i`. پیچیدگی ~`5^n`.

### `bahar/`
- `tb.cpp` + raylib: خواندن `3.txt/4.txt/5.txt` و رسم نمودار فراوانی برچسب‌ها (`plot.exe`).

### `fixed_connected_method/` و `testing_with_p/`
- `solver.cpp`: حل‌کننده‌ی چندنخی «wavefront» روی **هسته‌ی circulant**: `B_i ~ C_{i..i+t−1 mod n}` با پارامترهای `n,t` (پیش‌فرض n=7, t=6) + چک رزا. خروجی `labeling_result.json` (برچسب n=8) و `visualize.py`.
- `testing_with_p/` نسخه‌ی مشابه برای آزمایش.

---

## ۴. پوشه‌ی `mehrshad/` — تحلیلِ کاملِ گراف تاجی (کارِ قبلیِ من)

اسناد: `README.md`، **`../../documents/research-notes/ANALYSIS.md`** (فارسی+انگلیسی، کامل)، `../../documents/research-notes/PAPER.md` (مقاله به سبک کاهنی)، `../../documents/research-notes/CONJECTURES.md` (درصد برقراری حدس‌ها روی 310 جواب)، نسخه‌های قدیمی `*_v1_backup.md`.

### نتایج قطعی
| n | N=n+1 | q=n²+n | تعداد برچسب (کانونی) | وضعیت |
|---|---|---|---|---|
| 2 | 3 | 6 | 0 | نیست (رزا) |
| 3 | 4 | 12 | 54 | گریسفول |
| 4 | 5 | 20 | 138 | گریسفول |
| 5 | 6 | 30 | 114 | گریسفول |
| 6 | 7 | 42 | 0 | نیست (رزا) |
| 7 | 8 | 56 | 2 | گریسفول (دو جوابِ مکملِ هم) |
| 8 | 9 | 72 | 2 | گریسفول |
| 9 | 10 | 90 | **0** | **نیست — جست‌وجوی کامل (9.1·10¹⁰ گره، 26 هسته)؛ رزا اینجا ساکت است** |
| 10 | 11 | 110 | 0 | نیست (رزا) |

### قضیه‌های اثبات‌شده
1. **قضیه ۱:** `G_n ≅ Cr(n+1) = K_{n+1,n+1} − I`.
2. **قضیه ۲ (رزا):** `n ≡ 2 (mod 4)` ⇒ گریسفول نیست.
3. **قضیه ۳:** برای `N ≥ 5` هیچ کلاس رنگی نمی‌تواند N عدد متوالی باشد ⇒ ساختِ «کاشیِ بازه‌ای» کاهنی اینجا ناممکن است.
4. **قضیه ۴:** برچسبِ «جداشده» (α-مانند) فقط برای N زوج، با `ΣX − ΣY = N(N²−N+1)/2`.
- هیچ برچسب AP×AP برای `N = 4..13` وجود ندارد.
- **حدس قدیمی «گریسفول ⟺ n ≢ 2 mod 4» رد شد** (n=9). **حدس جدید:** فقط `n ∈ {3,4,5,7,8}`؛ برآورد first-moment با داده‌ها می‌خواند.

### برنامه‌ها (C++)
`../../solvers/crown_wave.cpp` (حل‌کننده‌ی اصلی wavefront، `--countall`, `--split` برای موازی‌سازی)، `../../solvers/crown_enum.cpp` (شمارنده‌ی مستقل)، `../../solvers/crown_sumset.cpp`، `../../solvers/crown_topblock.cpp`، `../../solvers/crown_sep.cpp`، `../../solvers/crown_find.cpp`، `../../solvers/enumerate_all.cpp`، `../../solvers/solve_one.cpp`، `solve_block(2).cpp`، `../../solvers/solve_topu.cpp`، `../../solvers/solve_vfixed.cpp`، `../../solvers/construct_search.cpp`، `../../solvers/anneal2.cpp` (WalkSAT)، `../../solvers/wf.cpp`، `../../solvers/g1.cpp`. پایتون: `verify_all.py` (وریفایر مستقل)، `analyse.py`، `conjectures.py`، `mine.py`، `scan.py`.
داده: `out/2..8.txt` (همه‌ی جواب‌ها)، `found/n7.txt`, `found/n8.json`، `results.json`، `logs/n9_exhaustive_26workers.log`، `r9_*.txt`، `sep_scan.txt`، `topblock_scan.txt`.

---

## ۵. پوشه‌ی `Cordial/` — برچسب‌گذاری‌های کوردیال گراف علا

> ⚠️ در این بخش سه مفهومِ متفاوت هست: **cordial** (دودویی)، **Z₃-cordial** (یال = `(f(u)+f(v)) mod 3`)، و **3-equitable** (یال = `|f(u)−f(v)|`) که کاربر آن را «۳-کوردیال» صدا می‌زند. **هدفِ واقعیِ کاربر = |f(u)−f(v)|.**

| مسیر | کار | نتیجه |
|---|---|---|
| `2-cordial/ala_cordial_search.cpp` (Amin) | جست‌وجوی کوردیال برای `m,n,k,t ≤ 7` روی همه‌ی هسته‌ها | 2016 نمونه: 1746 کوردیال / 270 نه؛ نمودارها در `ala_cordial_charts/` |
| `3-cordial/ala_3_cordial_search_cap7.cpp` (Amin) | نسخه‌ی قدرمطلق (باگِ نرمال‌سازی داشت) | 164 «نه» (18 تا منفیِ کاذب) |
| `mehrshad/` (من) | **Z₃-cordial**: `Ala(m, G_match, v)` برای همه‌ی m,n,v اثبات شد؛ هسته‌های circulant با `3∣n` اثبات شد؛ t کلی: حدس + شواهد (24576/24576) | `Ala_3Cordial_FA.tex/pdf`، `ANALYSIS*.md`، `construct*.cpp`, `core*.{hpp,cpp}`, `stress_fast.cpp` |
| `3-cordial/mehrshad/` (من) | اولین کارِ **3-equitable** (t=1): جست‌وجوی جامعِ درست (`ala_3_equitable_search.cpp`، CAP=8: 13824 نمونه، 13102 بله / 722 نه)، `t1_scan.cpp`، `construct_t1.cpp`، قضیه‌ی زوجیت (`PROOF_NOT_t1.md`, `proof_t1_fa.tex`) | سند وضعیت: `STATUS_ادامه_کار.md` |
| `3-cordial/mehrshad/bahar/mehrshad/` (من، روی کدِ `bahar/a.cpp`) | **دسته‌بندیِ کامل t=1** (قضیه‌ی کاهش، solver.h، ۲۴ قضیه، ناحیه‌ها برای n≤24) | **`Ala_t1_3cordial_fa.pdf`** |
| `…/bahar/mehrshad/tgen/` (من) | **t کلی**: پروفایل Π(G)، مانع ۲-ادیک، دسته‌بندی کامل n≤8 (391 هسته)، 29,658 برچسب صریح | **`Ala_general_t_3cordial_fa.pdf`** (43 صفحه) |

روشِ ساخت PDF در این پوشه‌ها: HTML فارسی + فونت `XB Yas.ttf` (در `C:\Users\User\AppData\Local\Microsoft\Windows\Fonts`) + Chrome headless `--print-to-pdf`.

---

## ۶. پروژه‌های مرتبط بیرون از این ریپو

- **`C:\Me\Graceful_T2\mehrshad`** — گریسفول‌بودنِ `Ala(1, C_{2n}, 1)` (t=2، هسته = دورِ 2n با `u_i~v_i, u_i~v_{i+1}`): برای n=2..~27 برچسب پیدا شد (`output/<n>.txt`)، **α-labeling با λ=n** همیشه، لم mod 3 (`a=0` فقط برای `n ≢ 1 mod 3`)، `v_i = i+1` همیشه کامل می‌شود؛ فرمول بسته‌ی `u_i` هنوز باز.
- **`C:\Me\Graceful_mod3\mehrshad`** — 3-equitable گراف علا (نسخه‌ی پایتون + C++)؛ `Ala(n,G,n)` با t=1 و `3∣n` اثبات شد؛ crown برای n≥4 نیست.

---

## ۷. نکته‌های فنی

- کامپایلر: MSYS2 ucrt64 `g++` (`C:\msys64\ucrt64\bin\g++.exe`)؛ از Git-bash حتماً `-static` (وگرنه DLL اشتباه). `long` در ویندوز 32 بیتی است → `long long`.
- فرمانِ استاندارد: `g++ -O2 -static -std=c++17 file.cpp -o file.exe`.
- متن فارسی را با heredoc در Bash ننویس (خراب می‌شود) — با ابزار Write.

---

## ۸. آنچه برای کارِ جدید (گریسفول گراف علا) مهم است

### ۸.۱ حالت t=1 (هسته = تطابق کامل) — مقاله‌ی Alaeiyan–Kaheni
ادعای مقاله (قضیه ۵.۱): `Ala(m, G_match, v)` **گریسفول نیست ⟺ `n ≡ 2 (mod 4)` و m, v هر دو فرد.**
اجزای اثبات در مقاله:
- گزاره ۲.۳ (رزا + اویلری‌بودن): حالتِ «نیست».
- قضیه ۳.۱: `Ala(2r, G_match, v)` برای همه‌ی r,n,v (ساخت صریح: `f(b_i)=2i`, `f(c_i)=(v+1)n+i`, `f(d_ℓ)=(v+1−ℓ)n−1`, `f(a_{2h})=(v+2h+3)n`, `f(a_{2h+1})=(v+2h+3)n−1`) + لم ۲.۵ (وارونگی) ⇒ هر وقت m یا v زوج باشد.
- قضیه ۴.۳: `n = 4k` برای همه‌ی m,v (جایگشتِ π از ضرب در ۲ به پیمانه‌ی n+1 با ۴ استثنا، و دنباله‌ی ρ با ۲ استثنا).
- **قضیه ۲.۴ (n فرد):** فقط **ارجاع** به پیش‌چاپِ منتشرنشده‌ی Alaeiyan–Hoseinpour Asli — **اثباتش در ریپو نیست.** ← شکافی که باید خودمان پر کنیم (حالتِ n فرد با m, v هر دو فرد).

### ۸.۲ t ≥ 2
- **رزا برای هر هسته‌ی t-منتظم:** گراف اویلری است ⟺ n زوج، `m ≡ t ≡ k (mod 2)`. آن‌وقت `q = n(m+t+k) ≡ 2 (mod 4)` ⟺ `n ≡ 2 (mod 4)` و t فرد. پس **برای هر G:** اگر `n ≡ 2 (mod 4)`، t فرد، و m, k فرد ⇒ گریسفول نیست.
- گریسفول‌بودن **به ساختار G بستگی دارد** و فراتر از رزا هم شکست داریم: `Ala(1, crown, 1)` با n=9 (t=8) گریسفول نیست (بخش ۴).
- `Ala(1, C_{2n}, 1)` (t=2): تا n≈27 گریسفول (پروژه‌ی T2).

---

## ۹. وضعیت کارِ جدید — `C:\0Me\IUST\Graceful\Graceful\ala\mehrshad\Graceful_Ala\`

**درخواست کاربر (۲۰۲۶-۰۹-۳۰):** بعد از خواندن ریپو، گریسفول‌بودنِ گراف علا را بررسی و **اثبات ریاضی** کنیم — اول t=1، بعد t بزرگ‌تر — با برچسب‌گذاری صریح؛ همه‌ی کدها ++C؛ در انتها PDF؛ همه‌چیز در همین پوشه؛ این خلاصه در `summary/`.

**تأیید کاربر:** هسته‌ی circulant (`b_i ~ c_{i..i+t-1}`)، همه‌ی m,k ≥ 1، PDF فارسی.

**وضعیت (۲۰۲۶-۰۹-۳۰):**
- t=1 کامل: ساختِ تازه‌ی من برای n فرد (قضیه ۳) + کاهنی 3.1 و 4.3 + رزا. ۹۰٬۰۰۰ نمونه بدون خطا (`t1/t1_construct.cpp`).
- t≥2: قضیه T (t|n، n/t فرد، t|m یا t|k)؛ t=2: خانواده‌ی R (n≡2 mod 4، همه‌ی m,k) و S (n≡0 mod 4، m یا k زوج)؛ لم ساخت (جفت هسته)، لم گسترش A، لم زوجیت. همه در `constructions.h`، راستی‌آزمایی با `tgen/verify_families.cpp`.
- محاسبات: `tgen/sa_ext/` (۱۲۹ گواهی گسترش)، `tgen/census/` (سرشماری جفت هسته، هنوز در حال اجرا بود)، `tgen/cls/` (دسته‌بندی n≤8, m≤k≤4؛ ۲۷ حالت چگال دوباره با زمان بیشتر در حال اجرا بود).
- گزارش: `report/` (head/body1/body2.html + gen_report.cpp + assemble.cpp). پیش‌نویس `Graceful_Ala_fa.pdf` ساخته شد؛ هنوز ظاهرش بررسی نشده.
- **قدم بعدی:** وقتی census و rerun تمام شدند: `cd report && ./gen_report.exe`، بعد از `Graceful_Ala` اجرا کن: `cat report/head.html report/body1.html report/body2.html > report/graceful_ala_fa.src.html && ./report/assemble.exe report/graceful_ala_fa.src.html report/graceful_ala_fa.html "C:/Users/User/AppData/Local/Microsoft/Windows/Fonts/XB Yas.ttf"`، و بعد Chrome headless با `--print-to-pdf=Graceful_Ala_fa.pdf`. بعد ظاهر PDF را بررسی کن و README بنویس.
- باز: t=2 با n فرد؛ n≡0 mod 4 با m,k فرد؛ t|n با n/t زوج (فرمول کلی)؛ t∤n.
