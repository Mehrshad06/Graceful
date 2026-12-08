# پژوهش ۳ کوردیال جمعی گراف علا

قاعدهٔ یال در این پژوهش جمع دو برچسب رأسی پیمانهٔ سه است. نتیجهٔ بی‌قید برای تمام هسته‌های درجهٔ میانی هنوز اثبات نشده است.

## ساختار تازه

- `research/01_proofs`: متن اثبات‌ها و جدول‌های ثابت.
- `research/02_code`: کدها، سرآیندها، فایل‌های اجرایی و ساخت. ادامهٔ پژوهش در زیرپوشهٔ `continuation_20261115` است تا includeهای نسبی حفظ شوند.
- `research/03_certificates`: گواه‌های واقعی برچسب‌گذاری در قالب TSV.
- `research/04_graphs`: فهرست‌های هسته، نمونه‌ها و ماتریس‌ها.
- `research/05_validation`: خروجی آزمون‌ها و گزارش‌های محاسباتی.
- `research/06_reports`: گزارش قبلی و منبع قابل بازسازی آن.
- `research/07_notes`: یادداشت وضعیت و راهنماهای قدیمی؛ مسیرهای سادهٔ ذکرشده در متن آن‌ها ممکن است تاریخی باشند.
- `legacy/01_documents`, `legacy/02_code`, `legacy/03_results`: اسناد، کدها و نتایج قدیمی؛ برای اعلام وضعیت امروز از آن‌ها به‌تنهایی استفاده نشود.

## ترتیب مطالعه

ابتدا PDF جدید پروژه در پوشهٔ `Book/Mehrshad/3-cordial-additive`، سپس پیوست مستقل آن را بخوانید. اسناد اصلی در `research/01_proofs` عبارت‌اند از `PROOF_t1_fa.md`، `PROOF_t2_dense_fa.md`، `PROOF_middle_progress_fa.md`، `PROOF_core_reduction_fa.md` و `PROOF_fixed_B_obstruction_fa.md`. قضیهٔ جایگزینی در `research/01_proofs/continuation_20261115/PROOF_regular_fibers_fa.md` است.

## اجرای برنامه‌ها از مسیر ریشهٔ همین پوشه

```powershell
& '.\research\02_code\build.ps1'
& '.\research\02_code\sum_t1.exe' --show 4 5 4
& '.\research\02_code\verify_sum_certificates.exe' '.\research\03_certificates\all_n9_certificates.tsv'
& '.\research\02_code\verify_core_packages.exe' '.\research\03_certificates\package_n2_to8_certificates.tsv'
& '.\research\02_code\certify_core_packages.exe' --show '.\research\04_graphs\graphs_refined\g_n10_t3.txt' 100 37 52
& '.\research\02_code\continuation_20261115\build.ps1'
& '.\research\02_code\continuation_20261115\test_search.exe'
```

ورودی و خروجی برنامه‌های جست‌وجو را با مسیر صریح تعیین کنید. دستورات قدیمیِ داخل اسناد، به چیدمان قبلی مربوط‌اند؛ نام فایل‌ها به کمک فهرست انتقال پیدا می‌شود. هیچ گواه یا داده‌ای حذف نشده است. فایل‌های اجرایی قدیمی بایگانی هستند و برای بازتولید، ساخت دوباره از منبع توصیه می‌شود. گزارش قدیمی با `node research/06_reports/pdf_source/build_report.mjs` قابل بازسازی است؛ متغیر محیطی `CODEX_NODE_MODULES` در صورت تغییر محل کتابخانه‌ها قابل تنظیم است.

## کنترل انتقال و تغییرات

فایل `organization_manifest.csv` مسیر قدیم، مسیر جدید، اندازه و SHA256 اولیهٔ تمام فایل‌ها را ثبت می‌کند. انتقال همهٔ فایل‌ها ابتدا با همان SHA256 کنترل شده است. فقط پیوندهای نسبی Markdown و دو اسکریپت ساخت/کنترل گزارش برای مسیرهای جدید اصلاح شده‌اند؛ فهرست دقیق اصلاحات در `organization_changes.json` است. کدهای ریاضی و گواه‌ها بدون تغییر محتوا منتقل شده‌اند.
