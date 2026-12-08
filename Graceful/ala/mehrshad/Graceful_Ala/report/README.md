# report — تولید و ساخت گزارش فارسی `Graceful_Ala_fa.pdf`

این پوشه ابزارهای ساخت گزارش فارسی پروژهٔ `Graceful_Ala` را نگهداری می‌کند:

- [`gen_report.cpp`](gen_report.cpp): خروجی‌های `../results/*.txt` و پوشه‌های `../tgen/{sa_ext,census,cls}` را خوانده و بخش‌های HTML خودکار را درون زیرپوشهٔ [`gen/`](gen) (`summary.html`, `t1_table.html`, `example_T.html`, `example_t2.html`, `computational.html`, `status.html`, `appendix.html`) تولید می‌کند.
- [`head.html`](head.html), [`body1.html`](body1.html), [`body2.html`](body2.html), [`graceful_ala_fa.src.html`](graceful_ala_fa.src.html): قالب‌ها و متن اصلی گزارش فارسی با نشانگرهای `<!--INC:...-->`.
- [`assemble.cpp`](assemble.cpp): شامل‌کردن تکه‌های `gen/*.html` و تعبیهٔ فونت `XB Yas.ttf` به‌صورت Base64 درون خروجی نهایی [`graceful_ala_fa.html`](graceful_ala_fa.html) برای تبدیل به `../Graceful_Ala_fa.pdf` با Chrome headless.
