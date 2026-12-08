# Graceful & Cordial Lab — مخزن پژوهش برچسب‌گذاری گراف تاجی و اعلاگراف (`Ala(m, G, k)`)

این مخزن مجموعه‌ای از پیاده‌سازی‌های C++ / Python، جست‌وجوهای جامع، گواه‌های محاسباتی، و اثبات‌های ریاضی پیرامون **برچسب‌گذاری گریسفول (Graceful)** و **برچسب‌گذاری‌های کوردیال / ۳-کوردیال (2-Cordial, $\mathbb{Z}_3$-Cordial, 3-Equitable)** روی **اعلاگراف** و حالت خاص آن **گراف تاجی (Crown Graph)** است.

---

## ۱. دو گراف و چهار مسئلهٔ اصلی در این مخزن

> **تمایز حیاتی:** در این ریپازیتوری هم **گراف تاجی** (که ابتدا بدون نام تاجی مطالعه می‌شد) و هم **اعلاگراف کلی**، و همچنین دو تعریف متفاوت از «۳-کوردیال» وجود دارند که نباید با هم خلط شوند.

### ۱.۱ گراف تاجی $G_n = \mathrm{Ala}(1, K_{n,n}-I, 1) \cong \mathrm{Cr}(n+1)$
- رئوس: یک رأس بالایی $A$، لایهٔ $u_0,\dots,u_{n-1}$، لایهٔ $v_0,\dots,v_{n-1}$، و یک رأس پایینی $B$ ($|V| = 2n+2$).
- یال‌ها: $A\text{--}u_i$، $B\text{--}v_j$، و $u_i\text{--}v_j$ به ازای $i \neq j$ ($n$-منتظم با $m = |E| = n^2+n$).
- کشف کلیدی در [`mehrshad/ANALYSIS.md`](../../Graceful/ala/mehrshad/ANALYSIS.md): با قرار دادن $X = \{A, v_0,\dots,v_{n-1}\}$ و $Y = \{B, u_0,\dots,u_{n-1}\}$، گراف دقیقاً **گراف تاجی** $\mathrm{Cr}(n+1) = K_{n+1,n+1} - I$ است و گروه خودریختی آن $S_{n+1} \times \mathbb{Z}_2$ با مرتبهٔ $2(n+1)!$ است.

### ۱.۲ اعلاگراف کلی $\mathrm{Ala}(m, G, k)$
- چهار لایهٔ مستقل: $A$ ($m$ رأس)، $B$ ($n$ رأس)، $C$ ($n$ رأس)، $D$ ($k$ رأس) با $|V| = m + 2n + k$.
- یال‌ها: دوبخشی کامل $K_{m,n}$ بین $A$ و $B$، یک گراف دوبخشی $t$-منتظم $G$ بین $B$ و $C$ ($1 \le t < n$ یا در برخی کدها $t \le n$)، و دوبخشی کامل $K_{n,k}$ بین $C$ و $D$؛ در مجموع $q = |E| = n(m + t + k)$.
- تعریف اصلی: مقالهٔ Alaeiyan (*Physica Scripta* 100, 2025) در [`facts/`](../references) و [`3cordial/mehrshad/Book/`](../reference-notes).

### ۱.۳ چهار مسئلهٔ برچسب‌گذاری

| مسئله | برچسب رأس | برچسب یال $(u,v)$ | شرط قبولی | پوشه‌های اصلی |
|---|---|---|---|---|
| **Graceful** | یک‌به‌یک در $\{0,\dots,q\}$ | $|f(u)-f(v)|$ | مجموعهٔ اختلاف یال‌ها دقیقاً $\{1,\dots,q\}$ باشد | [`all_variations_of_labeling/`](../../Graceful/crown/enumeration), [`guess_check/`](../../Graceful/crown/guess-check), [`guesses/`](../../Graceful/crown/conjecture-search), [`mehrshad/`](../../Graceful/ala/mehrshad), [`mehrshad2/`](../../Graceful/ala/mehrshad2) |
| **2-Cordial** | $\{0,1\}$ | $|f(u)-f(v)|$ | $|v_0-v_1|\le 1$ و $|e_0-e_1|\le 1$ | [`Cordial/2-cordial/`](../../Cordial/2-cordial/legacy) |
| **$\mathbb{Z}_3$-Cordial (جمعی)** | $\{0,1,2\}$ | $(f(u)+f(v)) \bmod 3$ | اختلاف شمارش رنگ‌ها در رئوس $\le 1$ و در یال‌ها $\le 1$ | [`Cordial/mehrshad/`](../../Cordial/3-cordial-additive/legacy), [`3cordial/mehrshad/3cordial_j/`](../../Cordial/3-cordial-additive/research) |
| **3-Equitable (تفاضلی)** | $\{0,1,2\}$ | $|f(u)-f(v)|$ | اختلاف شمارش برچسب‌های $\{0,1,2\}$ در رئوس $\le 1$ و در یال‌ها $\le 1$ | [`3cordial/`](3cordial), [`Cordial/3-cordial/`](../../Cordial/3-cordial/legacy), [`3cordial/mehrshad/3cordial/`](../../Cordial/3-cordial/research) |

---

## ۲. نقشهٔ کامل پوشه‌های مخزن

### الف) پیش‌نیازهای نظری و آزمایش‌های اولیهٔ گریسفول (گراف تاجی)
- **[`facts/`](../references)** — مقاله‌های مرجع (Rosa 1966، Alaeiyan 2025، Alaeiyan–Kaheni 2026، Vietri، Kaneria et al.) و لم‌های پایهٔ هم‌ارزی رئوس و شرط زوجیت رزا (`README.md`).
- **[`all_variations_of_labeling/`](../../Graceful/crown/enumeration)** — الگوریتم‌های جست‌وجوی جامع اولیه و پیشرفته برای شمارش و یافتن برچسب‌گذاری‌های گریسفول گراف تاجی (`all1/`, `all2/`, `n5&n7/`, `probability_used/`).
- **[`guess_check/`](../../Graceful/crown/guess-check)** — تثبیت دستی چند رأس و بررسی بازگشتی بقیهٔ رئوس (به همراه زیرپوشهٔ `fix1/`).
- **[`guesses/`](../../Graceful/crown/conjecture-search)** — آزمودن حدس‌های ساختاری خاص؛ از جمله `guess1/` با فرض $u$ نزولی متوالی از $n^2+n$.
- **[`bahar/`](../../Graceful/visualization)** — ابزار بصری‌سازی Raylib (`tb.cpp`) برای رسم نمودار فراوانی برچسب‌ها از خروجی‌های `3.txt`–`5.txt`.

### ب) حل‌کننده‌های Wavefront برای اعلاگراف با هستهٔ دوری (Circulant)
- **[`testing_with_p/`](../../Graceful/circulant/wavefront)** — نسخهٔ اولیهٔ چندنخی `PureWavefrontSolver` برای هستهٔ دوری $(n,t)$ (تک‌مسیر متصل؛ دارای جواب ذخیره‌شده برای $n=8, t=7$) و اسکریپت `visualize.py`.
- **[`fixed_connected_method/`](../../Graceful/circulant/fixed-connected)** — نسخهٔ تکمیل‌شدهٔ `PureWavefrontSolver` با افزودن مسیر جفت‌های شناور (Track 2) و فیلتر پیش‌ینی زوجیت رزا (`check_rosa_parity`).

### پ) پژوهش گریسفول: گراف تاجی، اعلاگراف $t=1$ و $t\ge 2$، و هسته‌های ۲-منتظم
- **[`mehrshad/`](../../Graceful/ala/mehrshad)** — تحلیل کامل گراف تاجی $\mathrm{Cr}(n+1)$: اثبات هم‌ریختی با $K_{n+1,n+1}-I$، حل‌کنندهٔ `crown_wave.cpp`، رد حدس قدیمی با کشف `0` جواب در $n=9$ ($9.1\times 10^{10}$ گره)، جواب‌های کامل در [`out/`](../../Graceful/ala/mehrshad/out) و [`found/`](../../Graceful/ala/mehrshad/found)، و گزارش‌های [`ANALYSIS.md`](../../Graceful/ala/mehrshad/ANALYSIS.md)، [`CONJECTURES.md`](../../Graceful/ala/mehrshad/CONJECTURES.md)، [`PAPER.md`](../../Graceful/ala/mehrshad/PAPER.md).
- **[`mehrshad/Graceful_Ala/`](../../Graceful/ala/mehrshad/Graceful_Ala)** — اثبات گریسفول بودن $\mathrm{Ala}(m, G_{\mathrm{match}}, k)$ برای $t=1$ (تکمیل شکاف $n$ فرد با `constructO`)، خانواده‌های `T`, `R`, `S` برای هستهٔ دوری $t\ge 2$، سرشماری و طبقه‌بندی `tgen/`، و گزارش [`Graceful_Ala_fa.pdf`](../../Graceful/ala/mehrshad/Graceful_Ala/Graceful_Ala_fa.pdf).
- **[`mehrshad2/`](../../Graceful/ala/mehrshad2)** — ادامهٔ جامع پژوهش برای **`t=2` و هستهٔ دلخواه ۲-منتظم** (اجتماع مجزای دورهای زوج $\bigcup C_{2r_i}$): فرمول‌ها و اثبات‌های فارسی، ادغام سه‌یاله، بذرهای نامحدود در $m,k$، پوشش تمام هسته‌های تک‌دوری زوج برای $4\le n\le 34$ و تمام $m,k$، و اجرای واقعی کنترل‌شدهٔ PySR. نقشهٔ اصلی در [`mehrshad2/RESEARCH_MAP_FA.md`](../../Graceful/ala/mehrshad2/RESEARCH_MAP_FA.md) و وضعیت در [`mehrshad2/STATE_FA.md`](../../Graceful/ala/mehrshad2/STATE_FA.md).

### ت) پژوهش‌های کوردیال، $\mathbb{Z}_3$-کوردیال (جمعی) و ۳-equitable (تفاضلی)
- **[`Cordial/`](Cordial)** — مخزن اولیهٔ کوردیال که اکنون نقش **مرجع خواندنیِ دارای گواهِ SHA-256** را نیز دارد (`source_inventory.json`):
  - [`Cordial/2-cordial/`](../../Cordial/2-cordial/legacy): جست‌وجوی جامع ۲-کوردیال برای $1\le m,n,k\le 7, t<n$ (۲۰۱۶ نمونه: ۱۷۴۶ کوردیال / ۲۷۰ ناکوردیال) + نمودارها.
  - [`Cordial/3-cordial/`](../../Cordial/3-cordial/legacy): اسکن اولیهٔ ۳-equitable (`cap7`) و سپس شاخه‌های تصحیح‌شده در [`Cordial/3-cordial/mehrshad/`](../../Cordial/3-cordial/legacy/mehrshad) و [`bahar/mehrshad/`](../../Cordial/3-cordial/legacy/mehrshad/bahar/mehrshad) (دسته‌بندی کامل $t=1$ تا $n\le 24$ و $t$ کلی تا $n\le 8$، خروجی‌های PDF فارسی `Ala_t1_3cordial_fa.pdf` و `Ala_general_t_3cordial_fa.pdf`).
  - [`Cordial/mehrshad/`](../../Cordial/3-cordial-additive/legacy): تحلیل و ساخت $\mathbb{Z}_3$-کوردیال جمعی (`(f(u)+f(v)) mod 3`) شامل اثبات کامل $t=1$ و مقالهٔ `Ala_3Cordial_FA.tex/pdf`.
- **[`3cordial/`](3cordial)** — ادامهٔ ساختاریافته و جداسازی‌شدهٔ مدل‌های سه‌برچسبی:
  - فایل‌های ریشه (`a.cpp`، `explanation.md`، `3cordial.txt`): مدل‌سازی CSP برای ۳-equitable ($t=1$).
  - [`3cordial/mehrshad/3cordial/`](../../Cordial/3-cordial/research): ادامهٔ ۳-equitable تفاضلی و زیرشاخهٔ [`modular_t1/`](../../Cordial/3-cordial/research/modular_t1) (دسته‌بندی بستهٔ $n=1\dots 6$ برای همهٔ $m,k>0$، تناوب دُم دورهٔ ۳ برای $n$ کلی).
  - [`3cordial/mehrshad/3cordial_j/`](../../Cordial/3-cordial-additive/research): ادامهٔ $\mathbb{Z}_3$-کوردیال جمعی (پوشش کامل $t\in\{1,2,n-2,n-1,n\}$، همهٔ $n\le 9$، درجهٔ ۳ و ۷ در $n=10$، فروکاست عمومی به لم $L$، پوشش‌های منتظم `continuation_20261115/`، و گزارش ۴۱صفحه‌ای `PROOF_general_fa.pdf`).
  - [`3cordial/mehrshad/Book/`](../reference-notes) و [`3cordial/mehrshad/review/`](../source-audits): خلاصهٔ منابع PDF و بررسی تغییرنکردن ۴۶۵۷ فایل مرجع `Cordial/`.

---

## ۳. خلاصهٔ مهم‌ترین نتایج قطعی مخزن

1. **گراف تاجی $G_n = \mathrm{Cr}(n+1)$ (Graceful):** تعداد مدارهای کانونی برای $n=2\dots 10$ به‌ترتیب **`0, 54, 138, 114, 0, 2, 2, 0, 0`** است؛ $n=9$ شرط رزا را نقض نمی‌کند اما هیچ برچسب‌گذاری گریسفولی ندارد (`mehrshad/ANALYSIS.md`).
2. **اعلاگراف $t=1$ (Graceful):** $\mathrm{Ala}(m, G_{\mathrm{match}}, k)$ گریسفول است اگر و تنها اگر نقیض شرط «$n \equiv 2 \pmod 4$ و $m,k$ هر دو فرد» برقرار باشد (`mehrshad/Graceful_Ala/`).
3. **اعلاگراف $t=2$ با هستهٔ دلخواه ۲-منتظم (Graceful):** پوشش تحلیلی کامل برای همهٔ هسته‌های $n\in\{3,4,6,10,14\}$ و همهٔ $m,k\ge 1$، همهٔ هسته‌های $3\le n\le 14$ با $\min(m,k)=1$، $3\le n\le 12$ با $\min(m,k)\le 2$، $3\le n\le 10$ با $\min(m,k)\le 3$، و تمام هسته‌های تک‌دوری زوج $4\le n\le 34$ برای همهٔ $m,k$ (`mehrshad2/`).
4. **$\mathbb{Z}_3$-کوردیال جمعی:** برای $t\in\{1,2,n-2,n-1,n\}$، همهٔ هسته‌های $n\le 9$، هسته‌های دوری با $3\mid n$، و هسته‌های مکعبی $n=10$ (و متممشان) با همهٔ $m,k\ge 1$ اثبات شده است؛ قضیهٔ جایگزینی منتظم و فروکاست عمومی به لم $L$ نیز ثبت شده‌اند (`3cordial/mehrshad/3cordial_j/`).
5. **۳-equitable تفاضلی:** برای $t=1$ در $n=1\dots 6$ دسته‌بندی کامل (برای تمام $m,k\ge 1$) اثبات شده؛ تناوب دُم دورهٔ ۳ برای $n$ کلی، خانواده‌های نامتناهی هستهٔ عمومی و قضیه‌های زوجیت و ۲-ادیک نیز ثابت شده‌اند (`Cordial/3-cordial/mehrshad/bahar/mehrshad/` و `3cordial/mehrshad/3cordial/`).

---

## ۴. ابزارها و نحوهٔ ساخت و اجرا

- **کامپایلر C++:** `C:\msys64\ucrt64\bin\g++.exe` (پیکربندی پیش‌فرض در [`.vscode/tasks.json`](../../.vscode/tasks.json))؛ برای اجرا در ویندوز/Git-bash استفاده از `-static` و `-std=c++17` (یا `-std=c++20`) توصیه می‌شود.
- **پایتون:** اسکریپت‌های اعتبارسنجی و فرمولی عمدتاً فقط به کتابخانهٔ استاندارد Python 3 نیاز دارند؛ کشف MILP در `mehrshad2/` از Python 3.12 + SciPy و PySR از محیط محلی `mehrshad2/pysr_runtime/` استفاده می‌کند.
- **احتیاط مرجع:** تغییر یا جابه‌جایی فایل‌های موجود در `Cordial/` و فایل‌های اصلی `3cordial/` (`a.cpp`, `explanation.md`, `3cordial.txt`) باعث شکست تطبیق SHA-256 در `3cordial/mehrshad/review/verify_sources.py` می‌شود؛ مستندات جدید صرفاً به‌صورت `README.md` اضافه شده‌اند.
