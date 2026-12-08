# 2-cordial — بررسی برچسب‌گذاری کوردیال کلاسیک (دودویی) برای اعلاگراف

این پوشه جست‌وجوی جامع برچسب‌گذاری **۲-کوردیال (Cordial)** روی اعلاگراف $\mathrm{Ala}(m, G, k)$ با $f:V\to\{0,1\}$ و وزن یال $|f(u)-f(v)|$ را شامل می‌شود.

## فایل‌ها

| فایل | نقش |
|---|---|
| [`ala_cordial_search.cpp`](ala_cordial_search.cpp) | شمارش همهٔ هسته‌های $t$-منتظم دوبخشی با حفظ دو بخش ($1\le m \le k \le 7$, $2\le n\le 7$, $t<n$) و بررسی دقیق کوردیال‌بودن به‌همراه راستی‌آزمای مستقل |
| [`ala_cordial_results.txt`](ala_cordial_results.txt) | خلاصهٔ نتایج ۲۰۲۶/۲۰۱۶ نمونه: **۱۷۴۶ CORDIAL** و **۲۷۰ NOT CORDIAL** از مجموع **۲۰۱۶ نمونه** (`VERIFICATION: PASSED`) |
| [`ala_cordial_with_labelings.txt`](ala_cordial_with_labelings.txt) | جزئیات ماتریس مجاورت هسته‌ها و برچسب‌گذاری صریح تمام نمونه‌های کوردیال |
| [`analyze_ala_cordiality.py`](analyze_ala_cordiality.py) | اسکریپت تحلیل آماری (`pandas`, `matplotlib`, `numpy`) که نمودارهای PNG را در `ala_cordial_charts/` می‌سازد |
| `ala_cordial_charts/` | ۹ نمودار نرخ و تعداد کوردیال‌بودن بر حسب $m,n,k,t$ و تصویر تجمیعی `ala_cordiality_overview.png` (تولیدشده توسط `analyze_ala_cordiality.py`) |

> **نکته:** درون `ala_cordial_charts/` فایل اضافه‌ای قرار داده نشده تا شماره‌گذاری خودکار فایل‌های خروجی در `analyze_ala_cordiality.py` به هم نخورد.
