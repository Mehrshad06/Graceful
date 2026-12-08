# 3-cordial — اسکن اولیهٔ برچسب‌گذاری ۳-equitable (`CAP = 7`)

این پوشه شامل نخستین جست‌وجوی جامع روی مدل **قدرمطلق تفاضل** ($f:V\to\{0,1,2\}$ و برچسب یال $|f(u)-f(v)| \bmod 3$) تا سقف $\mathrm{CAP}=7$ است:

- [`ala_3_cordial_search_cap7.cpp`](ala_3_cordial_search_cap7.cpp): حل‌کنندهٔ DP + کش تکمیل برای $1\le m\le k\le 7$ و $2\le n\le 7$.
- [`ala_3_cordial_results.txt`](ala_3_cordial_results.txt) و [`ala_3_cordial_with_labelings.txt`](ala_3_cordial_with_labelings.txt): خروجی‌های اجرا.

> ⚠️ **هشدار ثبت‌شده در [`mehrshad/FINDINGS_t1.md`](mehrshad/FINDINGS_t1.md):** این نسخه از تقارن‌شکنیِ اشتباه (`b[0]=0` و حذف رنگ ۲ پیش از رنگ ۱) استفاده کرده بود که در مدل $|f(u)-f(v)|$ نامعتبر است و ۱۸ منفی کاذب ایجاد کرد. نسخهٔ کاملاً تصحیح‌شده و تا `CAP=8` در [`mehrshad/`](mehrshad) قرار دارد.
