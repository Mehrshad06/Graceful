# گراف علا با هسته‌ی تطابق (t = 1) — برچسب‌گذاری ۳-کوردیال

خروجی اصلی: `Ala_t1_3cordial_fa.pdf` (گزارش فارسی با قضیه‌ها، اثبات‌ها، دسته‌بندی و برچسب‌ها).

## کامپایل (همه ++C)
در Git-bash حتماً `-static` بزنید، وگرنه DLLِ `libstdc++` اشتباه (از mingw64 گیت) بارگذاری می‌شود:
```
g++ -O2 -static -std=c++17 -pthread <file>.cpp -o <file>.exe
```

## برنامه‌ها
| فایل | کار |
|---|---|
| `solver.h` | حل‌کننده‌ی دقیقِ قضیه‌ی مشخصه + ساخت برچسب + راستی‌آزمایی روی گراف |
| `probe.cpp` | `probe.exe m n k` → هست/نیست + برچسب‌گذاری |
| `validate.cpp` | مقایسه با جست‌وجوی جامع مستقل (`validate.exe 7 12`) |
| `scan.cpp` | فهرست «نیست»ها: `scan.exe n1 n2 MK` |
| `test_lifts.cpp` | آزمون لم‌های بالابری |
| `paritytable.cpp` | بررسی لم ۶ و همنهشتی‌های زوجیت |
| `coverprove.cpp` | اثبات «همیشه هست» (n = 1, 2, 10) |
| `stripno.cpp` | برهان LP برای نوارهای «نیست» |
| `classify2.cpp` | دسته‌بندی کامل برای یک n: `classify2.exe n G 6 out.txt` |
| `line.cpp` | وضعیت دقیق روی یک خط k = 2m + c |
| `findno.cpp` | یک نمونه‌ی «نیست» برای هر n |
| `report.cpp`, `classhtml.cpp`, `assemble.cpp` | تولید گزارش HTML → PDF (با Chrome headless) |

## داده‌ها
- `results/cls_n*.txt` — خروجی دسته‌بندی برای n = 1..24
- `scanA300.txt` (n ≤ 12)، `scanB.txt` (13 ≤ n ≤ 24) — همه‌ی «نیست»ها با 1 ≤ m ≤ k ≤ 300
- `labelings_all.txt` — برچسب‌گذاری‌های صریح و راستی‌آزمایی‌شده (n ≤ 8، m ≤ k ≤ 15)

## ساخت PDF
```
./report.exe && ./classhtml.exe 1 24 results && ./assemble.exe 24
chrome --headless=new --no-pdf-header-footer --print-to-pdf=Ala_t1_3cordial_fa.pdf report/ala_t1_fa.html
```

## بخش دوم: t کلی (هسته‌ی t-منتظمِ دلخواه) — ۳۰ سپتامبر ۲۰۲۶
- گزارش: `Ala_general_t_3cordial_fa.pdf`
- کدها و داده‌ها: پوشه‌ی `tgen/` (راهنما: `tgen/README.md`)
- خلاصه: شرط لازم و کافی برای هر هسته (پروفایل)، دسته‌بندی گراف‌های بزرگ برای هر n, t, G، مانعِ تازه‌ی ۲-ادیک، دسته‌بندیِ کامل برای n ≤ 8 (همه‌ی ۳۹۱ هسته)، و ۲۹٬۶۵۸ برچسبِ صریح.
