# logs — گزارش‌های اجرای موازی و جست‌وجوهای جامع

این پوشه لاگ‌های اجراهای جست‌وجوی جامع و موازی گراف تاجی را نگهداری می‌کند:

- [`n8_exhaustive_22workers.log`](n8_exhaustive_22workers.log): خروجی تجمیعی ۲۲ کارگر موازی برای $n=8$ (تأیید کامل کل فضا).
- [`n9_exhaustive_26workers.log`](n9_exhaustive_26workers.log): خروجی تجمیعی ۲۶ کارگر موازی برای $n=9$ ($9.1 \times 10^{10}$ گره، همگی `exhaustive` با **`0 labelings`** — اثبات محاسباتی غیرگریسفول‌بودن $n=9$).
- [`r9_workers/`](r9_workers): خروجی‌های تکه‌تکهٔ ۲۶ کارگر (`r9_0.txt` تا `r9_25.txt`) که از ریشهٔ `mehrshad/` به این پوشه منتقل و مرتب شده‌اند.
- [`sweep.log`](sweep.log): خروجی اجرای `sweep.sh` با سقف ۱۲۰ ثانیه برای $n=9\dots 16$.
- [`wf_multi.log`](wf_multi.log): خروجی آزمایشی `../solvers/wf.exe` برای $n=8,9$.
