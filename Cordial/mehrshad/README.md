# mehrshad — 3-cordiality of the Ala graph

اثبات و ساختِ **برچسب‌گذاری ۳-کوردیال** ($\mathbb{Z}_3$-cordial) برای گراف علا $\mathrm{Ala}(m,G,v)$.

## نتایج
- **هسته‌ی تطبیقِ کامل ($t=1$):** $\mathrm{Ala}(m,G_{\mathrm{match}},v)$ برای **همه‌ی** $m,n,v$ سه‌کوردیال است — اثباتِ کامل با ساختِ صریح و گواهِ ۲۷ کلاسه. ← [`ANALYSIS.md`](ANALYSIS.md)
- **هسته‌ی عمومیِ $t$-منتظم ($1\le t\le n-1$):** یک **الگوی دو مرحله‌ای** (لمِ هسته + اصلاحِ $A/D$). قضیه برای $3\mid n$ کاملاً اثبات شده (مشروط بر لمِ هسته)؛ لمِ هسته برای $t=1$ اثباتِ بسته و برای همه‌ی هسته‌ها تا $n=8$ گواهِ محاسباتی دارد. ← [`ANALYSIS_general.md`](ANALYSIS_general.md)

**گواهِ محاسباتی:** همه‌ی هسته‌های $t$-منتظم تا $n=8$ (۳۸۴ کلاس، همه‌ی $t$) و همه‌ی $1\le m,v\le8$ ⇒ **۲۴۵۷۶/۲۴۵۷۶** نمونه سه‌کوردیالِ بررسی‌شده؛ لمِ هسته صفر شکست. (جست‌وجوی جامعِ مستقل در `../3-cordial` هم ۱۳۸۲۴/۱۳۸۲۴ می‌دهد.)

## فایل‌ها
| فایل | نقش |
|---|---|
| `ala_cordial.hpp` | ساختِ گراف + راستی‌آزمای مستقلِ ۳-کوردیال (یال‌به‌یال) |
| `core.hpp` | شمارشِ هسته‌های $t$-منتظم + جست‌وجوی لمِ هسته (DP) |
| `core_lemma.cpp` | چکِ لمِ هسته روی همه‌ی هسته‌ها |
| `construct.cpp` | سازنده‌ی ویژه‌ی $t=1$ + اثباتِ ۲۷ کلاسه |
| `construct_general.cpp` | سازنده‌ی عمومی (هر هسته) + تولیدِ فایل‌های نتایج |
| `ala_general_3cordial_results.txt` | جدولِ نتیجه‌ی هر نمونه (برای مرور) |
| `ala_general_3cordial_labelings.txt` | برچسبِ صریحِ هر نمونه |

## اجرا
```bash
g++ -O2 -std=c++17 -o core_lemma core_lemma.cpp
g++ -O2 -std=c++17 -o construct_general construct_general.cpp
g++ -O2 -std=c++17 -o construct construct.cpp

./core_lemma 8                      # لمِ هسته: 384 کلاس، 0 شکست
./construct_general --test 8 8      # همه‌ی هسته‌ها × m,v<=8 : همگی ۳-کوردیال
./construct_general --show 3 2 1 1 1   # مثال: هسته‌ی n=3,t=2
./construct_general --results 8 8   # نوشتنِ فایل‌های نتایج
./construct --classes               # اثباتِ ۲۷ کلاسه‌ی حالتِ t=1
```
