# گراف علا با هسته‌ی t-منتظمِ دلخواه — برچسب‌گذاری ۳-کوردیال (بخش دوم)

خروجی اصلی: `..\Ala_general_t_3cordial_fa.pdf` (گزارش فارسی: قضیه‌ها، اثبات‌ها، دسته‌بندی کامل برای n ≤ 8).

## نتیجه‌های اصلی
- **قضیه‌ی G2:** برای هر هسته‌ی t-منتظم G، جواب فقط از راهِ «پروفایل» Π(G) (مجموعه‌ی شش‌تایی‌های (q,b,r,c,μ,X)) به G بستگی دارد؛ آزمونِ دقیق و سریع. با جست‌وجوی جامعِ مستقل (۱۳٬۸۲۴ حالت) صفر اختلاف.
- **قضیه‌ی G8 (گراف‌های بزرگ، هر n, t, G):** همه‌چیز با K1* = n(2n−t)/3 تعیین می‌شود؛ دو نوع مانع: زوجیت (K1* فرد) و **مانع تازه‌ی ۲-ادیک** (t زوج و 2^v2(2n−t) > بخش فردِ n).
- **قضیه‌ی G14:** Ala(m, C6, k) برای m, k زوج و 6 | m+k هرگز ۳-کوردیال نیست (اثبات دستی).
- **گزاره‌ی G17:** شکلِ مجانبیِ ناحیه‌ها با فرمول بسته.
- **قضیه‌ی G18:** دسته‌بندی کامل برای همه‌ی n ≤ 8، همه‌ی t، همه‌ی ۳۹۱ هسته.
- **قضیه‌ی G19:** وابستگی به هسته: برای n ≤ 7 و (n=8, t≠4) فقط در چند نقطه‌ی کوچک؛ برای (8,4) داخلِ ناحیه‌ها هم.

## کامپایل (++C)
```
g++ -O2 -static -std=c++17 -pthread <file>.cpp -o <file>.exe
```

## برنامه‌ها
| فایل | کار |
|---|---|
| `gcore.h` | شمارشِ هسته‌ها (با کش در `graphs/`)، پروفایل، حل‌کننده‌ی دقیق، ساخت و راستی‌آزماییِ برچسب، خانواده‌ی F_q |
| `gvalidate.cpp` | مقایسه با جست‌وجوی جامعِ مستقل (`../../../ala_3_equitable_with_labelings.txt`) |
| `gvs_t1.cpp` | مقایسه با حل‌کننده‌ی t=1ی بخش اول (۲۷۰ هزار نقطه، صفر اختلاف) |
| `gthm10.cpp` | آزمونِ قضیه‌ی G8 |
| `gtail.cpp` | آزمونِ قضیه‌ی G13 (دُمِ سطرها) |
| `glemmas.cpp` | آزمونِ لم‌های تقارن/متمم/عضوهای همگانی |
| `gcone.cpp` | گزاره‌ی G17 (مخروط‌های مجانبی) + مقایسه با داده |
| `gclassify.cpp` | دسته‌بندیِ کامل برای یک هسته: `gclassify.exe n t gi 150 6 out.txt [minMrow]` |
| `gzone.cpp` | ناحیه‌ها: `gzone.exe n t gi al ka D|W|V c win out.txt` |
| `run_cls.sh`, `zones_all.sh` | اجرای همه: `./run_cls.sh 2 8` سپس `./zones_all.sh 6`، `./zones_all.sh 7`، `./zones_all.sh 8` |
| `gdep2.cpp` | نقاطِ وابسته به هسته: `gdep2.exe n t M [zoneLo zoneHi]` |
| `glabel.cpp` | برچسب‌های صریح: `glabel.exe n1 n2 MK out.txt` |
| `gfrag.cpp`, `gfrag2.cpp`, `gassemble.cpp` | ساختِ گزارش |

## داده‌ها
- `cls/cls_n{n}_t{t}_G{g}.txt` — دسته‌بندی کامل برای هر هسته (n ≤ 8، ۳۹۱ هسته)
- `zones/` — عضوهای فعالِ هر ناحیه و خلاصه‌ها
- `graphs/g_n{n}_t{t}.txt` — فهرستِ هسته‌ها (سطر i = همسایه‌های b_i)
- `results/labelings_general_n2-7_mk12.txt`، `results/labelings_general_n8_mk8.txt` — ۲۹٬۶۵۸ برچسب‌گذاریِ صریحِ راستی‌آزمایی‌شده
- `results/gdep_n{n}_t{t}.txt` — نقاطِ وابسته به هسته

## ساخت PDF
```
./tgen/gfrag.exe ; ./tgen/gfrag2.exe            (از پوشه‌ی tgen)
cat report/_head_g.html report/gen_body1.html report/gen_body2.html > report/ala_general_fa.src.html
./tgen/gassemble.exe report/ala_general_fa.src.html report/ala_general_fa.html "<XB Yas.ttf>"
chrome --headless=new --no-pdf-header-footer --print-to-pdf=Ala_general_t_3cordial_fa.pdf report/ala_general_fa.html
```
