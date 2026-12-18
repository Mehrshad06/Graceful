# Amir complete-block construction: source review

[گزارش اصلی](Project.pdf): بررسی PDF و پیام، فرمول چهار لایه، اثبات کامل و تطبیق مثال.

**نتیجه:** فرمول PDF درست است؛ عبارت D در پیام با آن تفاوت دارد. فرمول درست در خود دست‌نویس امیر آمده است.

- Sources: اصل PDF، تصویر دو صفحه، رونویسی فرمول‌ها و متن پیام.
- Code: کد C++، فایل اجرایی و بررسی مستقل پایتون.
- Examples: مثال صفحهٔ دوم با تمام ۶۶ اختلاف و مثال نقض عبارت پیام.
- Verification: خروجی کنترل‌های عددی و بررسی PDF.
- Updated_Previous_Reports: گزارش‌های قبلی با اصلاح نسبت‌دادن فرمول بر اساس سند تازه.

اجرای بررسی: در Code فرمان `verify_amir.exe --test` و سپس `python independent_verify.py` را اجرا کنید. ساخت مثال: `verify_amir.exe --construct 3 2 2 5`.
