# راهنمای فایل‌های جدید

نقشهٔ کلیِ پژوهش: **RESEARCH_MAP_FA.md**. تازه‌ترین قضیه: **تمام هسته‌های تک‌دوری با n زوج از ۴ تا ۳۴، برای هر m,k مثبت**؛ فرمول و اثبات فارسی در **PROOFS_FA_connected_even_through34.md**. روشِ جمع اختلاف‌ها و انتقالِ یال‌ها در **PROOFS_FA_moment_guidance.md** و **PROOFS_FA_three_edge_core_trades.md** آمده است.

فرمول‌های تازه با **تمام m,k مثبت**: **PROOFS_FA_new_full_outer.md**؛ پنج هستهٔ n=8 و دو هسته در n=16,20. اثبات مستقیمِ تک‌دوری n=8: **PROOFS_FA_n8_connected_all_outer.md**؛ اجرا **new_full_outer_formulas.py**.

پیشرفتِ جدیدِ دو اندازهٔ بیرونی: **PROOFS_FA_two_outer_progress.md**؛ تمام هسته‌های ۳<=n<=۱۰ با min(m,k)<=3 و ۳<=n<=۱۲ با min(m,k)<=2. اجراگرِ مشترک: **basic_proved_formulas.py**؛ جدول و اثبات سطرها: **PROOFS_FA_small_outer_catalog.md**.

تازه‌ترین قضیه: **تمام هسته‌ها برای ۳<=n<=۱۴ با min(m,k)=1**؛ فرمول و اثبات فارسی در **PROOFS_FA_one_outer_through14.md** و اجرا در **one_outer_through14.py**. پارامترِ بیرونیِ دیگر نامحدود است.

گزارشِ اجرای موفقِ واقعیِ PySR، بازسازیِ گویا و گواهیِ همانی: **PYSR_RESULT_FA.md**. این کنترل بازیابیِ یک فرمولِ معلوم است؛ نتایج تازهٔ n=5 و n=7,8,9 اثبات‌های جداگانه دارند.

فرمول و اثباتِ فارسیِ تمام هسته‌های n=7,8,9 با یک اندازهٔ بیرونی ۱: **PROOFS_FA_finite_one_outer.md**؛ اجرا **finite_one_outer_catalog.py**.

تازه‌ترین مرزِ n=5: برای هر دو هسته، min(m,k)<=8؛ اثباتِ مرحلهٔ تازه در **PROOFS_FA_n5_k8.md** است. مسیرِ نصب و اجرای PySR در **PYSR_RESEARCH_FA.md** توضیح داده شده؛ وضعیتِ واقعیِ اجرا در `results/pysr_research_status.json` ثبت می‌شود.

شروعِ مطالعهٔ فارسی: **PROOFS_FA_COLLECTION.md**؛ تعریف، فرمول‌ها و اثبات‌های اصلی در یک متن گردآوری شده‌اند. فرمولِ درخواستیِ حالتِ دوستتان با اثبات کامل در **FORMULA_FA_m1_k1_n4w2.md** است. نتیجهٔ تازهٔ اندازهٔ بیرونی ۷ در **PROOFS_FA_n5_k7.md** آمده است.

وضعیت فعلی و حدودِ دقیقِ نتیجه‌ها: **STATE_FA.md**. هدف کلی هنوز حل نشده است.

نتیجه‌های تازهٔ دارای فرمول و اثبات:

- `n5_frontier_formulas.py` و `documents/proofs/PROOFS_n5_frontier.md`: هر دو هستهٔ n=5 برای min(m,k)<=6، و هستهٔ تک‌دوری برای min(m,k)<=8؛ پارامتر دیگر نامحدود است.
- `documents/proofs/PROOFS_n5_fixed_outer5.md`: فرمول کوتاه و اثبات مستقیم برای C4 اجتماع C6، یک اندازهٔ بیرونی ۵ و اندازهٔ دیگر دلخواه.
- `proved_periodic_formulas.py` و `documents/research-notes/PROVED_PERIODIC_FORMULAS_FA.md`: ۳۷ گواهیِ مستقل از جست‌وجو، از جمله هسته‌های تک‌دوری n=19,23,27 با یک اندازهٔ بیرونی زوج.
- `fixed_outer_formulas.py`: ۳۴ بذر و فرمولِ گسترش m نامحدود، با کنترلِ وارونگیِ مؤلفه‌به‌مؤلفه.
- `affine_strip_certificate.py`، `affine_lift_milp.py` و `documents/proofs/PROOFS_affine_strip_certificate.md`: روش جدیدِ هویت مرزهای تصاعد، با شیب‌های دلخواه و تصاعدهای عبوری از C؛ اثبات دقیق از بهینه‌ساز مستقل است.
- `n3_all_outer.py` و `documents/proofs/PROOFS_n3_all_outer.md`: تمام m,k مثبت برای n=3.
- `n4_all_cores.py` و `documents/proofs/PROOFS_n4_all_cores.md`: تمام m,k مثبت و هر دو هستهٔ ممکن برای n=4.
- `n6_all_cores.py` و `documents/proofs/PROOFS_n6_all_cores.md`: تمام m,k مثبت و هر چهار هستهٔ ممکن برای n=6، از جمله دو C6.
- `odd_cycle_even_outer.py` و `documents/proofs/PROOFS_odd_cycle_even_outer.md`: هستهٔ تک‌دوری n=5 یا11، با حداقل یکی از m,k زوج؛ گزارش فارسی `documents/research-notes/RESULT_PERIODIC_FA.md`.
- `periodic_prefix.py`، `periodic_multi.py` و `documents/proofs/PROOFS_periodic_certificates.md`: بررسیِ بدون جست‌وجوی گواهی‌های تناوبی برای پارامتر نامحدود، با کنترل مستقلِ برخورد رأس‌ها و اختلاف یال‌ها.
- `connected_one_outer.py` و `documents/proofs/PROOFS_connected_one_outer.md`: هستهٔ تک‌دوری برای هر n>=3، با m=1 یا k=1 و لایهٔ بیرونی دیگر دلخواه.
- `permutation_lifts.py`، `documents/proofs/PROOFS_odd_cycle_lifts.md` و جدول‌های `documents/proofs/LIFT_CATALOGUE_7.md` / `documents/proofs/LIFT_CATALOGUE_9.md`: تغییر طول و افراز مؤلفه‌های بذرهای واجد شرایط، با اثبات دقیق و گواهی‌های متناهی کامل برای دو ضریب ثابت.
- `additive_lift_generators.py` و `documents/proofs/PROOFS_uniform_odd_splitting.md`: هر ضریب فرد s>=21، با حد خطی 3s-2 برای نیم‌طول کافیِ بذر؛ ساخت بدون جست‌وجو.
- `hybrid_R_formulas.py` و `documents/proofs/PROOFS_hybrid_R.md`: قالب دومِ مستقل از m,k با اختلاف‌های دارای حفره‌های معلوم.
- `documents/proofs/PROOFS_parity_necessary_test.md`: اثبات اینکه آزمون معمول زوج‌وفرد، موردِ غیرگریسفول برای این خانواده تشخیص نمی‌دهد؛ این نتیجه، اثباتِ کافی‌بودن نیست.

اجرای چهار برنامهٔ فرمولیِ نخست فقط به پایتون استاندارد نیاز دارد؛ نتیجه‌های بررسی مستقل و مثال‌ها در `results` ذخیره می‌شوند. این‌ها برنامهٔ جست‌وجوی حدسی نیستند؛ مستقیماً از پارامترها برچسب می‌سازند.

شروع مطالعه: REVIEW_FA.md (گزارش فارسی، تعریف تأییدشدهٔ هستهٔ دلخواه، نتایج و پیشنهاد PySR).

تمام مسیرهای نسبی این راهنما نسبت به `C:\0Me\IUST\Graceful\Graceful\ala\mehrshad2` هستند.

## زیرپوشه‌های این مسیر

- [`audit/`](audit): صورت‌برداری SHA-256 فایل‌های پیشین مخزن (`inventory.json`)، نمایهٔ کدها (`source_outline.json`)، متن استخراج‌شدهٔ PDFها (`pdf_text/`) و تصاویر بازبینی (`pages/`).
- [`pysr_data/`](pysr_data): مجموعهٔ دادهٔ کنترل `R_low_branch.csv` و تنظیمات آزمایش PySR (`experiment.json`).
- [`pysr_runtime/`](pysr_runtime): محیط محلی ایزولهٔ Python + Julia 1.11.9 + PySR 2.7.2 (در `.gitignore` ثبت شده است).
- [`results/`](results): ۳۰۳ فایل خروجی و گواهی (JSON، CSV، لاگ و شاهدهای فشردهٔ `.json.gz`) به‌همراه خروجی اجرای PySR در `pysr_runs/`.

- audit_project.py: موجودی، SHA-256 فایل‌های قدیمی و استخراج متن PDFها؛ به pypdf احتیاج دارد.
- source_outline.py: نمایهٔ خودکار کدها و اسناد قدیمی؛ برای چاپ فارسی با `python -X utf8` اجرا شود.
- audit_t2.py: بازنویسی مستقل ساخت‌های دوری R/S و بررسی گواهی‌های قبلی؛ فقط کتابخانهٔ استاندارد پایتون.
- t2_exact.cpp: حل‌کنندهٔ هستهٔ اجتماع دورهای زوج؛ ایدهٔ wavefront برگرفته از کد قبلی، بدون فرض چرخش سراسری هسته.
- general_t2.py: افرازهای n، ساخت گراف، وریفایر مستقل و اجرای دسته‌ایِ محدود.
- pysr_experiment.py: آماده‌سازی آزمایش کنترل‌شدهٔ PySR روی یک فرمول **از قبل معلوم**؛ --train به محیط جداگانهٔ PySR/Julia نیاز دارد و هنوز اجرا نشده است.

## بازتولید

```powershell
Set-Location -LiteralPath 'C:\0Me\IUST\Graceful\Graceful\ala\mehrshad2'
& 'C:\msys64\ucrt64\bin\g++.exe' -O2 -static -std=c++17 -Wall -Wextra .\t2_exact.cpp -o .\t2_exact.exe
python .\audit_t2.py
python .\general_t2.py
python .\pysr_experiment.py
```

برای نمونهٔ دو دور C6 و یک C4 (n=8)، m=1 و k=2، سقف ۵ ثانیه:

```powershell
.\t2_exact.exe 1 2 2,3,3 5
```

قالب ورودی: `m k half_lengths_csv seconds symmetry`؛ آرگومان آخر اختیاری و برای حذف همهٔ شکست‌های تقارن برابر ۰ است.

- FOUND: برچسب پیدا شد؛ با general_t2.verify هم بررسی شود.
- UNKNOWN: مهلت تمام شد؛ هیچ نتیجهٔ عدم‌وجودی نمی‌دهد.
- EXHAUSTED: تمام درخت این حل‌کننده تمام شد؛ ادعای منفی مهم باید با بررسی صحت حل‌کننده/روش مستقل همراه شود.

خروجی‌های نتایج در results/ هستند. اجرای مجدد فایل‌های تولیدشدهٔ همین پوشه را به‌روزرسانی می‌کند، اما هیچ فایل قدیمی پروژه را تغییر نمی‌دهد. سقف‌های زمانی باعث می‌شوند تعداد FOUND در اجراهای مختلف اندکی تغییر کند. نتیجهٔ ثبت‌شدهٔ این نوبت: ۱۰۸ FOUND، ۱۲ UNKNOWN، صفر EXHAUSTED در ۱۲۰ مسئله.

خودِ سازنده‌های فرمولی فقط برای **یک دور** به کار می‌روند. general_t2.py و t2_exact.cpp هستهٔ **دلخواه ۲-منتظم** را پوشش می‌دهند. هیچ‌کدام هنوز فرمول و اثبات طبقه‌بندیِ کلیِ مورد نظر نیستند.

## پیشرفت پس از بازخوانی اولیه

برای ادامه ابتدا STATE_FA.md را بخوانید. نتیجه‌های دارای اثبات تازه در PROOFS_replication.md، PROOFS_R_trades.md و PROOF_rejected_AP2.md هستند. جدول فرمول‌های پارامتر یکنواخت در R_TRADE_FORMULAS.md است؛ صحت گواهی‌ها بدون جست‌وجو با verify_trade_certificates.py بررسی می‌شود. هدف طبقه‌بندی برای n و هستهٔ دلخواه هنوز فعال و حل‌نشده است.

## ادامهٔ مرحلهٔ ترکیب

نتیجه‌های بعدی: PROOFS_mixed_replication.md (ترکیب بلوک‌های ناهم‌شکل و فرمول تعداد فردی C4)، PROOFS_outer_extension.md (لم شرطیِ دوطرفه)، PROOFS_gear_route.md (کاهش به پوشش سه‌تایی و مانع‌های قالب). مسیرهای ناموفق و منابع بررسی‌شده در RESEARCH_LOG.md ثبت شده‌اند. وجود فرمول کلی برای n و هستهٔ دلخواه هنوز اثبات نشده است.
