# tgen — کشف و دسته‌بندی اعلاگراف دوری برای `t ≥ 2`

این پوشه کدهای جست‌وجو، کشف ساخت‌های پارامتری، لم هسته و دسته‌بندی نمونه‌های کوچک برای اعلاگراف $\mathrm{Ala}(m, \mathrm{Circ}_n(t), k)$ را شامل می‌شود.

## فایل‌های اصلی

| فایل | کاربرد |
|---|---|
| `verify_families.cpp` | راستی‌آزمایی کامل خانواده‌های تحلیلی `T`، `R` و `S` از `../constructions.h` و ذخیره در `../results/tgen_families.txt` و `tgen_labelings.txt` |
| `gsearch.h`, `gsearch.cpp` | حل‌کنندهٔ دقیق جبهه‌ای (`wavefront`) با پشتیبانی از قیدهای `--fix` و `--range` |
| `classify.cpp` | دسته‌بندی جامع یک نمونه با ترتیب اولویت: `ROSA` → `T/R/S/t=1` → `KNOWN` → `EXT` → `SA` → `EXH` |
| `sa.cpp` | تبرید شبیه‌سازی‌شده (Simulated Annealing)؛ با پرچم `--ext` دنبال بذر گسترش‌پذیر در $m$ می‌گردد |
| `corelemma.cpp`, `cl2_t2.cpp`, `cl_even.cpp` | جست‌وجوی جایگشت‌های لم هسته ($\beta, \gamma$) برای تولید دسته‌ای برچسب‌های نامحدود |
| `ansatz.cpp`, `fam_t2k1.cpp`, `fam_wrap.cpp`, `runs.cpp` | جست‌وجوی پوشش دقیق برای الگوهای ساختاری ویژه روی لایهٔ $C$ و $D$ |
| `census.sh`, `ext_one.sh`, `run_one.sh`, `sa_ext_one.sh` | اسکریپت‌های اجرای دسته‌ای روی فهرست نمونه‌های `*_instances.txt` |

## زیرپوشه‌های داده

- `census/`: خروجی‌های `census.sh` در قالب `<n>_<t>_<g>_<gC>.txt` برای $2\le t < n\le 16$ (برخی فایل‌های خالی مربوط به موارد Timeout در اجرای موازی هستند).
- `cls/`: خروجی‌های `classify` برای نمونه‌های کوچک ($n\le 8, m\le k\le 4$).
- `sa_ext/` و `ext/`: گواهی‌های `A-extension` با فرمت `<n>_<t>_<k>.txt` (که از هر کدام برچسب‌گذاری برای تمام $m \ge 1$ نتیجه می‌شود).
- `runs/`: خروجی‌های اجرای تکی `gsearch` روی `instances_small.txt`.
