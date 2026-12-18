
## روش خواندن جدول
در هر سطر، parts نیم‌طول مؤلفه‌های دوری را مشخص می‌کند. دو آرایهٔ beta و eta، به‌ترتیب همان $\beta_i$ و $\eta_i$ در فرمول اصلی‌اند. آرایه‌ها مؤلفه‌به‌مؤلفه نوشته شده‌اند. دو فهرست U0 و U1 از فرمول زیر به دست آمده‌اند:
$$U_0=(\eta_i-\beta_i),\qquad U_1=(\eta_{(i+1)\bmod r}-\beta_i).$$
اندیس در هر مؤلفه جداگانه گرفته می‌شود. پس این دو فهرست، اختلاف‌های تک‌تک $2n$ یال هسته‌اند. برچسب نهایی رأس C پس از انتقالِ نوشته‌شده در فرمول اصلی تعیین می‌شود؛ به همین دلیل وجود صفر در U، فقط در شاخهٔ $k=4s$، اشکالی ندارد.
برای سطر زوج، اجتماع Uها برابر $[1,2n]$ است؛ برای شاخهٔ فرد $k=4s+2$ برابر $[1,2n-1]\sqcup\{2n+1\}$؛ و برای شاخهٔ فرد $k=4s$ برابر $\{0\}\sqcup[2,2n]$ است. هر عدد دقیقاً یک بار ظاهر می‌شود. چاپ Uها این شرط را با خود اعداد در دسترس خواننده قرار می‌دهد.

## جدول‌های n=9
<article class="coefficient-card"><h4 dir="auto">n=9; parts=2+2+2+3 — فرد؛ k=4s+2</h4><pre dir="ltr">beta = [0, 6, 1, 2, 7, 8, 3, 4, 5]
eta  = [11, 19, 10, 18, 14, 22, 15, 7, 6]
U0   = [11, 13, 9, 16, 7, 14, 12, 3, 1]
U1   = [19, 5, 17, 8, 15, 6, 4, 2, 10]</pre></article>
<article class="coefficient-card"><h4 dir="auto">n=9; parts=2+2+2+3 — فرد؛ k=4s</h4><pre dir="ltr">beta = [0, 1, 3, 5, 4, 7, 2, 8, 6]
eta  = [16, 9, 8, 5, 21, 17, 13, 20, 12]
U0   = [16, 8, 5, 0, 17, 10, 11, 12, 6]
U1   = [9, 15, 2, 3, 13, 14, 18, 4, 7]</pre></article>
<article class="coefficient-card"><h4 dir="auto">n=9; parts=2+2+5 — فرد؛ k=4s+2</h4><pre dir="ltr">beta = [1, 8, 6, 7, 0, 2, 3, 4, 5]
eta  = [14, 15, 22, 18, 10, 19, 11, 7, 6]
U0   = [13, 7, 16, 11, 10, 17, 8, 3, 1]
U1   = [14, 6, 12, 15, 19, 9, 4, 2, 5]</pre></article>
<article class="coefficient-card"><h4 dir="auto">n=9; parts=2+2+5 — فرد؛ k=4s</h4><pre dir="ltr">beta = [1, 7, 6, 8, 0, 2, 4, 5, 3]
eta  = [13, 12, 16, 21, 17, 9, 20, 8, 5]
U0   = [12, 5, 10, 13, 17, 7, 16, 3, 2]
U1   = [11, 6, 15, 8, 9, 18, 4, 0, 14]</pre></article>
<article class="coefficient-card"><h4 dir="auto">n=9; parts=2+3+4 — فرد؛ k=4s+2</h4><pre dir="ltr">beta = [6, 8, 3, 4, 5, 0, 7, 1, 2]
eta  = [22, 14, 10, 7, 6, 15, 19, 18, 11]
U0   = [16, 6, 7, 3, 1, 15, 12, 17, 9]
U1   = [8, 14, 4, 2, 5, 19, 11, 10, 13]</pre></article>
<article class="coefficient-card"><h4 dir="auto">n=9; parts=2+3+4 — فرد؛ k=4s</h4><pre dir="ltr">beta = [0, 8, 3, 5, 4, 1, 6, 7, 2]
eta  = [17, 16, 9, 5, 8, 12, 13, 21, 20]
U0   = [17, 8, 6, 0, 4, 11, 7, 14, 18]
U1   = [16, 9, 2, 3, 5, 12, 15, 13, 10]</pre></article>
<article class="coefficient-card"><h4 dir="auto">n=9; parts=2+7 — فرد؛ k=4s+2</h4><pre dir="ltr">beta = [7, 8, 0, 3, 4, 5, 2, 6, 1]
eta  = [22, 14, 11, 19, 7, 6, 10, 15, 18]
U0   = [15, 6, 11, 16, 3, 1, 8, 9, 17]
U1   = [7, 14, 19, 4, 2, 5, 13, 12, 10]</pre></article>
<article class="coefficient-card"><h4 dir="auto">n=9; parts=2+7 — فرد؛ k=4s</h4><pre dir="ltr">beta = [0, 8, 1, 6, 7, 2, 4, 5, 3]
eta  = [16, 17, 13, 12, 21, 20, 9, 8, 5]
U0   = [16, 9, 12, 6, 14, 18, 5, 3, 2]
U1   = [17, 8, 11, 15, 13, 7, 4, 0, 10]</pre></article>
<article class="coefficient-card"><h4 dir="auto">n=9; parts=3+3+3 — فرد؛ k=4s+2</h4><pre dir="ltr">beta = [0, 8, 6, 1, 3, 7, 2, 4, 5]
eta  = [10, 19, 22, 14, 18, 15, 11, 7, 6]
U0   = [10, 11, 16, 13, 15, 8, 9, 3, 1]
U1   = [19, 14, 4, 17, 12, 7, 5, 2, 6]</pre></article>
<article class="coefficient-card"><h4 dir="auto">n=9; parts=3+3+3 — فرد؛ k=4s</h4><pre dir="ltr">beta = [0, 5, 3, 1, 8, 7, 2, 6, 4]
eta  = [16, 8, 5, 13, 12, 17, 9, 20, 21]
U0   = [16, 3, 2, 12, 4, 10, 7, 14, 17]
U1   = [8, 0, 13, 11, 9, 6, 18, 15, 5]</pre></article>
<article class="coefficient-card"><h4 dir="auto">n=9; parts=3+6 — فرد؛ k=4s+2</h4><pre dir="ltr">beta = [3, 4, 5, 0, 7, 6, 8, 1, 2]
eta  = [10, 7, 6, 11, 19, 22, 14, 18, 15]
U0   = [7, 3, 1, 11, 12, 16, 6, 17, 13]
U1   = [4, 2, 5, 19, 15, 8, 10, 14, 9]</pre></article>
<article class="coefficient-card"><h4 dir="auto">n=9; parts=3+6 — فرد؛ k=4s</h4><pre dir="ltr">beta = [1, 6, 7, 0, 2, 3, 5, 4, 8]
eta  = [17, 12, 21, 13, 9, 20, 5, 8, 16]
U0   = [16, 6, 14, 13, 7, 17, 0, 4, 8]
U1   = [11, 15, 10, 9, 18, 2, 3, 12, 5]</pre></article>
<article class="coefficient-card"><h4 dir="auto">n=9; parts=4+5 — فرد؛ k=4s+2</h4><pre dir="ltr">beta = [3, 4, 5, 6, 0, 7, 8, 2, 1]
eta  = [14, 7, 6, 11, 10, 19, 22, 15, 18]
U0   = [11, 3, 1, 5, 10, 12, 14, 13, 17]
U1   = [4, 2, 6, 8, 19, 15, 7, 16, 9]</pre></article>
<article class="coefficient-card"><h4 dir="auto">n=9; parts=4+5 — فرد؛ k=4s</h4><pre dir="ltr">beta = [2, 3, 5, 4, 0, 1, 6, 7, 8]
eta  = [9, 20, 5, 8, 16, 13, 12, 21, 17]
U0   = [7, 17, 0, 4, 16, 12, 6, 14, 9]
U1   = [18, 2, 3, 5, 13, 11, 15, 10, 8]</pre></article>
<article class="coefficient-card"><h4 dir="auto">n=9; parts=9 — فرد؛ k=4s+2</h4><pre dir="ltr">beta = [0, 8, 7, 6, 1, 2, 3, 4, 5]
eta  = [10, 19, 14, 22, 18, 15, 11, 7, 6]
U0   = [10, 11, 7, 16, 17, 13, 8, 3, 1]
U1   = [19, 6, 15, 12, 14, 9, 4, 2, 5]</pre></article>
<article class="coefficient-card"><h4 dir="auto">n=9; parts=9 — فرد؛ k=4s</h4><pre dir="ltr">beta = [0, 1, 6, 7, 8, 2, 4, 5, 3]
eta  = [13, 17, 12, 21, 16, 20, 9, 8, 5]
U0   = [13, 16, 6, 14, 8, 18, 5, 3, 2]
U1   = [17, 11, 15, 9, 12, 7, 4, 0, 10]</pre></article>