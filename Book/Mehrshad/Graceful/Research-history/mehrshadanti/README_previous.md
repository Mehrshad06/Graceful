# پوشهٔ پژوهشی `mehrshadanti` — اثبات‌ها و برچسب‌گذاری‌های جدید برای اعلاگراف‌ها ($t \ge 2$)

تمامی فایل‌ها، کدهای پایتون، اثبات‌های کاملِ ریاضی به فارسی و گزارش‌های راستی‌آزمایی جدید در این پوشه متمرکز شده‌اند (بدون تغییر در پوشه‌های قبلیِ مخزن).

## فهرست فایل‌ها
- [`documents/proofs/PROOFS_FA_sC4_and_n8_completion.md`](file:///C:/0Me/IUST/Graceful/Graceful/ala/mehrshadanti/documents/proofs/PROOFS_FA_sC4_and_n8_completion.md):
  - **قضیه ۱ (تکمیل کامل $n=8, t=2$):** اثبات جبریِ بی‌قیدوشرط برای $4C_4 = [2,2,2,2]$ و **تمام** $m, k \ge 1$ (تنها هستهٔ باقی‌ماندهٔ ۲-منتظم روی $n=8$ در کنار ۶ هستهٔ پیشین).
  - **قضیه ۲ (تحویل ۱-پایین برای خانوادهٔ زوج $s \cdot C_4$):** ساخت صریح برای $w = 3 \dots 12$ یعنی $6C_4$ تا $24C_4$ ($n = 12 \dots 48$) برای **تمام** $m, k \ge 1$.
  - **قضیه ۳ (مانع تناوبی تک‌سرعتی):** اثبات جبری به پیمانهٔ $2M$ دربارهٔ ناممکن بودنِ کاشی‌کاری خطیِ $(S+jM,\, T-jM)$ برای $s \cdot C_4$.
- [`cycle_even_C4_families.py`](file:///C:/0Me/IUST/Graceful/Graceful/ala/mehrshadanti/cycle_even_C4_families.py): پیاده‌سازی فرمول‌های $4C_4 \dots 24C_4$، تابع مستقل `verify_t2_independent`، تطابق متقابل با `mehrshad2/general_t2.py::verify` و ۳ تست منفی.
- [`results/cycle_even_C4_validation.json`](file:///C:/0Me/IUST/Graceful/Graceful/ala/mehrshadanti/results/cycle_even_C4_validation.json): خروجی ثبت‌شدهٔ **۱۲۹۴ بررسی** بدون خطا.
- [`documents/proofs/PROOFS_FA_circulants_and_nongraceful.md`](file:///C:/0Me/IUST/Graceful/Graceful/ala/mehrshadanti/documents/proofs/PROOFS_FA_circulants_and_nongraceful.md):
  - **قضیه ۱ (لم بالابریِ $(1, t)$ با نظم $B < D < C < A$):** تعمیم قالب `(1, t)` برای هر $(n, t)$ با $n \equiv t \pmod 2$ و ($t \mid m$ یا $t \mid k$).
  - **لم ۲:** لم تحویل سطری برای $t = 2h$ و $r = 2w$.
  - **قضیه‌های ۲ تا ۶ (پنج خانوادهٔ نامتناهیِ هستهٔ دوری $\mathrm{Circ}_n(t)$ با $t \mid m$ یا $t \mid k$):**
    - $t=2$ و هر $r = 2w \ge 2$ زوج ($n = 4w$)؛
    - $r=2$ و هر $t = 2h \ge 2$ زوج ($n = 2t$)؛
    - $r=4$ و هر $t = 2h \ge 2$ زوج ($n = 4t$، فرمولِ ۲-ضابطه‌ایِ متقارن برای $t \ge 4$)؛
    - $r=6$ و هر $t = 2h \ge 2$ زوج ($n = 6t$، با $t=2,4,6$ صریح و فرمولِ ۷-ضابطه‌ای برای $t \ge 8$)؛
    - $r=8$ و هر $t = 2h \ge 2$ زوج ($n = 8t$، با $t=2,4,6$ صریح و فرمولِ ۴-ضابطه‌ایِ متقارن برای $t \ge 8$).
  - **قضیه ۷:** بالابری $(2, 3)$ برای هستهٔ دوری فرد $\mathrm{Circ}_n(3)$ در $n \in \{6, 12, 18\}$ برای هر $(3 \mid m,\, 2 \mid k)$ یا $(3 \mid k,\, 2 \mid m)$.
  - **قضیه ۸ (ناگریسفول بودن کلیِ اویلری):** اثبات قطعی ناگریسفول بودن $\mathrm{Ala}(m, G, k)$ برای **تمام** هسته‌های $t$-منتظم دوبخشیِ $G$ هرگاه $n \equiv 2 \pmod 4$ و هر سه مقدار $m, t, k$ فرد باشند (و توضیح مرزِ غیراویلریِ $\mathrm{Cr}(10)$).
- [`circulant_even_families.py`](file:///C:/0Me/IUST/Graceful/Graceful/ala/mehrshadanti/circulant_even_families.py): پیاده‌سازی خانواده‌های بالا + شاهدهای $(4, 10)$ و $(6, 10)$، راستی‌آزمایی یال‌به‌یالِ مستقل `verify_ala_circulant`، تطابق متقابل با `mehrshad2/divisibility_T.py::verify` و ۲ تست منفی.
- [`results/circulant_even_validation.json`](file:///C:/0Me/IUST/Graceful/Graceful/ala/mehrshadanti/results/circulant_even_validation.json): خروجی ثبت‌شدهٔ **۴۱۶ بررسی** بدون خطا.
- [`documents/proofs/PROOFS_FA_n5_C10_complete_and_connected_cycles.md`](file:///C:/0Me/IUST/Graceful/Graceful/ala/mehrshadanti/documents/proofs/PROOFS_FA_n5_C10_complete_and_connected_cycles.md):
  - **قضیه ۱ (تکمیل کامل $C_{10}$ روی $n=5$):** اثبات جبریِ بی‌قیدوشرط برای **تمامی** $(m, k) \in \mathbb{Z}_{\ge 1}^2$ با شاخهٔ جدیدِ $m \ge 3,\, k \ge 1$ در کنار شاخه‌های مرزیِ $m=1$ و $m=2$.
  - **قضیه ۲ (پیشروی $[2, 3]$ به مرز ۸):** بذرِ $(m=5, k=8)$ و تعمیم نامتناهی به $(m \ge 5, k=8)$ و $(m=8, k \ge 5)$.
  - **قضیه ۳ (دورهای متصل زوج تا $n=62$):** گواهی‌های `k_min = 1` برای $n \in \{24, 40, 48, 52, 56, 60\}$ که تمام $4 \le n \le 62$ و هر $m, k \ge 1$ را تکمیل می‌کند.
- [`n5_complete_C10_and_2C_frontier.py`](file:///C:/0Me/IUST/Graceful/Graceful/ala/mehrshadanti/n5_complete_C10_and_2C_frontier.py): پیاده‌سازی و تطابق یال‌به‌یال با `mehrshad2/general_t2.py::verify` و `periodic_prefix.certify` به همراه ۲ تست منفی.
- [`results/connected_certs_24_to_60.json`](file:///C:/0Me/IUST/Graceful/Graceful/ala/mehrshadanti/results/connected_certs_24_to_60.json): گواهی‌های گشتاوری و مبادله‌ای برای $n \in \{24, 40, 48, 52, 56, 60\}$.
- [`results/n5_C10_and_connected_validation.json`](file:///C:/0Me/IUST/Graceful/Graceful/ala/mehrshadanti/results/n5_C10_and_connected_validation.json): خروجی ثبت‌شدهٔ **۴۵۵ بررسی** بدون خطا.
- [`documents/proofs/PROOFS_FA_noncirculant_blowups_and_r12.md`](file:///C:/0Me/IUST/Graceful/Graceful/ala/mehrshadanti/documents/proofs/PROOFS_FA_noncirculant_blowups_and_r12.md):
  - **قضیه ۱ (خانوادهٔ $r=12$، $\mathrm{Circ}_{12t}(t)$):** ۶-ضابطه‌ای صریح برای تمام $t = 2h \ge 12$ و شاهدهای $t \in \{2, 4, 6, 8\}$ برای ($t \mid m$ یا $t \mid k$).
  - **قضیه ۲ (پوشش فردِ تاب‌دار $s$-لایه و بسط $K_{a,a}$):** ساختِ متصل غیردوری $G^{(s, a)}$ با حفظ نظم لایه‌ایِ `B < D < C < A` و قرینهٔ آن `C < A < B < D`.
  - **قضیه ۳ (هستهٔ ۳-منتظمِ غیردوری روی $n=12$):** مبادلهٔ سه‌یالی روی $\mathrm{Circ}_{12}(3)$ برای ($3 \mid m,\, 2 \mid k$) و دوگانِ آن برای ($3 \mid k,\, 2 \mid m$) به‌همراه اثبات عدم هم‌ریختی.
- [`noncirculant_and_r12_families.py`](file:///C:/0Me/IUST/Graceful/Graceful/ala/mehrshadanti/noncirculant_and_r12_families.py): پیاده‌سازی، بررسی مستقل `verify_general_bipartite_ala` (شامل همبندی و انتظام) و ۲ تست منفی.
- [`results/noncirculant_and_r12_validation.json`](file:///C:/0Me/IUST/Graceful/Graceful/ala/mehrshadanti/results/noncirculant_and_r12_validation.json): خروجی ثبت‌شدهٔ **۱۰۵ بررسی** بدون خطا.
- [`documents/proofs/PROOFS_FA_kaheni_extensions_and_complete_blocks.md`](file:///C:/0Me/IUST/Graceful/Graceful/ala/mehrshadanti/documents/proofs/PROOFS_FA_kaheni_extensions_and_complete_blocks.md):
  - **قضیهٔ ۱ (تکمیل کامل $r K_{t,t}$ برای همهٔ $t = 2h \ge 2$ زوج):** برای هر $r \ge 2$ (زوج یا فرد) و ($t \mid m$ یا $t \mid k$) با اندازهٔ بیرونیِ دومِ کاملاً دلخواه (شامل $k$ فرد).
  - **قضیهٔ ۲ (هسته‌های متصلِ غیردوری برای $r = 3s$ و هر $t$ زوج):** مبادلهٔ سه‌یالی + پوشش تاب‌دار + بسط $K_{a,a}$ روی $n = 3ast$.
  - **قضیهٔ ۳ (اسکولم $n = 4s$ با $t^2$-بسط + دو انسداد):** $\mathrm{Ala}(tu, 4s K_{t,t}, t)$ برای هر $s,t,u \ge 1$، مانع اویلریِ $r \equiv 2 \pmod 4$ و اثبات عدم وجود بذر جداشدهٔ $\mathrm{Ala}(3, 4K_2, 3)$.
  - **قضیهٔ ۴ (گسترش $2 K_{3,3}$، $\mathrm{Circ}_8(4)$ و هستهٔ غیردوریِ قضیهٔ ۸):** فرمول‌های خارج از بخش‌پذیری + خانواده‌های متصلِ $n=8as, t=4a$.
- [`kaheni_extensions_and_complete_blocks.py`](file:///C:/0Me/IUST/Graceful/Graceful/ala/mehrshadanti/kaheni_extensions_and_complete_blocks.py): پیاده‌سازی قضایا و بررسی یال‌به‌یالِ مستقل + ۲ تست منفی.
- [`results/kaheni_extensions_validation.json`](file:///C:/0Me/IUST/Graceful/Graceful/ala/mehrshadanti/results/kaheni_extensions_validation.json): خروجی ثبت‌شدهٔ **۱۲۴۴ بررسی** بدون خطا.
- [`verify_mehrshadanti.py`](file:///C:/0Me/IUST/Graceful/Graceful/ala/mehrshadanti/verify_mehrshadanti.py): اجرای کامل تمامی تست‌های پوشه (**۳۵۱۴ بررسی مثبت + ۱۱ تست منفی + ۵ بررسی اویلری**) و تطابق دقیق با هر پنج فایل JSON.

## نحوهٔ اجرای تست‌ها
```powershell
cd C:\0Me\IUST\Graceful\Graceful\ala\mehrshadanti
python verify_mehrshadanti.py
```
