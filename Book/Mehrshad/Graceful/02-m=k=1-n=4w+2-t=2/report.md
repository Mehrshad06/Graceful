
## صورت مسئله
فرض کنید $m=k=1$، $t=2$ و $n=4w+2$ که $w\geq1$ عدد صحیح است. هسته، یک دور $C_{2n}$ است. رأس بالایی را $a$، رأس پایینی را $d$ و رأس‌های میانی را $b_i,c_i$ برای $0\leq i<n$ می‌نامیم. یال‌های هسته عبارت‌اند از $b_ic_i$ و $b_ic_{(i+1)\bmod n}$. رأس $a$ به همهٔ $b_i$ها و رأس $d$ به همهٔ $c_i$ها وصل است. بنابراین:
$$q=n+2n+n=4n=16w+8.$$
**قضیه.** این گراف برای هر $w\geq1$ گریسفول است. شرط تک‌دوری‌بودن هسته جزء فرض‌های قضیه است.

## فرمول برچسب‌گذاری
برچسب‌ها را مستقیماً با فرمول زیر می‌سازیم:
$$f(a)=16w+8,\qquad f(d)=5w+2,\qquad f(b_i)=i.$$
$$f(c_i)=\begin{cases}12w+6-i&0\leq i\leq w,\\8w+4-i&w+1\leq i\leq3w+1,\\16w+8-i&3w+2\leq i\leq4w+1.\end{cases}$$
برای استفاده از این فرمول، جست‌وجو لازم نیست؛ دانستن $w$ و شمارهٔ رأس کافی است.

## گام اول: برچسب رأس‌ها
مجموعهٔ برچسب‌های چهار بخش از این اعداد تشکیل می‌شود:
$$f(B)=[0,4w+1],\qquad f(d)=5w+2,$$
$$f(C)=[5w+3,7w+3]\ \sqcup\ [11w+6,13w+6],$$
$$f(a)=16w+8.$$
در اینجا $[x,y]$ یعنی تمام اعداد صحیح از $x$ تا $y$ و علامت $\sqcup$ یعنی اجتماع مجموعه‌های جدا. دو شاخهٔ بالا و پایینِ فرمول $C$، به‌ترتیب بازه‌های $[11w+6,12w+6]$ و $[12w+7,13w+6]$ را می‌سازند. پس همهٔ رأس‌ها برچسب‌های متمایز دارند و همهٔ برچسب‌ها در $[0,q]$ هستند.

## گام دوم: اختلاف‌های بین C و d
از هر برچسب $C$ عدد $5w+2$ را کم می‌کنیم. شاخهٔ میانی دقیقاً بازهٔ نخست و دو شاخهٔ دیگر دقیقاً بازهٔ دوم را می‌دهند:
$$L(CD)=[1,2w+1]\ \sqcup\ [6w+4,8w+4].$$
در هر گروه، هر اختلاف یک بار ظاهر می‌شود؛ زیرا برچسب‌های $C$ متمایزند و همگی از برچسب $d$ بزرگ‌ترند.

## گام سوم: اختلاف‌های هسته
برای $i\geq1$، دو همسایهٔ $c_i$ در $B$ برابر $b_i$ و $b_{i-1}$ هستند. همهٔ برچسب‌های $C$ از برچسب‌های $B$ بزرگ‌ترند؛ پس دو اختلاف برابرند با:
$$f(c_i)-i,\qquad f(c_i)-i+1.$$
برای شاخهٔ میانی، یعنی $w+1\leq i\leq3w+1$، این دو عدد عبارت‌اند از:
$$8w+4-2i,\qquad8w+5-2i.$$
این جفت‌های متوالی و جدا از هم، دقیقاً بازهٔ $[2w+2,6w+3]$ را می‌پوشانند.
در شاخهٔ نخست با $1\leq i\leq w$، دو اختلاف $12w+6-2i$ و $12w+7-2i$ بازهٔ $[10w+6,12w+5]$ را می‌سازند. در شاخهٔ آخر، دو اختلاف $16w+8-2i$ و $16w+9-2i$ بازهٔ $[8w+6,10w+5]$ را می‌سازند.
رأس $c_0$ به‌دلیل بسته‌شدن دور استثناست. همسایه‌های آن $b_0$ و $b_{n-1}$ هستند و دو اختلافش چنین‌اند:
$$12w+6,\qquad(12w+6)-(4w+1)=8w+5.$$
بنابراین دو شاخهٔ کناری با این دو اختلاف، بدون تکرار بازهٔ $[8w+5,12w+6]$ را می‌سازند. در نتیجه:
$$L(BC)=[2w+2,6w+3]\ \sqcup\ [8w+5,12w+6].$$

## گام چهارم: اختلاف‌های بین a و B
چون برچسب‌های $B$ دقیقاً از صفر تا $4w+1$ هستند و $f(a)=16w+8$ است، داریم:
$$L(AB)=[12w+7,16w+8].$$

## گام پنجم: کامل‌شدن اثبات
پنج بازهٔ به‌دست‌آمده به‌ترتیب عبارت‌اند از:
$$[1,2w+1],\quad[2w+2,6w+3],\quad[6w+4,8w+4],$$
$$[8w+5,12w+6],\quad[12w+7,16w+8].$$
این پنج بازه متوالی و دوبه‌دو جدا هستند و اجتماع آن‌ها تمام اعداد ۱ تا $q$ است. در هر بازه هم هر اختلاف دقیقاً یک بار ظاهر می‌شود. پس برچسب‌های یال‌ها دقیقاً $\{1,\ldots,q\}$ هستند. همراه با متمایزبودن برچسب رأس‌ها، گریسفول‌بودن ثابت شد.

## نمونهٔ عددی
برای $w=1$، داریم $n=6$ و $q=24$. برچسب‌ها چنین‌اند:
$$A=[24],\qquad B=[0,1,2,3,4,5],$$
$$C=[18,17,10,9,8,19],\qquad D=[7].$$
پنج بازهٔ اختلاف در این نمونه برابر $[1,3]$، $[4,9]$، $[10,12]$، $[13,18]$ و $[19,24]$ هستند. همهٔ اختلاف‌ها از ۱ تا ۲۴ دقیقاً یک بار ظاهر می‌شوند.

## منبع و کنترل مستقل
این فرمول استخراجی از خانوادهٔ R پروژه است. متن اولیه در FORMULA_FA_m1_k1_n4w2.md و پیاده‌سازی در friend_case_formula.py موجود است. در این نوبت، ۲۵۲ مقدار مختلف $w$، از جمله $w=1000$، با ساخت صریح همهٔ یال‌ها بررسی شد. اثبات حالت نامحدود، همان افراز بازه‌ها در گام‌های بالاست. این قضیه به هر هستهٔ چنددوری با درجهٔ دو تعمیم خودکار ندارد.


## نمونهٔ تصویری

<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 600 395" role="img" aria-label="Graceful example n=6"><line x1="300" y1="35" x2="60" y2="135" stroke="#777" stroke-width="1.1"/><line x1="300" y1="35" x2="156" y2="135" stroke="#777" stroke-width="1.1"/><line x1="300" y1="35" x2="252" y2="135" stroke="#777" stroke-width="1.1"/><line x1="300" y1="35" x2="348" y2="135" stroke="#777" stroke-width="1.1"/><line x1="300" y1="35" x2="444" y2="135" stroke="#777" stroke-width="1.1"/><line x1="300" y1="35" x2="540" y2="135" stroke="#777" stroke-width="1.1"/><line x1="60" y1="255" x2="300" y2="360" stroke="#777" stroke-width="1.1"/><line x1="156" y1="255" x2="300" y2="360" stroke="#777" stroke-width="1.1"/><line x1="252" y1="255" x2="300" y2="360" stroke="#777" stroke-width="1.1"/><line x1="348" y1="255" x2="300" y2="360" stroke="#777" stroke-width="1.1"/><line x1="444" y1="255" x2="300" y2="360" stroke="#777" stroke-width="1.1"/><line x1="540" y1="255" x2="300" y2="360" stroke="#777" stroke-width="1.1"/><line x1="60" y1="135" x2="60" y2="255" stroke="#777" stroke-width="1.1"/><line x1="60" y1="135" x2="156" y2="255" stroke="#777" stroke-width="1.1"/><line x1="156" y1="135" x2="156" y2="255" stroke="#777" stroke-width="1.1"/><line x1="156" y1="135" x2="252" y2="255" stroke="#777" stroke-width="1.1"/><line x1="252" y1="135" x2="252" y2="255" stroke="#777" stroke-width="1.1"/><line x1="252" y1="135" x2="348" y2="255" stroke="#777" stroke-width="1.1"/><line x1="348" y1="135" x2="348" y2="255" stroke="#777" stroke-width="1.1"/><line x1="348" y1="135" x2="444" y2="255" stroke="#777" stroke-width="1.1"/><line x1="444" y1="135" x2="444" y2="255" stroke="#777" stroke-width="1.1"/><line x1="444" y1="135" x2="540" y2="255" stroke="#777" stroke-width="1.1"/><line x1="540" y1="135" x2="540" y2="255" stroke="#777" stroke-width="1.1"/><line x1="540" y1="135" x2="60" y2="255" stroke="#777" stroke-width="1.1"/><circle cx="300" cy="35" r="16" fill="white" stroke="black"/><text x="300" y="40" text-anchor="middle" font-family="serif" font-size="15">24</text><circle cx="300" cy="360" r="16" fill="white" stroke="black"/><text x="300" y="365" text-anchor="middle" font-family="serif" font-size="15">7</text><circle cx="60" cy="135" r="16" fill="white" stroke="black"/><text x="60" y="140" text-anchor="middle" font-family="serif" font-size="15">0</text><circle cx="60" cy="255" r="16" fill="white" stroke="black"/><text x="60" y="260" text-anchor="middle" font-family="serif" font-size="15">18</text><circle cx="156" cy="135" r="16" fill="white" stroke="black"/><text x="156" y="140" text-anchor="middle" font-family="serif" font-size="15">1</text><circle cx="156" cy="255" r="16" fill="white" stroke="black"/><text x="156" y="260" text-anchor="middle" font-family="serif" font-size="15">17</text><circle cx="252" cy="135" r="16" fill="white" stroke="black"/><text x="252" y="140" text-anchor="middle" font-family="serif" font-size="15">2</text><circle cx="252" cy="255" r="16" fill="white" stroke="black"/><text x="252" y="260" text-anchor="middle" font-family="serif" font-size="15">10</text><circle cx="348" cy="135" r="16" fill="white" stroke="black"/><text x="348" y="140" text-anchor="middle" font-family="serif" font-size="15">3</text><circle cx="348" cy="255" r="16" fill="white" stroke="black"/><text x="348" y="260" text-anchor="middle" font-family="serif" font-size="15">9</text><circle cx="444" cy="135" r="16" fill="white" stroke="black"/><text x="444" y="140" text-anchor="middle" font-family="serif" font-size="15">4</text><circle cx="444" cy="255" r="16" fill="white" stroke="black"/><text x="444" y="260" text-anchor="middle" font-family="serif" font-size="15">8</text><circle cx="540" cy="135" r="16" fill="white" stroke="black"/><text x="540" y="140" text-anchor="middle" font-family="serif" font-size="15">5</text><circle cx="540" cy="255" r="16" fill="white" stroke="black"/><text x="540" y="260" text-anchor="middle" font-family="serif" font-size="15">19</text></svg>

شکل: نمونهٔ w=1؛ اعداد داخل رأس‌ها برچسب رأس‌اند. همهٔ ۲۴ اختلاف یال به‌صورت مستقل کنترل شده‌اند.
