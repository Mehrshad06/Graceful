# mehrshad — برچسب‌گذاری ۳-equitable (تفاضلی) برای اعلاگراف (`t = 1` و آغاز `t ≥ 2`)

این پوشه شاخهٔ تصحیح‌شده و دقیق مدل ۳-کوردیال تفاضلی ($|f(u)-f(v)|$ روی $\{0,1,2\}$) است.

## راهنمای سریع فایل‌ها و زیرپوشه‌ها

- **[`STATUS_ادامه_کار.md`](STATUS_ادامه_کار.md)** ← **مرجع اصلی وضعیت این پوشه** (جمع‌بندی نتایج، اصلاح اشتباه خوش‌بینانهٔ `FINDINGS_t1.md`، ۳ لم بسط و پرسش تناوب).
- [`FINDINGS_t1.md`](FINDINGS_t1.md): یافته‌های اولیهٔ $t=1$ (بخش $n\ge 7$ آن در `STATUS_ادامه_کار.md` اصلاح شده است).
- [`PROOF_NOT_t1.md`](PROOF_NOT_t1.md), `proof_t1.tex`, `proof_t1_fa.tex`, `3_cordeyal.pdf`, `ala_figure_preview.svg`: اثبات ریاضی خانوادهٔ زوجیت برای حالات بدون جواب $t=1$.
- [`README_ساخت_t1.md`](README_ساخت_t1.md): توضیح الگوریتم سازندهٔ صریح [`construct_t1.cpp`](construct_t1.cpp) و خروجی `construct_t1_labelings.txt`.
- [`ala_3_equitable_search.cpp`](ala_3_equitable_search.cpp): جست‌وجوی جامع صحیح تا `CAP=8` با راستی‌آزمای مستقل $3^n$ (۱۳۸۲۴ نمونه: ۱۳۱۰۲ بله / ۷۲۲ نه) → `ala_3_equitable_results.txt` و `ala_3_equitable_with_labelings.txt`.
- `t1_scan.cpp`, `asym_check.cpp`, `boundary.cpp`, `period_check.cpp`: ابزارهای مدل شمارشی $t=1$ برای کشف موارد نامتقارن ($k$ بزرگ) و تحلیل تناوب پیمانهٔ ۶ (`t1_no_cases.txt`, `t1_smalln_k40.txt`).
- **[`bahar/`](bahar)** و **[`bahar/mehrshad/`](bahar/mehrshad)**: ادامهٔ اصلی پژوهش بر مبنای مدل شمارشی `bahar/a.cpp`، شامل دسته‌بندی کامل $t=1$ تا $n\le 24$ و هستهٔ عمومی $t$ تا $n\le 8$ (دو گزارش جامع `Ala_t1_3cordial_fa.pdf` و `Ala_general_t_3cordial_fa.pdf`).
