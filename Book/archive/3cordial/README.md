# 3cordial — مدل‌سازی جبری و ادامهٔ پژوهش ۳-کوردیال (تفاضلی و جمعی)

این پوشه هم مدل‌سازی پایهٔ CSP برای برچسب‌گذاری ۳-کوردیال تفاضلی (`t=1`) و هم ادامهٔ منظم و تفکیک‌شدهٔ هر دو تعریفِ جمعی و تفاضلی را در [`mehrshad/`](mehrshad) در بر می‌گیرد.

## فایل‌های ریشه (حافظ مرجع SHA-256)

- [`explanation.md`](../../../Cordial/3-cordial/early/explanation.md): مدل‌سازی جبری برچسب‌گذاری ۳-کوردیال با متغیرهای شمارش $(x_i, y_i, z_i, w_i, y_i z_j)$ و تحلیل محدودیت‌های ظرفیت و تطابق توپولوژی برای $T > 1$.
- [`a.cpp`](../../../Cordial/3-cordial/early/a.cpp): جست‌وجوی جامع دقیق روی دستگاه متغیرهای شمارشی برای $t=1$ و $1 \le M, N, K \le 8$ (۵۱۲ نمونه).
- `a.exe`: باینری کامپایل‌شدهٔ `a.cpp`.
- [`3cordial.txt`](../../../Cordial/3-cordial/early/3cordial.txt): خروجی کامل ۵۱۲ نمونه از اجرای `a.cpp`.

## زیرپوشهٔ اصلی ادامهٔ پژوهش

- **[`mehrshad/`](mehrshad)**:
  - [`mehrshad/3cordial/`](../../../Cordial/3-cordial/research): ادامهٔ ۳-کوردیال **تفاضلی** ($|f(u)-f(v)|$) و دسته‌بندی پیمانه‌ای `modular_t1/`.
  - [`mehrshad/3cordial_j/`](../../../Cordial/3-cordial-additive/research): ادامهٔ ۳-کوردیال **جمعی** ($(f(u)+f(v))\bmod 3$) و تکمیل درجات میانی + گزارش جامع `PROOF_general_fa.pdf`.
  - [`mehrshad/Book/`](../../reference-notes) و [`mehrshad/review/`](../../source-audits): منابع PDF و بررسی تغییرنکردن فایل‌های مرجع `Cordial/`.
