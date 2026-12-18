# برچسب‌گذاری درجهٔ چهار و مکمل آن

برنامه با پایتون ۳٫۱۲ و کتابخانهٔ استاندارد اجرا می‌شود. از پوشهٔ همین فایل اجرا کنید. خروجی را در مسیر دلخواه خود بنویسید.

```powershell
python -B solve.py ../../04_graphs/unrestricted_t4_focus/n11.json 1 1 "$env:TEMP/ala_n11_result.json"
python -B verify_six.py
python -B validate.py
```

ورودی JSON دارای adjacency است. هر سطر همسایه‌های یک رأس B در بخش C با شماره‌گذاری از صفر را می‌دهد. دو عدد بعدی اندازهٔ A و D هستند. برای درجهٔ ۴ و مکملش همهٔ اندازه‌ها حل شده‌اند. برای d=min(t,n−t)≥5 و n>(6d−1)(d²−d+1) نیز ساخت عمومی داریم. بیرون دامنهٔ این برنامه UNKNOWN فقط به معنای خارج از دامنه است. روش‌های پیشین در پوشهٔ continuation_cycle_lengths در دسترس‌اند.

- solve.py برچسب نهایی و شمارش مستقیم یال‌ها و رأس‌ها را می‌دهد. به core_completion.py و finish_core.py و exact_ala.py در پوشهٔ هم‌سطح continuation_20261216_unrestricted_outer وابسته است.
- verify_six.py گواه فشرده را به طور قطعی و مستقل از جست‌وجو کنترل می‌کند. از حالت بهینه‌سازی پایتون استفاده نکنید. گواه‌ها در 03_certificates/unrestricted_t4_focus قرار دارند.
- small.py حالت‌های فشرده را می‌سازد و validate.py کلیدهای آن‌ها، برچسب‌ها، مکمل، جدول بیرونی، تغییر ترتیب نام‌ها و نمونه‌های درجهٔ بالاتر را بررسی می‌کند.
- generate.py و patterns.py فقط برای بازسازی گواه شش‌ستونی هستند. در یک پوشهٔ کاری خالی، فایل generate.py را با مسیر کامل اجرا کنید. خروجی eight.bin.gz در پوشهٔ جاری نوشته می‌شود. برای بررسی روزمره، اجرای verify_six.py کافی است.

[برهان](../../01_proofs/unrestricted_t4_focus/PROOF_fa.md) | [نمونه](../../04_graphs/unrestricted_t4_focus/n11.json) | [کنترل](../../05_validation/unrestricted_t4_focus/replay.txt)
