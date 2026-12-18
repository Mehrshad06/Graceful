
## روش خواندن جدول
در هر سطر، parts نیم‌طول مؤلفه‌های دوری را مشخص می‌کند. دو آرایهٔ beta و eta، به‌ترتیب همان $\beta_i$ و $\eta_i$ در فرمول اصلی‌اند. آرایه‌ها مؤلفه‌به‌مؤلفه نوشته شده‌اند. دو فهرست U0 و U1 از فرمول زیر به دست آمده‌اند:
$$U_0=(\eta_i-\beta_i),\qquad U_1=(\eta_{(i+1)\bmod r}-\beta_i).$$
اندیس در هر مؤلفه جداگانه گرفته می‌شود. پس این دو فهرست، اختلاف‌های تک‌تک $2n$ یال هسته‌اند. برچسب نهایی رأس C پس از انتقالِ نوشته‌شده در فرمول اصلی تعیین می‌شود؛ به همین دلیل وجود صفر در U، فقط در شاخهٔ $k=4s$، اشکالی ندارد.
برای سطر زوج، اجتماع Uها برابر $[1,2n]$ است؛ برای شاخهٔ فرد $k=4s+2$ برابر $[1,2n-1]\sqcup\{2n+1\}$؛ و برای شاخهٔ فرد $k=4s$ برابر $\{0\}\sqcup[2,2n]$ است. هر عدد دقیقاً یک بار ظاهر می‌شود. چاپ Uها این شرط را با خود اعداد در دسترس خواننده قرار می‌دهد.

## جدول‌های n=7
<article class="coefficient-card"><h4 dir="auto">n=7; parts=2+2+3 — فرد؛ k=4s+2</h4><pre dir="ltr">beta = [0, 1, 5, 6, 2, 4, 3]
eta  = [10, 6, 13, 9, 14, 17, 5]
U0   = [10, 5, 8, 3, 12, 13, 2]
U1   = [6, 9, 4, 7, 15, 1, 11]</pre></article>
<article class="coefficient-card"><h4 dir="auto">n=7; parts=2+2+3 — فرد؛ k=4s</h4><pre dir="ltr">beta = [1, 2, 5, 6, 0, 3, 4]
eta  = [7, 15, 16, 8, 4, 12, 11]
U0   = [6, 13, 11, 2, 4, 9, 7]
U1   = [14, 5, 3, 10, 12, 8, 0]</pre></article>
<article class="coefficient-card"><h4 dir="auto">n=7; parts=2+5 — فرد؛ k=4s+2</h4><pre dir="ltr">beta = [1, 5, 0, 3, 4, 2, 6]
eta  = [9, 10, 13, 6, 5, 14, 17]
U0   = [8, 5, 13, 3, 1, 12, 11]
U1   = [9, 4, 6, 2, 10, 15, 7]</pre></article>
<article class="coefficient-card"><h4 dir="auto">n=7; parts=2+5 — فرد؛ k=4s</h4><pre dir="ltr">beta = [5, 6, 0, 3, 4, 2, 1]
eta  = [11, 16, 8, 12, 7, 4, 15]
U0   = [6, 10, 8, 9, 3, 2, 14]
U1   = [11, 5, 12, 4, 0, 13, 7]</pre></article>
<article class="coefficient-card"><h4 dir="auto">n=7; parts=3+4 — فرد؛ k=4s+2</h4><pre dir="ltr">beta = [2, 5, 6, 0, 3, 4, 1]
eta  = [13, 17, 10, 9, 6, 5, 14]
U0   = [11, 12, 4, 9, 3, 1, 13]
U1   = [15, 5, 7, 6, 2, 10, 8]</pre></article>
<article class="coefficient-card"><h4 dir="auto">n=7; parts=3+4 — فرد؛ k=4s</h4><pre dir="ltr">beta = [1, 2, 4, 0, 6, 5, 3]
eta  = [4, 15, 11, 8, 12, 16, 7]
U0   = [3, 13, 7, 8, 6, 11, 4]
U1   = [14, 9, 0, 12, 10, 2, 5]</pre></article>
<article class="coefficient-card"><h4 dir="auto">n=7; parts=7 — فرد؛ k=4s+2</h4><pre dir="ltr">beta = [0, 3, 4, 5, 6, 2, 1]
eta  = [10, 6, 5, 9, 13, 17, 14]
U0   = [10, 3, 1, 4, 7, 15, 13]
U1   = [6, 2, 5, 8, 11, 12, 9]</pre></article>
<article class="coefficient-card"><h4 dir="auto">n=7; parts=7 — فرد؛ k=4s</h4><pre dir="ltr">beta = [0, 3, 5, 6, 4, 1, 2]
eta  = [11, 8, 7, 12, 16, 4, 15]
U0   = [11, 5, 2, 6, 12, 3, 13]
U1   = [8, 4, 7, 10, 0, 14, 9]</pre></article>