نتیجهٔ اصلی جدید این بخش، گریسفول بودن Ala(m,C10,k) برای تمام m و k مثبت است. هستهٔ دیگر، C4+C6، برای min(m,k)<=8 با جدول بذرها و لم افزودن پوشش دارد؛ کامل‌شدن C10 به معنی کامل‌شدن همهٔ پارامترهای این هسته نیست. یادداشتِ بازبودن نقطهٔ (3,8) در متن شاخهٔ جدید با اثبات صریح k=8 در همین بخش سازگار نیست؛ آن نقطه در جدول‌های معتبر پوشش دارد و در جمع‌بندی نهایی، باز محسوب نشده است. گزارش‌های مرز ۷ و ۸، مراحل پیشین پژوهش‌اند.

## متن کامل اثبات: PROOFS_FA_n5_C10_complete_and_connected_cycles

# تکمیل کاملِ $C_{10}$ ($n=5$) برای تمام $m, k \ge 1$، پیشروی $[2, 3]$ به مرز ۸ و دورهای متصلِ زوج تا $n = 62$

در فایل‌های `mehrshad2` (به‌ویژه [`PROOFS_FA_n5_k7.md`](file:///C:/0Me/IUST/Graceful/Graceful/ala/mehrshad2/PROOFS_FA_n5_k7.md)، [`PROOFS_FA_n5_k8.md`](file:///C:/0Me/IUST/Graceful/Graceful/ala/mehrshad2/PROOFS_FA_n5_k8.md)، [`PROOFS_FA_connected_even_through34.md`](file:///C:/0Me/IUST/Graceful/Graceful/ala/mehrshad2/PROOFS_FA_connected_even_through34.md) و [`PROOFS_FA_uniform_low_set.md`](file:///C:/0Me/IUST/Graceful/Graceful/ala/mehrshad2/PROOFS_FA_uniform_low_set.md)):
- هسته‌های مرتبهٔ $n = 5$ فقط تا $\min(m, k) \le 8$ برای $[5]$ و $\min(m, k) \le 7$ برای $[2, 3]$ پیش رفته بودند؛
- دورهای متصلِ زوج $C_{2n}$ ($t=2$, $\text{parts}=[n]$) برای تمام $m, k \ge 1$ فقط به‌طور پیوسته تا $n = 34$ (و به اضافهٔ $36, 44$ و مقادیرِ $n \equiv 2 \pmod 4$) ثابت شده بودند و مقادیرِ $n = 24, 32$ در مدلِ گشتاور و همچنین $n = 40, 48, 52, 56, 60$ باز بودند.

این سند هر دو مرز را به‌صورت اساسی به جلو می‌برد.

---

## ۱. تکمیل کامل هستهٔ تک‌دوری $C_{10}$ ($\text{parts} = [5]$) برای تمام $m \ge 1$ و $k \ge 1$

**قضیه ۱ (تکمیل $C_{10}$).** *برای **هر** جفت از اعداد صحیح مثبت $(m, k) \in \mathbb{Z}_{\ge 1}^2$، اعلاگراف $\mathrm{Ala}(m, C_{10}, k)$ گریسفول است.*

**اثبات.**
برچسب‌گذاری را به سه شاخهٔ مکمل تقسیم می‌کنیم که مجموعاً کل $\mathbb{Z}_{\ge 1}^2$ را می‌پوشانند:

1. **شاخهٔ $m = 1$ و هر $k \ge 1$:** از فرمول یک‌طرفهٔ `connected_one_outer` در `n = 5` استفاده کرده و لایه‌ها را برعکس می‌کنیم: $A = [15]$، $B = [8, 16, 17, 12, 6]$، $C = [0, 4, 3, 2, 1]$ و $D = \{5(4 + j) : 0 \le j < k\}$.
2. **شاخهٔ $m = 2$ و هر $k \ge 1$:** برای $(m=2, k=1)$ فرمول یک‌طرفهٔ `connected_one_outer` می‌دهد: $A=[20, 25]$، $B=[0, 1, 2, 3, 4]$، $C=[8, 6, 12, 17, 16]$، $D=[15]$؛ و برای هر $k \ge 2$ از فرمول زوجِ `odd_cycle_even_outer` استفاده می‌کنیم: $A = [5k + 20, 5k + 19]$، $B = [0, 4, 8, 2, 6]$، $C = [5k + 3, 5k + 10, 5, 5k + 9, 5k + 6]$ و $D = [1] \cup \{11 + 5\ell : 0 \le \ell \le k - 2\}$ (شرط $k \ge 2$ تضمین می‌کند $5k + 3 \ge 13 > 8 = \max(B)$ باشد و با $[11, 16, \dots]$ در $D$ برخوردی نداشته باشد).
3. **شاخهٔ اصلی (جدید) — تمام $m \ge 3$ و تمام $k \ge 1$:**
   قرار می‌دهیم $q = 5(m + k + 2)$ و:
   - $A = [5k + 25,\; 5k + 20,\; 5k + 6] \;\cup\; \{5(k + 5 + j) : 1 \le j \le m - 3\}$؛
   - $B = [0, 2, 4, 1, 3]$؛
   - $C = [5k + 14,\; 5,\; 8,\; 5k + 13,\; 5k + 16]$؛
   - $D = [6] \;\cup\; \{15 + 5\ell : 0 \le \ell \le k - 2\}$.

   **اثبات جبریِ شاخهٔ $m \ge 3, k \ge 1$:**
   - *تمایز و کران رأس‌ها:*
     $B = \{0, 1, 2, 3, 4\}$؛ مقادیر کوچک $\{5, 6, 8\}$ از $C_{\text{low}}$ و $D_0$ اکیداً بین $\max(B)=4$ و $\min(D_{\ge 1}) = 15$ (برای $k \ge 2$) قرار دارند؛ بزرگ‌ترین مقدار $D$ برابر $5k + 5$ (برای $k \ge 2$) یا $6$ (برای $k=1$) است؛ راسِ پایینیِ $A_2 = 5k + 6$ اکیداً بالاتر از $\max(D)$ و $C_{\text{low}}$ و اکیداً پایین‌تر از $\min(C_{\text{high}}) = 5k + 13$ است؛ و $A_{\ge 3} \cup \{A_0, A_1\} \subseteq [5k + 20, q]$ اکیداً بالاتر از $\max(C_{\text{high}}) = 5k + 16$ است. پس همهٔ $m + k + 10$ برچسب در $[0, q]$ متمایزند.
   - *اختلاف‌های $AB$:* چون $B = \{0, 1, 2, 3, 4\}$، $A_2 - B = [5k + 2, 5k + 6]$، $A_1 - B = [5k + 16, 5k + 20]$، و بقیهٔ $A$ بازهٔ $[5k + 21, q]$ را می‌سازند؛ پس:
     $$E_{AB} = [5k + 2,\; 5k + 6] \;\sqcup\; [5k + 16,\; q].$$
   - *اختلاف‌های $CD$:* راس $D_0 = 6$ با $C$ دقیقاً $\{1, 2, 5k + 7, 5k + 8, 5k + 10\}$ را می‌سازد. برای $k \ge 2$، دنبالهٔ $D_{\ge 1} = \{15 + 5\ell : 0 \le \ell \le k - 2\}$ با پنج رأس $C$ به‌ترتیب ۵ پیشرفت با گام ۵ را می‌سازد:
     - $D_{\ge 1} - 5 = \{10, 15, \dots, 5k\}$ ($\equiv 0 \pmod 5$، جای خالی: $5$)؛
     - $D_{\ge 1} - 8 = \{7, 12, \dots, 5k - 3\}$ ($\equiv 2 \pmod 5$، همراه با $\{2\}$ از $D_0$)؛
     - $(5k + 13) - D_{\ge 1} = \{8, 13, \dots, 5k - 2\}$ ($\equiv 3 \pmod 5$، جای خالی: $3$)؛
     - $(5k + 14) - D_{\ge 1} = \{9, 14, \dots, 5k - 1\}$ ($\equiv 4 \pmod 5$، جای خالی: $4$)؛
     - $(5k + 16) - D_{\ge 1} = \{11, 16, \dots, 5k + 1\}$ ($\equiv 1 \pmod 5$، همراه با $\{1\}$ از $D_0$، جای خالی: $6$).
     بنابراین برای **هر** $k \ge 1$ (از جمله $k = 1$ که در آن $D_{\ge 1} = \emptyset$ است):
     $$E_{CD} = \bigl([1,\; 5k + 1] \setminus \{3, 4, 5, 6\}\bigr) \;\sqcup\; \{5k + 7,\; 5k + 8,\; 5k + 10\}.$$
   - *اختلاف‌های ۱۰ یالِ هسته ($C_{10}$):*
     $$B_0 = 0 \sim (5k+14, 5),\quad B_1 = 2 \sim (5, 8),\quad B_2 = 4 \sim (8, 5k+13),\quad B_3 = 1 \sim (5k+13, 5k+16),\quad B_4 = 3 \sim (5k+16, 5k+14),$$
     که دقیقاً ده مقدارِ زیر را می‌سازد:
     $$E_{\text{core}} = \{3, 4, 5, 6\} \;\sqcup\; \{5k + 9,\; 5k + 11,\; 5k + 12,\; 5k + 13,\; 5k + 14,\; 5k + 15\}.$$
   - *جمع‌بندی:* $E_{CD} \sqcup E_{\text{core}} \sqcup E_{AB} = [1, 5k+1] \sqcup [5k+2, 5k+6] \sqcup [5k+7, 5k+15] \sqcup [5k+16, q] = [1, q]$. $\blacksquare$

---

## ۲. پیشروی هستهٔ ناهمبندِ $[2, 3]$ روی $n = 5$ به مرز $k = 8$ ($m \ge 5$) و $m = 8$ ($k \ge 5$)

**قضیه ۲.** *برای هستهٔ $\text{parts} = [2, 3]$ یعنی $C_4 \sqcup C_6$، اگر $(k = 8,\; m \ge 5)$ یا $(m = 8,\; k \ge 5)$ باشد، اعلاگراف آن گریسفول است.*

**اثبات.**
برای $(m = 5, k = 8)$ برچسب‌گذاریِ بذرِ زیر در $[0, 75]$ قرار دارد:
$$A = [75, 70, 65, 60, 55],\quad B = [1, 3 \mid 0, 2, 4],\quad C = [51, 50 \mid 43, 27, 35],\quad D = [73, 6, 9, 67, 15, 46, 42, 37].$$
چون $B$ یک جایگشتِ $\{0, 1, 2, 3, 4\}$ و $\max(C \cup D) = 73 < 75 = \max(A)$ است، افزودن $A_j = 5(11 + j)$ برای $5 \le j < m$ به‌ترتیب بازه‌های $[76, 80], [81, 85], \dots$ را تا $q = 5(m + 10)$ می‌سازد و تقارن لایه‌ایِ برعکس حالت $(m = 8, k \ge 5)$ را نتیجه می‌دهد. *(بنابراین برای $n=5$ فقط تک‌نقطهٔ $(m=3, k=8)$ از سطح ۸ برای $[2, 3]$ و حالتِ $(m, k \ge 9)$ فرد برای $[2, 3]$ باز مانده‌اند.)* $\blacksquare$

---

## ۳. گسترش دورهای متصل زوج $C_{2n}$ برای تمام $m, k \ge 1$ تا $n = 62$ ($C_{124}$)

در پروژهٔ `mehrshad2`:
- برای تمام $n \equiv 2 \pmod 4$ (یعنی $n = 6, 10, 14, \dots$) خانوادهٔ نامتناهی $R$ در `new_full_outer_formulas.py` اثبات را برای همهٔ $m, k \ge 1$ می‌دهد؛
- برای تمام زوج‌های $4 \le n \le 34$ در `PROOFS_FA_connected_even_through34.md` و همچنین $n = 36, 44$ در `PROOFS_FA_uniform_low_set.md` اثبات وجود داشت.

**قضیه ۳.** *برای $n \in \{24, 40, 48, 52, 56, 60\}$ و **تمام** $m \ge 1$ و $k \ge 1$، گراف متصل $C_{2n}$ ($\text{parts} = [n]$) دارای اعلاگراف گریسفول است.*

**روش و گواهی‌نامه:**
هر شش گواهی در [`results/connected_certs_24_to_60.json`](file:///C:/0Me/IUST/Graceful/Graceful/ala/mehrshadanti/results/connected_certs_24_to_60.json) با پارامترهای $m_0 = 1$, $B_{\text{step}} = 1$, $D_{\text{fixed}} = [n + 1]$, $D_{\text{start}} = 2n + 1$ و $k_{\min} = 1$ تعریف شده‌اند (`n = 24, 48` مستقیماً از MILP روی مجموعهٔ پایینِ گشتاوری، و `n = 40, 52, 56, 60` از ترکیب MILP بر روی افرازهای ۲ یا ۳ مؤلفه‌ای با ۱ مبادلهٔ سه‌یالی هم‌شیب در `three_edge_core_trades`). هر شش گواهی شرایطِ `periodic_prefix.certify` را با $k_{\min} = 1$ و تمام راستی‌آزمایی‌های یال‌به‌یال را بدون استثنا ارضا می‌کنند.
با ترکیب این قضیه با نتایج پیشین (`n <= 34`, `36, 44`, و `familyR` برای $n = 38, 42, 46, 50, 54, 58, 62$)، اکنون **تمامی دورهای متصلِ زوج $C_{2n}$ برای همهٔ $4 \le n \le 62$ و هر $m, k \ge 1$** اثبات شده‌اند! $\blacksquare$

---

## ۴. راستی‌آزمایی عددی
تمامی نتایج این سند در [`n5_complete_C10_and_2C_frontier.py`](file:///C:/0Me/IUST/Graceful/Graceful/ala/mehrshadanti/n5_complete_C10_and_2C_frontier.py) با بررسی یال‌به‌یالِ `verify_t2_independent` و تطابق با `mehrshad2/general_t2.py::verify` و `periodic_prefix.certify` (به‌همراه ۲ تست منفی) راستی‌آزمایی شده و در [`results/n5_C10_and_connected_validation.json`](file:///C:/0Me/IUST/Graceful/Graceful/ala/mehrshadanti/results/n5_C10_and_connected_validation.json) ثبت شده‌اند.


## متن کامل اثبات: PROOFS_FA_n5_k7

# نتیجهٔ تازه: هستهٔ C4 اجتماع C6، k=7 و تمام mهای مثبت

بذرِ m=3، k=7 و n=5 با q0=60 به‌صورت زیر است:

```text
A=[60,55,42]
B=[1,3, 0,2,4]
C=[51,31, 27,49,38]
D=[5,6,14,20,47,46,37]
```

دو عضو اولِ B و C مؤلفهٔ C4 و سه عضو بعدی مؤلفهٔ C6 را می‌سازند. همهٔ برچسب‌ها متمایزند و در [0,60] قرار دارند.

اختلاف‌های AB دقیقاً [38,42] اجتماع [51,60] هستند. اختلاف‌های هسته عبارت‌اند از {23,27,28,30,34,36,47,48,49,50}. تفریقِ هر یک از پنج C از هفت D، ۳۵ عددِ باقی‌ماندهٔ [1,60] را، بدون تکرار، می‌دهد؛ این هویت با فهرست‌های کوتاهِ بالا مستقیماً قابل بررسی است. بنابراین بذر گریسفول است.

مجموعهٔ B برابر {0,1,2,3,4} است. پس برای هر m>=3، همان B,C,D را نگه می‌داریم و به A برچسب‌های زیر را اضافه می‌کنیم:

```text
60+5v، برای 1<=v<=m-3.
```

هر رأسِ تازه پنج اختلافِ متوالیِ بعدی را می‌سازد؛ اجتماع آن‌ها [61,5(m+9)] است. تعداد یال‌های نهایی نیز q=5(m+9) است. پس فرمول برای تمام m>=3 ثابت شد.

برای m=1 و m=2 از فرمول‌های اثبات‌شدهٔ اندازهٔ بیرونیِ ۱ و ۲، با تعویض مؤلفه‌به‌مؤلفهٔ لایه‌ها، استفاده می‌شود؛ آن فرمول‌ها در جدولِ بذرهای `proved_fixed_outer_catalog.json` و برنامهٔ `n5_frontier_formulas.py` موجودند. بنابراین هیچ اندازهٔ مثبتی جا نمی‌ماند.

با تعویض لایه‌ها، حالت m=7 و هر k مثبت هم ثابت می‌شود. همراه با نتایج قبلی، اکنون برای **هر دو هستهٔ n=5 و تمام m,k با min(m,k)<=7** فرمول و اثبات داریم؛ برای هستهٔ تک‌دوری مرزِ قبلیِ ۸ همچنان برقرار است.


## متن کامل اثبات: PROOFS_FA_n5_k8

# اثبات فارسیِ نتیجهٔ تازهٔ n=5 و اندازهٔ بیرونی ۸

برای هستهٔ C4 اجتماع C6 و m0=5 و k=8، تعداد یال‌ها q0=75 است. بذرِ صریح زیر را به کار می‌بریم؛ دو رأس اول B,C مؤلفهٔ اول و سه رأس بعدی مؤلفهٔ دوم‌اند.

```text
A = [75, 70, 65, 60, 55]
B = [1, 3, 0, 2, 4]
C = [51, 50, 43, 27, 35]
D = [73, 6, 9, 67, 15, 46, 42, 37]
اختلاف‌های AB = [51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75]
اختلاف‌های هسته = [25, 27, 31, 33, 39, 43, 47, 48, 49, 50]
اختلاف‌های CD = [1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 26, 28, 29, 30, 32, 34, 35, 36, 37, 38, 40, 41, 42, 44, 45, 46]
```

تمام برچسب‌های رأس‌ها متمایز و در [0,75] هستند. سه فهرست اختلافِ نمایش‌داده‌شده دوبه‌دو جدا هستند و اجتماعشان دقیقاً [1,75] است؛ بنابراین بذر گریسفول است.

چون مجموعهٔ B برابر {0,1,2,3,4} است، برای هر m>=5 همان B,C,D را نگه می‌داریم و رأس‌های تازهٔ A را با 75+5v، برای 1<=v<=m-5، برچسب می‌زنیم. هر رأس تازه پنج اختلافِ متوالیِ بعدی را می‌دهد؛ در مجموع [76,5(m+10)] حاصل می‌شود. پس فرمول برای تمام m>=5 ثابت شد.

برای m=1,2,3,4، قضایای قبلیِ min(m,k)<=7 همین حالت‌ها را پوشش می‌دهند. بنابراین برای k=8 همهٔ mهای مثبت پوشش دارند. با تعویضِ مؤلفه‌به‌مؤلفهٔ لایه‌ها، m=8 و هر k مثبت نیز ثابت می‌شود. همراه با نتیجهٔ قبلیِ هستهٔ تک‌دوری، اکنون برای هر دو هستهٔ n=5 و min(m,k)<=8 فرمول داریم.

این نتیجه از جست‌وجوی دقیقِ بذر و لمِ اثبات‌شدهٔ افزودن به دست آمده است؛ به PySR نسبت داده نمی‌شود. اجرای فرمول‌ها در n5_frontier_formulas.py و گواهی‌ها در results/proved_fixed_outer_catalog.json است. همچنان حالت‌های خارج از دامنهٔ قضایا حل‌نشده‌اند.


## متن کامل اثبات: PROOFS_n5_frontier

# n=5: explicit formulas through a proved finite seed table

Both possible cores are covered for all positive m,k with min(m,k)<=6. For the connected core C10 the bound improves to min(m,k)<=8. These are unbounded theorems in the other parameter, not finite numerical censuses.

For a table row with seed size m0, fixed k and B step g, retain the displayed B,C,D and the seed A labels. For m=m0+g*a add A labels

    q0+v*g*n-e,  1<=v<=a, 0<=e<g,  q0=n(m0+k+2), n=5.

Every added block contributes exactly the next gn edge differences, because its B set is {0,g,...,g(n-1)}. All new labels exceed q0 and remain distinct. Component-wise layer reversal gives the symmetric formula. This is the outer-extension proof, not extrapolation.

For core (2,3), rows k=1 cover both m parities; their reversals also give m=1 at every k. For k=2,3,4,6 the m0=2 row covers even m and m0=3 covers odd m>=3, while m=1 is already covered. For k=5 the g=1 row covers every m directly. This proves min(m,k)<=6.

For core (5), the known one-outer and even-outer theorems handle m=1, k=1, and every even outer size. Rows k=3,5,7 cover the remaining odd m, using the one-outer theorem for m=1 when a row starts at m0=3. Reversal proves min(m,k)<=8. Larger both-odd cases remain open here.

Each seed below is an explicit finite proof certificate: the three displayed edge multisets are pairwise disjoint and their union is [1,q0]. The arrays suffice to verify each identity by integer subtraction; no search assumption is used.

## parts=[2, 3], m0=1, k=1, g=2

```text
A = [20]
B = [0, 2, 4, 6, 8]
C = [19, 15, 5, 11, 17]
D = [9]
AB differences   = [12, 14, 16, 18, 20]
core differences = [1, 3, 5, 7, 9, 11, 13, 15, 17, 19]
CD differences   = [2, 4, 6, 8, 10]
q0 = 20
```

## parts=[2, 3], m0=2, k=1, g=2

```text
A = [25, 24]
B = [0, 2, 4, 6, 8]
C = [15, 14, 9, 10, 17]
D = [7]
AB differences   = [16, 17, 18, 19, 20, 21, 22, 23, 24, 25]
core differences = [1, 4, 5, 6, 9, 11, 12, 13, 14, 15]
CD differences   = [2, 3, 7, 8, 10]
q0 = 25
```

## parts=[2, 3], m0=2, k=2, g=2

```text
A = [30, 29]
B = [0, 2, 4, 6, 8]
C = [20, 17, 5, 15, 13]
D = [1, 7]
AB differences   = [21, 22, 23, 24, 25, 26, 27, 28, 29, 30]
core differences = [1, 3, 5, 7, 9, 11, 15, 17, 18, 20]
CD differences   = [2, 4, 6, 8, 10, 12, 13, 14, 16, 19]
q0 = 30
```

## parts=[2, 3], m0=3, k=2, g=2

```text
A = [35, 34, 25]
B = [0, 2, 4, 6, 8]
C = [24, 20, 11, 17, 22]
D = [26, 12]
AB differences   = [17, 19, 21, 23, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35]
core differences = [3, 7, 11, 13, 14, 16, 18, 20, 22, 24]
CD differences   = [1, 2, 4, 5, 6, 8, 9, 10, 12, 15]
q0 = 35
```

## parts=[2, 3], m0=2, k=3, g=2

```text
A = [35, 34]
B = [0, 2, 4, 6, 8]
C = [19, 11, 22, 29, 30]
D = [9, 14, 23]
AB differences   = [26, 27, 28, 29, 30, 31, 32, 33, 34, 35]
core differences = [9, 11, 14, 17, 18, 19, 22, 23, 24, 25]
CD differences   = [1, 2, 3, 4, 5, 6, 7, 8, 10, 12, 13, 15, 16, 20, 21]
q0 = 35
```

## parts=[2, 3], m0=3, k=3, g=2

```text
A = [40, 39, 30]
B = [0, 2, 4, 6, 8]
C = [27, 23, 19, 3, 25]
D = [32, 7, 17]
AB differences   = [22, 24, 26, 28, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40]
core differences = [1, 3, 11, 15, 17, 19, 21, 23, 25, 27]
CD differences   = [2, 4, 5, 6, 7, 8, 9, 10, 12, 13, 14, 16, 18, 20, 29]
q0 = 40
```

## parts=[2, 3], m0=2, k=4, g=2

```text
A = [40, 39]
B = [0, 2, 4, 6, 8]
C = [15, 16, 31, 34, 30]
D = [5, 13, 35, 22]
AB differences   = [31, 32, 33, 34, 35, 36, 37, 38, 39, 40]
core differences = [13, 14, 15, 16, 22, 23, 24, 27, 28, 30]
CD differences   = [1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 17, 18, 19, 20, 21, 25, 26, 29]
q0 = 40
```

## parts=[2, 3], m0=3, k=4, g=2

```text
A = [45, 44, 31]
B = [0, 2, 4, 6, 8]
C = [35, 30, 19, 24, 40]
D = [14, 43, 18, 26]
AB differences   = [23, 25, 27, 29, 31, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45]
core differences = [11, 15, 18, 20, 28, 30, 32, 33, 34, 35]
CD differences   = [1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 12, 13, 14, 16, 17, 19, 21, 22, 24, 26]
q0 = 45
```

## parts=[2, 3], m0=1, k=5, g=1

```text
A = [36]
B = [0, 2, 1, 3, 4]
C = [40, 39, 27, 32, 5]
D = [35, 12, 15, 18, 21]
AB differences   = [32, 33, 34, 35, 36]
core differences = [1, 2, 23, 26, 29, 31, 37, 38, 39, 40]
CD differences   = [3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 24, 25, 27, 28, 30]
q0 = 40
```

## parts=[2, 3], m0=2, k=6, g=2

```text
A = [50, 49]
B = [0, 4, 2, 6, 8]
C = [28, 19, 42, 32, 41]
D = [3, 5, 10, 21, 36, 29]
AB differences   = [41, 42, 43, 44, 45, 46, 47, 48, 49, 50]
core differences = [15, 19, 24, 26, 28, 30, 33, 34, 35, 40]
CD differences   = [1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 16, 17, 18, 20, 21, 22, 23, 25, 27, 29, 31, 32, 36, 37, 38, 39]
q0 = 50
```

## parts=[2, 3], m0=3, k=6, g=2

```text
A = [55, 54, 44]
B = [6, 8, 0, 2, 4]
C = [47, 40, 3, 45, 24]
D = [10, 36, 16, 19, 30, 22]
AB differences   = [36, 38, 40, 42, 44, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55]
core differences = [1, 3, 20, 22, 32, 34, 39, 41, 43, 45]
CD differences   = [2, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 21, 23, 24, 25, 26, 27, 28, 29, 30, 31, 33, 35, 37]
q0 = 55
```

## parts=[5], m0=1, k=3, g=2

```text
A = [30]
B = [0, 2, 4, 6, 8]
C = [16, 29, 25, 24, 1]
D = [26, 10, 12]
AB differences   = [22, 24, 26, 28, 30]
core differences = [5, 7, 8, 16, 18, 20, 21, 23, 27, 29]
CD differences   = [1, 2, 3, 4, 6, 9, 10, 11, 12, 13, 14, 15, 17, 19, 25]
q0 = 30
```

## parts=[5], m0=3, k=5, g=2

```text
A = [50, 49, 40]
B = [0, 2, 4, 6, 8]
C = [30, 39, 28, 15, 41]
D = [10, 43, 14, 18, 22]
AB differences   = [32, 34, 36, 38, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50]
core differences = [9, 11, 22, 24, 26, 30, 33, 35, 37, 39]
CD differences   = [1, 2, 3, 4, 5, 6, 7, 8, 10, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 23, 25, 27, 28, 29, 31]
q0 = 50
```

## parts=[5], m0=3, k=7, g=2

```text
A = [60, 59, 50]
B = [0, 2, 4, 6, 8]
C = [38, 49, 36, 17, 51]
D = [10, 57, 14, 53, 18, 22, 26]
AB differences   = [42, 44, 46, 48, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60]
core differences = [11, 13, 30, 32, 34, 38, 43, 45, 47, 49]
CD differences   = [1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 12, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 31, 33, 35, 36, 37, 39, 40, 41]
q0 = 60
```


## متن کامل اثبات: PROOFS_n5_fixed_outer5

# A new explicit infinite family: core C4 union C6, one outer size 5

For every integer m>=1, Ala(m, C4 union C6, 5) is graceful.
By reversing the four layers component by component, Ala(5, C4 union C6, k)
is graceful for every integer k>=1. This includes both-odd outer sizes.
This theorem does not classify arbitrary m,k.

Use parts (2,3), with B_i adjacent to C_i and C_(i+1) within each part.
There are q=5(m+7) edges. The labels are

    A_0 = 36,
    A_j = 40+5j,          1<=j<m,
    B = [0,2, 1,3,4],
    C = [40,39, 27,32,5],
    D = [35,12,15,18,21].

Every displayed seed label is distinct and between 0 and 40. The added A
labels are 45,50,...,q, so they introduce no vertex collision and obey the
required bound. For m=1 the maximum label 40 occurs on C, not on A.

The first A vertex contributes differences [32,36]. Each subsequent A_j
contributes [36+5j,40+5j], because B has the label set {0,1,2,3,4}.
The intervals from subsequent A vertices are consecutive and disjoint;
the new vertices alone give exactly [41,q].

For clarity the seed's 25 CD differences, grouped by C vertex, are

    40: 5,28,25,22,19
    39: 4,27,24,21,18
    27: 8,15,12,9,6
    32: 3,20,17,14,11
     5: 30,7,10,13,16.

They are exactly [3,30] minus {23,26,29}, with no repetition.
The C4 core contributes {37,38,39,40}. The C6 core contributes
{26,31,29,2,1,23}. Thus the seed's core and CD differences give

    [1,31] union [37,40],

and AB gives [32,36]. They partition [1,40]. The new A differences
partition [41,q]. This proves the labeling for every m>=1.

The concise interval argument for the new A vertices is also the general
outer-extension lemma: if B={0,g,...,g(n-1)}, adding g A labels
q+gn-e (0<=e<g) creates each difference q+1,...,q+gn exactly once.
No maximum-A or alpha-labeling assumption is required.

Implementation: fixed_outer_formulas.py; exact seed in
results/proved_fixed_outer_catalog.json. The independent integer checker
also verifies the formula after component-wise layer reversal.


## راهنمای منابع

متن‌های این بخش از فایل‌های پژوهشی موجود گردآوری شده‌اند. منبع قابل ویرایش هر اثبات در پوشهٔ sources همراه همین گزارش است. ترتیب زمانیِ جمله‌های وضعیت با جدول گزارش نهایی تطبیق داده شود. متن‌های انگلیسی در پیوست، با زبان اصلی حفظ شده‌اند.
