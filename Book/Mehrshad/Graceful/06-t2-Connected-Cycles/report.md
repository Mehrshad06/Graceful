برای تمام n>=3 با یک اندازهٔ بیرونی برابر یک، فرمول عمومی وجود دارد. برای تمام n=4w+2>=6، هر دو اندازهٔ بیرونی دلخواه‌اند. در n مضرب چهار با حداقل یک اندازهٔ بیرونی زوج، خانوادهٔ S برقرار است. با گواهی‌های شاخهٔ جدید، تمام nهای زوج از ۴ تا ۶۲ با هر دو اندازهٔ بیرونی دلخواه پوشش دارند. این نتیجه همهٔ nهای فرد یا تمام nهای مضرب چهار را پوشش نمی‌دهد.

## متن کامل اثبات: PROOFS_connected_one_outer

# Every connected core with one outer vertex

**Theorem.** For every n>=3 and m>=1, Ala(m,C_(2n),1) has the explicit graceful labeling below. Reversing the four layers gives every Ala(1,C_(2n),k), k>=1. This establishes the whole one-outer-vertex case for connected cores, including odd n. It does not classify disconnected cores or arbitrary m,k>1.

Index b_i,c_i by i=0,...,n-1, with b_i adjacent to c_i,c_(i+1 mod n), and index A by 0<=j<m. In both parities put

    f(b_i)=i,          f(a_j)=(4+j)n.

## Odd n=2r+1, r>=1

Set

    f(d)=6r+3,
    f(c_0)=3r+2,
    f(c_i)=3r+1-i        for 1<=i<r,
    f(c_r)=5r+2,
    f(c_i)=8r+4-i        for r<i<=2r.

The C label sets are {3r+2}, [2r+2,3r], {5r+2}, [6r+4,7r+3]. Empty intervals are omitted. All are disjoint, above B=[0,2r], and below A's minimum 8r+4. D=6r+3 lies strictly between the last two displayed ranges and equals no vertex label. Thus all vertices are distinct and lie between zero and q=(m+3)n, attained by a_(m-1).

For each i>=1, c_i is adjacent to b_i and b_(i-1), so its two core differences are f(c_i)-i and that value plus one. For i=0 the pair is {f(c_0),f(c_0)-2r}. Hence the core differences are exactly:

| C vertices | Core edge differences |
| --- | --- |
| c_0 | {r+2,3r+2} |
| 1<=i<r | [r+3,3r] |
| c_r | [4r+2,4r+3] |
| r<i<=2r | [4r+4,6r+3] |

The CD differences, in the same vertex groups, are {3r+1}, [3r+3,4r+1], {r+1}, [1,r]. Reading these intervals in numerical order gives the exact disjoint tiling

    [1,r], {r+1}, {r+2}, [r+3,3r],
    {3r+1}, {3r+2}, [3r+3,4r+1],
    [4r+2,4r+3], [4r+4,6r+3].

This is [1,6r+3]=[1,3n], each number once. For r=1 the empty core interval [4,3] and CD interval [6,5] disappear, and the same tiling remains valid.

## Even n=2r, r>=2

Set

    f(d)=3r-1,
    f(c_0)=6r,
    f(c_i)=3r-1-i        for 1<=i<r,
    f(c_r)=4r-1,
    f(c_i)=8r-i          for r<i<2r.

The C label sets are {6r}, [2r,3r-2], {4r-1}, [6r+1,7r-1]. These are pairwise disjoint, above B=[0,2r-1], below the least A label 8r, and exclude D=3r-1. All labels therefore satisfy injectivity and bounds.

The core pairs from c_0 are {4r+1,6r}. Those from 1<=i<r give [r+1,3r-2]; c_r gives [3r-1,3r]; and r<i<2r give [4r+2,6r-1]. The total core difference set is

    [r+1,3r] union [4r+1,6r].

CD differences are {3r+1}, [1,r-1], {r}, [3r+2,4r], respectively, so their union is [1,r] union [3r+1,4r]. Core and CD differences thus tile [1,6r]=[1,3n] exactly once.

## Complete the proof for both parities

Each a_j contributes all differences [(3+j)n+1,(4+j)n] to B, because B is labeled consecutively from zero. These disjoint intervals tile [3n+1,(m+3)n]. Combining with the core and CD result proves that every edge difference 1,...,q occurs once.

Layer reversal is the explicit isomorphism (A,B,C,D)->(D,C,B,A), with i->-i mod n on both core sides to restore b_i~c_i,c_(i+1). Applying the formula with m=k and reversing gives the claimed arbitrary k with m=1.

## Provenance and reproducibility

The odd and even formulas arose from three_segment_symbolic.cpp, which enumerates interval orders and solves their linear identities exactly. Its output is results/three_segment_symbolic.json; the rows used are 11 and 0 in zero-based indexing. Discovery skipped rank-deficient systems, so it was never advertised as exhaustive over all possible interval templates. The theorem above is a direct proof independent of that search and independent of n's tested range.

connected_one_outer.py implements these formulas and general_t2.verify independently checks the complete labeled graph. Results and concrete examples are saved in results/connected_one_outer_validation.json and results/connected_one_outer_examples.json. No symbolic regression library was used.


## متن کامل اثبات: PROOFS_one_outer_vertex

# Connected n divisible by four with one outer vertex

This is a sufficient construction for every m>=1, k=1 and connected core C_(2n), where n=4u>=4. Reversing the layers gives every m=1,k>=1. It does not settle both outer parameters odd and greater than one, or arbitrary disconnected cores.

Put r=n/2=2u and p=r/2=u. Index B,C by 0,...,n-1 with b_i adjacent to c_i,c_(i+1 mod n). Define

    f(a_j)=(4+j)n,                           0<=j<m,
    f(b_i)=i,
    f(d_0)=9r/2,
    x=7r/2, y=11r/2+1,
    f(c_i)=x+p+r-1-i                       if p<=i<p+r,
           y+p-1-i                        if 0<=i<p,
           y+p-1+n-i                      if p+r<=i<n.

All labels are integers because r is even. The low C labels form [7r/2,9r/2-1]; the high C labels form [11r/2+1,13r/2]. The sole D label lies strictly between these ranges. B is [0,2r-1], A starts at 8r, and its largest label is (m+3)n=q. These ranges are pairwise disjoint and lie in [0,q]. Thus vertex labels are injective.

For completeness the core interval calculation can be verified without any search. For a low c_j, its neighbors are b_j,b_(j-1). For p<=j<p+r the respective differences are x+p+r-1-2j and x+p+r-2j. These pairs tile [x-p-r+1,x-p+r]=[2r+1,4r]. There is no wrapped predecessor in this range.

For high j in [1,p-1] or [p+r,n-1] the two differences are consecutive, with initial values y+p-1-2j and y+p-1+n-2j respectively. They supply the intervals [y-p+1,y+p-2] and [y+p-n+1,y-p]. An empty interval is omitted. At j=0 the two wrapped differences are y+p-1 and y+p-n. The two intervals meet without a gap because n=2r. Together with the endpoints they give [y+p-n,y+p-1]=[4r+1,6r]. This calculation also covers p=1.

The D-to-low-C differences are exactly [1,r]; D-to-high-C differences are [r+1,2r]. Consequently the core and CD edges together give [1,6r]=[1,3n] once each. For a_j, differences to all B are [(3+j)n+1,(4+j)n]. These intervals tile [3n+1,(m+3)n]. Hence the entire edge difference set is [1,q] with multiplicity one, proving gracefulness.

The formula is implemented by one_outer_vertex.construct. Its independent whole-graph checks are in results/one_outer_vertex_validation.json; these checks supplement the proof rather than replace it.

This arose from the two-run macro equations in two_run_macro.py: order S1,S2,L1,L2 permits p=r/2 at k=1. Other failed macro orders are restrictions of that template, never nongracefulness certificates.


## متن کامل اثبات: PROOFS_odd_cycle_even_outer

# Connected n=5 and n=11 with an even outer size

Date: 2026-11-14. **Theorem:** For n=5 or n=11 and every m,k>=1 such that m is even or k is even, Ala(m,C_(2n),k) is graceful by the formulas below. The already proved one-outer-vertex theorem also covers m=1 or k=1. Both-odd m,k>1 and disconnected cores of these n values are not settled by this theorem.

All core indices are zero-based, b_i~c_i,c_(i+1 mod n). We give m=2 seeds for k>=2, then extend m by pairs. Reversing the four layers gives the case of even k.

## 1. n=5, the explicit seed

For m=2,k>=2 use

    A=[5k+20,5k+19],
    B=[0,4,8,2,6],
    C=[5k+3,5k+10,5,5k+9,5k+6],
    D=[1] union {11+5l:0<=l<k-1}.

Vertex labels are distinct: B uses 0,2,4,6,8; the low C label is 5 and the exceptional D label is 1. The D progression starts at 11 and ends at 5k+1. High C labels are 5k+3,5k+6,5k+9,5k+10, all above this progression for k>=2. Both A labels are still higher. The maximum is q=5k+20.

The low C has core differences {1,3} and difference 4 to d=1. Its differences to the D progression are 6,11,...,5k-4. The four high C vertices' progression differences, in increasing order, are

    2,7,...,5k-8;
    9,14,...,5k-1;
    8,13,...,5k-2;
    5,10,...,5k-5.

Together with {1,3,4}, these give [1,5k] with exactly {5k-3,5k} omitted. This statement holds at k=2, when each progression has one entry.

The four high C vertices' core differences are

    c_0: {5k+3,5k-3},
    c_1: {5k+10,5k+6},
    c_3: {5k+1,5k+7},
    c_4: {5k+4,5k}.

Their differences to d=1 are 5k+2,5k+9,5k+8,5k+5. Thus these twelve edges give {5k-3,5k} union [5k+1,5k+10]. The AB differences are [5k+11,5k+20]. Every difference 1,...,q occurs once, proving the seed.

## 2. n=11, the explicit seed

For m=2,k>=2 use

    A=[11k+44,11k+43],
    B=[0,2,4,6,8,10,12,14,16,18,20],
    C=[11k+13,11k+22,11k+23,11k+16,11k+7,
       11,11k+19,3,11k+20,11k+21,13],
    D=[5] union {25+11l:0<=l<k-1}.

The three constant C labels 3,11,13 are odd and distinct from B, d=5 and the progression. The progression starts at 25 and ends at 11k+3. High C labels start at 11k+7, and their maximum is 11k+23. A starts at 11k+43, so all vertices are distinct and in [0,11k+44].

Here is a short finite residue verification. The eleven progression strips have starts, in C order,

    10,19,20,13,4,14,16,22,17,18,12.

Modulo eleven these are all residues exactly once. In residue r=1,...,11 the start is r+11*u_r, where

    u=[1,1,1,0,1,1,1,1,1,0,1].

The three constant C vertices' six core differences are {1,3,5,7,9,11}; their differences to d=5 are {2,6,8}. Their union is every r in [1,11] except {4,10}, exactly the low complement of those strips.

For each high C vertex, subtract 11k from its two core differences and its difference to d=5. The triples are, in their C order,

    {13,-7,8}, {22,20,17}, {21,19,18}, {12,10,11},
    {1,-1,2}, {9,7,14}, {6,4,15}, {5,3,16}.

Their union is {-7,-1} union [1,22], with every number once. These fill the two strip-complement holes 11k-7,11k-1 and then the whole interval [11k+1,11k+22]. Finally AB gives [11k+23,11k+44]. This proves the seed for every k>=2; positivity of the two negative-offset differences is ensured by k>=2.

Equivalently these are the exact finite identities of PROOFS_periodic_certificates.md with E=1,J=1. Both proofs are independent of the discovery parameter k=20.

## 3. Every even m and the layer reversal

In either seed B is a permutation of {0,2,...,2(n-1)}. If the current edge count is q, append two A labels q+2n and q+2n-1. Their 2n new differences are exactly [q+1,q+2n], while the old labels and differences remain valid. For m=2a+2 the full A formula is

    [q0,q0-1] union {q0+2nt-e:1<=t<=a,e=0,1},

where q0=n(k+4); every other layer retains the seed formula. This proves all even m with k>=2.

For k=1 use PROOFS_connected_one_outer.md. To cover even k and arbitrary m, construct the even-m formula with outer sizes exchanged and reverse (A,B,C,D) into (D,C,B,A), replacing each core index i by -i mod n. This is an explicit isomorphism, not a fresh existence claim.

## Code, verification and limits

odd_cycle_even_outer.py contains fixed seed constants and the construction. It does not depend on rediscovering a witness. verify_periodic_certificates.py checks the affine identities, compares both parameter conventions, deliberately rejects corrupted data, and verifies complete graphs over multiple outer parameters. Results are saved in results/periodic_certificate_verification.json.

For both-odd m,k>1 the module raises UnprovedCase. That means this formula family has not established the case; it is not a nongracefulness conclusion. The full arbitrary-core classification remains unproved.


## متن کامل اثبات: PROOFS_FA_connected_even_through34

# تمام هسته‌های تک‌دوری با n زوج از ۴ تا ۳۴، برای هر m,k مثبت

قضیه: برای هر n زوج با ۴<=n<=۳۴ و هر m,k>=1، گراف علا با هستهٔ C_(2n) و t=2 گریسفول است. همچنین قضیهٔ قدیمیِ R تمام n=4w+2 را بدون کرانِ بالا پوشش می‌دهد. نتیجهٔ حاضر دربارهٔ تک‌دوری است؛ هسته‌های چنددوری باید جداگانه از سطرِ مخصوصِ خود استفاده کنند.

## انتخابِ فرمول

- اگر n=4w+2 باشد، فرمول R و اثباتِ بازه‌های آن در `PROOFS_FA_COLLECTION.md` است.
- برای n=4، فرمولِ کاملِ همان سند به کار می‌رود.
- برای n=8,12,16,20,24,28,32، سطرِ افرازِ تک‌جزئیِ [n] از `PROOFS_FA_new_full_outer.md` را انتخاب کنید. فرمول مشترک A_j=n(k+3+j) است و B و زوج‌های ضرایبِ C و D از همان سطر گرفته می‌شوند.

این‌ها تمام nهای زوجِ بازهٔ اعلام‌شده را می‌پوشانند. وجودِ سطر برای nهای بعدی از این اثبات نتیجه نمی‌شود.

## نمونهٔ تازه: n=12 و هستهٔ C24

برای تمام m,k مثبت قرار دهید:

```text
A_j=12(k+3+j)، برای 0<=j<m
B=[0,8,7,9,5,10,1,3,11,6,4,2]
C=[12k+20,12k+19,12k+5,14,12k+18,12k+9,
   16,15,12k+27,12k+28,12k+14,12k+25]
D=[13] + [25+12l : 0<=l<k-1]
```

اختلاف‌های ثابتِ هسته و D استثنایی برابر {1,2,3,5,6,7,12,14,15} هستند. بقیهٔ اختلاف‌های خارج از تصاعد D، از نوع 12k+h هستند؛ ثابت‌های h عیناً در سطرِ گواهیِ جدول ثبت شده‌اند. آغازِ دوازده تصاعدِ اختلاف، به‌ترتیبِ باقی‌مانده‌های ۱ تا ۱۲، عبارت است از:

```text
[13,26,27,4,17,18,19,8,9,10,11,24].
```

هر تصاعد k-1 عضو دارد. در هر باقی‌مانده، حفره‌های ابتدا و انتهای بازهٔ کامل با اختلاف‌های متناهیِ جدول پر می‌شوند؛ هویتِ دقیقِ F,H در جدول، اثباتِ تمام kهاست. سپس افزودنِ A_jها با مجموعهٔ B=[0,11]، تمام mها را می‌دهد. برخوردِ رأس‌ها و علامتِ اختلاف‌ها نیز برای k>=1 در گواهی کنترل شده‌اند.

## روشِ اثباتِ حالت‌های بزرگ‌تر

شرطِ جمعِ اختلاف‌ها در `PROOFS_FA_moment_guidance.md` انتخابِ Cهای ثابت را محدود کرد. برای n=24,28,32 ابتدا هستهٔ چنددوری با همان مجموعهٔ برچسب پیدا شد؛ سپس لمِ دقیقِ جابه‌جاییِ سه یال در `PROOFS_FA_three_edge_core_trades.md` آن را به یک دور تبدیل کرد. این عملیات چندمجموعهٔ اختلاف‌ها را برای تمام m,k حفظ می‌کند؛ بنابراین فقط یک نمونهٔ عددی را به نمونه‌ای دیگر تبدیل نکرده‌ایم، بلکه کلِ خانوادهٔ فرمولی منتقل شده است.

## اجرا و بررسی مستقل

`basic_proved_formulas.construct(m,k,[n])` فرمول را انتخاب می‌کند. `connected_even_through34.py` مجموعاً ۷۸۴ گراف را، شامل m=1000 و k=997، مستقلاً بررسی کرد. جدولِ کاملِ خانواده‌های تازه اکنون ۳۳ سطر دارد و ۱۳۰۳۵ بررسیِ موفق و ردِ ۳۳ گواهیِ خراب برای آن ثبت شده است. این بررسی‌ها مکملِ اثبات‌های هویتِ متناهی و انتقال‌اند.

در n=8، دو هستهٔ (2,2,2,2) و (2,2,4) هنوز فرمولِ تمام m,k ندارند؛ نتیجهٔ تک‌دوری نباید به آن‌ها تعمیم داده شود. حالت‌های n فرد و دامنهٔ کلیِ هسته‌های دلخواه نیز همچنان موضوع ادامهٔ پژوهش‌اند.


## متن کامل اثبات: PROOFS_FA_uniform_low_set

# حل صریح یک زیرمسئله برای تمام nهای مضرب ۴

این قضیه انتخاب Cهای ثابت را در قالب یک رأس استثنایی و یک تصاعد حل می‌کند. هنوز فرمول کامل گریسفول برای n دلخواه نیست؛ انتخاب Cهای متغیر و یال‌های هسته همچنان باید انجام شود.

فرض کنید n=4L، A=n(k+3)، B={0,...,n-1} و D=[n+1]+[2n+1+nl : 0<=l<k-1]. تعداد Cهای ثابت را L انتخاب می‌کنیم. بنویسید Cهای ثابت برابر n+v هستند. طبق رابطهٔ مجموع اختلاف‌ها، لازم است:

```text
tau = 0 اگر L بر ۳ بخش‌پذیر باشد؛ در غیر این صورت tau=1
V = (4L^2-3L-tau)/3
sum(v)=V.
```

tau وجود یا نبود برچسب ثابت n را نشان می‌دهد. برای L=1، مجموعهٔ offsetها {0} است. برای L>=2 فرمول زیر یک جواب صریح می‌دهد:

```text
h = L-tau
a = floor((5L-3+11tau)/6)
r = V - h*a - h(h-1)/2
v_i = a+i+I(i>=h-r),  0<=i<h
offsets = {v_i} به‌اضافهٔ {0}، فقط اگر tau=1
C_low = {n+v : v در offsets}
```

I شرط برابر ۱ است اگر شرط برقرار باشد و در غیر این صورت صفر است.

## اثبات

V صحیح است، چون 4L^2-3L با L^2 پیمانهٔ ۳ برابر است و L^2 فقط ۰ یا ۱ می‌شود. اگر tau=0، آنگاه h=L و:

```text
(V-h(h-1)/2)/h = (5L-3)/6.
```

اگر tau=1، تجزیهٔ 4L^2-3L-1=(L-1)(4L+1) نشان می‌دهد همین عبارت برابر (5L+8)/6 است. بنابراین در هر دو حالت a کف این عبارت و 0<=r<h است. افزودن ۱ به آخرین r عضو، مجموع را دقیقاً V می‌کند. اعضا متمایزند، چون بین دو عضو متوالی فاصلهٔ ۱ یا ۲ وجود دارد.

در حالت tau=0، کوچک‌ترین L ممکن ۳ است، پس a>=2 و بزرگ‌ترین offset حداکثر a+h<=2L است. در حالت tau=1 و L>=2، a>=3 و a+h<=(11L+2)/6<=2L است. بنابراین تمام offsetهای مثبت بین ۲ و 2L هستند؛ در حالت tau=1، عدد ۲ هم انتخاب نمی‌شود.

در نتیجه offset یک نداریم، پس برخورد با D استثنایی رخ نمی‌دهد. هیچ دو offset، حتی دو عضو برابر، مجموع n+2 ندارند، چون مجموعشان حداکثر 4L=n است. بنابراین تکرارِ اختلافِ ناشی از رابطهٔ v+w=n+2 نیز رخ نمی‌دهد. وقتی tau=1، offsetهای ۲ و n حذف‌اند؛ وجود offset صفر هم دقیقاً مطابق شرط مجموع است.

پس برای هر L مثبت، انتخاب C پایین با مجموع لازم و این قیود عدم‌تکرار ممکن است. این بخش دیگر به MILP یا حدس نمادین نیاز ندارد. وجودِ یک اتصالِ هسته که تمام اختلاف‌های باقی‌مانده را بسازد از این قضیه نتیجه نمی‌شود.

پیاده‌سازی: uniform_low_set.py. نتایج جست‌وجوی ادامهٔ گواهی در results/uniform_low_set_discovery.json ثبت می‌شود.


## راهنمای منابع

متن‌های این بخش از فایل‌های پژوهشی موجود گردآوری شده‌اند. منبع قابل ویرایش هر اثبات در پوشهٔ sources همراه همین گزارش است. ترتیب زمانیِ جمله‌های وضعیت با جدول گزارش نهایی تطبیق داده شود. متن‌های انگلیسی در پیوست، با زبان اصلی حفظ شده‌اند.
