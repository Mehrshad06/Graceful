# review — ممیزی منابع و بررسی تغییرنکردن فایل‌های مرجع `Cordial/`

این پوشه ابزارها و گزارش‌های تطبیق SHA-256 برای اطمینان از دست‌نخوردن تمام فایل‌های مرجع در [`../../../Cordial/`](../archive/Cordial) را نگهداری می‌کند:

- [`verify_sources.py`](verify_sources.py): بررسی هش SHA-256 تمام ۴۶۵۷ فایل ثبت‌شده در [`source_inventory.json`](source_inventory.json)، تولید گزارش [`readonly_verification.txt`](readonly_verification.txt) (`Changed or missing: 0`)، ساخت فهرست کدها در [`source_code_index.md`](source_code_index.md) و تطبیق فهرست گراف‌ها بین `Cordial/` و `3cordial_j/graphs/`.
- [`extract_sources.py`](extract_sources.py): صورت‌برداری اولیهٔ فایل‌ها، استخراج متن دو PDF پوشهٔ `Book/` به `Book/md/` و ثبت هش‌های مرجع.
- [`render_definitions.py`](render_definitions.py): رندر تصویری صفحات تعریف مرجع به `ala_definition_page.png` و `equitable_definition_page.png` جهت بازبینی دقیق.
- [`source_code_index.md`](source_code_index.md): نمایهٔ خودکار ۱۱۳ فایل کد و سند ریاضی قدیمی با نشانگر خودکار نوع قاعده (جمعی در مقابل قدرمطلق تفاضل).
