# t1 — اثبات و راستی‌آزمایی کامل اعلاگراف با هستهٔ تطابق (`t = 1`)

- [`t1_construct.cpp`](t1_construct.cpp): ساخت‌های `constructE` ($m$ زوج، قضیه ۳.۱ علائیان–کاهنی)، `constructO` ($n$ فرد، ساخت جدید این پروژه)، `constructQ` ($n \equiv 0\pmod 4$، قضیه ۴.۳ علائیان–کاهنی) و وارونگی لایه (`E'`) را همراه با شرط رزا برای $1 \le n \le 60$ و $1 \le m,k \le 40$ اجرا کرده و تک‌تک برچسب‌گذاری‌ها را با `verifyGraceful` راستی‌آزمایی می‌کند.
- خروجی‌ها در [`../results/t1_summary.txt`](../results/t1_summary.txt) (۹۰٬۰۰۰ گریسفول، ۶٬۰۰۰ رزا، ۰ شکست) و [`../results/t1_labelings.txt`](../results/t1_labelings.txt) ذخیره می‌شوند.
