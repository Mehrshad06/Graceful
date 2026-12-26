# راهنمای بخش ۲۸

از [گزارش و اثبات](Project.pdf) شروع کنید. صفحهٔ ۳ برای انتخاب سطر، صفحات ۴ تا ۶ برای ساخت هسته، صفحات ۷ تا ۹ برای تبدیل به برچسب نهایی و صفحهٔ ۱۰ برای مثال کامل است. ضرایب از صفحهٔ ۱۱ شروع می‌شوند.

در جدول زیر هر پیوند نمونه‌ای قابل بررسی است. در هر پوشه فایل labels.json به ترتیب لایه‌ها و فایل edges.csv شامل دو سر هر یال و اختلاف مطلق است.

| تعداد شش‌دورها | صفحه‌های ضرایب مستقیم | نمونه‌ها |
|---|---|---|
| 2 | 19, 25 | [r=2, m=1, k=2](Cases/s=2/r=2-m=1-k=2/labels.json) و [r=3, m=1, k=2](Cases/s=2/r=3-m=1-k=2/labels.json) |
| 3 | 11 | [r=2, m=3, k=4](Cases/s=3/r=2-m=3-k=4/labels.json) و [r=3, m=3, k=4](Cases/s=3/r=3-m=3-k=4/labels.json) |
| 4 | 19, 25 | [r=2, m=1, k=2](Cases/s=4/r=2-m=1-k=2/labels.json) و [r=3, m=1, k=2](Cases/s=4/r=3-m=1-k=2/labels.json) |
| 5 | 11, 12 | [r=2, m=3, k=4](Cases/s=5/r=2-m=3-k=4/labels.json) و [r=3, m=3, k=4](Cases/s=5/r=3-m=3-k=4/labels.json) |
| 6 | 19, 21 | [r=2, m=1, k=2](Cases/s=6/r=2-m=1-k=2/labels.json) و [r=3, m=1, k=2](Cases/s=6/r=3-m=1-k=2/labels.json) |
| 7 | 12 | [r=2, m=3, k=4](Cases/s=7/r=2-m=3-k=4/labels.json) و [r=3, m=3, k=4](Cases/s=7/r=3-m=3-k=4/labels.json) |
| 8 | 20 | [r=2, m=1, k=2](Cases/s=8/r=2-m=1-k=2/labels.json) و [r=3, m=1, k=2](Cases/s=8/r=3-m=1-k=2/labels.json) |
| 9 | 13 | [r=2, m=3, k=4](Cases/s=9/r=2-m=3-k=4/labels.json) و [r=3, m=3, k=4](Cases/s=9/r=3-m=3-k=4/labels.json) |
| 10 | 20, 22 | [r=2, m=1, k=2](Cases/s=10/r=2-m=1-k=2/labels.json) و [r=3, m=1, k=2](Cases/s=10/r=3-m=1-k=2/labels.json) |
| 11 | 13, 14 | [r=2, m=3, k=4](Cases/s=11/r=2-m=3-k=4/labels.json) و [r=3, m=3, k=4](Cases/s=11/r=3-m=3-k=4/labels.json) |
| 12 | 20 | [r=2, m=1, k=2](Cases/s=12/r=2-m=1-k=2/labels.json) و [r=3, m=1, k=2](Cases/s=12/r=3-m=1-k=2/labels.json) |
| 13 | 14 | [r=2, m=3, k=4](Cases/s=13/r=2-m=3-k=4/labels.json) و [r=3, m=3, k=4](Cases/s=13/r=3-m=3-k=4/labels.json) |
| 14 | 21 | [r=2, m=1, k=2](Cases/s=14/r=2-m=1-k=2/labels.json) و [r=3, m=1, k=2](Cases/s=14/r=3-m=1-k=2/labels.json) |
| 15 | 15 | [r=2, m=3, k=4](Cases/s=15/r=2-m=3-k=4/labels.json) و [r=3, m=3, k=4](Cases/s=15/r=3-m=3-k=4/labels.json) |
| 16 | 21 | [r=2, m=1, k=2](Cases/s=16/r=2-m=1-k=2/labels.json) و [r=3, m=1, k=2](Cases/s=16/r=3-m=1-k=2/labels.json) |
| 17 | 15, 16 | [r=2, m=3, k=4](Cases/s=17/r=2-m=3-k=4/labels.json) و [r=3, m=3, k=4](Cases/s=17/r=3-m=3-k=4/labels.json) |
| 18 | 22, 23 | [r=2, m=1, k=2](Cases/s=18/r=2-m=1-k=2/labels.json) و [r=3, m=1, k=2](Cases/s=18/r=3-m=1-k=2/labels.json) |
| 19 | 16 | [r=2, m=3, k=4](Cases/s=19/r=2-m=3-k=4/labels.json) و [r=3, m=3, k=4](Cases/s=19/r=3-m=3-k=4/labels.json) |
| 20 | 23 | [r=2, m=1, k=2](Cases/s=20/r=2-m=1-k=2/labels.json) و [r=3, m=1, k=2](Cases/s=20/r=3-m=1-k=2/labels.json) |
| 21 | 17 | [r=2, m=3, k=4](Cases/s=21/r=2-m=3-k=4/labels.json) و [r=3, m=3, k=4](Cases/s=21/r=3-m=3-k=4/labels.json) |
| 22 | 22, 24 | [r=2, m=1, k=2](Cases/s=22/r=2-m=1-k=2/labels.json) و [r=3, m=1, k=2](Cases/s=22/r=3-m=1-k=2/labels.json) |
| 23 | 17, 18 | [r=2, m=3, k=4](Cases/s=23/r=2-m=3-k=4/labels.json) و [r=3, m=3, k=4](Cases/s=23/r=3-m=3-k=4/labels.json) |
| 24 | 24 | [r=2, m=1, k=2](Cases/s=24/r=2-m=1-k=2/labels.json) و [r=3, m=1, k=2](Cases/s=24/r=3-m=1-k=2/labels.json) |
| 25 | 18 | [r=2, m=3, k=4](Cases/s=25/r=2-m=3-k=4/labels.json) و [r=3, m=3, k=4](Cases/s=25/r=3-m=3-k=4/labels.json) |
| 26 | 23, 24 | [r=2, m=1, k=2](Cases/s=26/r=2-m=1-k=2/labels.json) و [r=3, m=1, k=2](Cases/s=26/r=3-m=1-k=2/labels.json) |
| 28 | ترکیب، صفحهٔ ۶ | [r=3, m=1, k=2](Cases/s=28/r=3-m=1-k=2/labels.json) |
| 30 | ترکیب، صفحهٔ ۶ | [r=3, m=1, k=2](Cases/s=30/r=3-m=1-k=2/labels.json) |
| 50 | ترکیب، صفحهٔ ۶ | [r=3, m=1, k=2](Cases/s=50/r=3-m=1-k=2/labels.json) |
| 100 | ترکیب، صفحهٔ ۶ | [r=3, m=1, k=2](Cases/s=100/r=3-m=1-k=2/labels.json) |

## اجرای برنامه

ترتیب ورودی‌ها r و s و m و k است. هر چهار سطر خروجی به ترتیب متعلق به A و B و C و D هستند. اندیس‌ها از صفر آغاز می‌شوند.

    .\Code\label.exe 2 3 3 4
    .\Code\label.exe --test
    python Verification/verify.py
    g++ -std=c++20 -O3 Code/label.cpp -o Code/label.exe

هر ورودی حداکثر یک میلیون و تعداد یال‌ها حداکثر پنجاه میلیون است. این حدود اجرایی به قضیه محدودیتی اضافه نمی‌کنند. خروجی خارج از دامنه دربارهٔ گریسفول نبودن گراف حکمی نمی‌دهد. برای یک شش‌دور به بخش ۲۷ و برای دو شش‌دور بدون چهاردور به بخش‌های قبلی مراجعه کنید.

هر ردیف seeds.json به ترتیب شامل تعداد چهاردور اولیه، تعداد شش‌دور، پارامترهای لم، فهرست بتا و فهرست زد است. برای سطر ثابت آرایهٔ پارامترها خالی است.