برای هسته‌های کوچک، فرمول‌ها صریح‌اند. متن فارسی زیر تعریف، لم افزودن، حالت‌های n=3 و n=4، خانوادهٔ R و تکمیل n=6 را با افراز اختلاف‌ها توضیح می‌دهد. بندهای تاریخیِ انتهای منبع با جدول وضعیت نهایی این مجموعه خوانده شوند.

## متن کامل اثبات: PROOFS_FA_COLLECTION

# مجموعهٔ فارسیِ فرمول‌ها و اثبات‌های اصلی

این متن، نتایج اثبات‌شده را از مسیرهای جست‌وجوی هنوز ناموفق جدا می‌کند. حلِ لازم‌وکافیِ کل خانواده هنوز در دست نیست. تمام شماره‌گذاری‌ها از صفرند. بازهٔ [u,v] در صورت u>v تهی است.

## تعریف و قرارداد

چهار لایهٔ A,B,C,D به‌ترتیب m,n,n,k رأس دارند. تمام یال‌های A به B و C به D حاضرند. هستهٔ t=2 یک گراف دوبخشیِ سادهٔ ۲-منتظم است؛ بنابراین اجتماعِ دورهای زوج است. اگر نیم‌طول دورها r_1,...,r_s باشد، هر r_j>=2 و مجموع آن‌ها n است. در هر مؤلفه، b_i به c_i و c_(i+1 mod r_j) وصل می‌شود. تعداد یال‌ها q=n(m+k+2) است.

برچسب‌گذاری گریسفول یعنی برچسب‌های رأس‌ها اعداد صحیحِ متمایز در [0,q] باشند و قدرمطلق اختلافِ دو سرِ یال‌ها دقیقاً اعداد ۱ تا q را، هرکدام یک بار، بسازند. هیچ شکستِ جست‌وجویی به‌تنهایی خلافِ این تعریف را اثبات نمی‌کند.

## نتیجهٔ دوست شما و فرمولِ آن

حالتِ گزارش‌شدهٔ m=k=1، n=4w+2، t=2، برای اتصال تک‌دوری، در `FORMULA_FA_m1_k1_n4w2.md` با فرمول سه‌شاخه‌ای و اثبات کامل فارسی آمده است. چون فرمول و متنِ اثباتِ دوستتان در اختیار نیست، آن سند یک استخراج و اثبات مستقل از ساخت R پروژه است. نسبت دادنِ این فرمول به دوستتان بدون دیدن نوشتهٔ او درست نیست.

## لمِ افزودن رأس‌های لایهٔ A

فرض کنید برچسب‌گذاری گریسفول با q یال داریم و مجموعهٔ برچسب‌های B برابر {0,g,...,g(n-1)} است. g رأس تازه در A با برچسب‌های q+gn-e، برای 0<=e<g، اضافه کنید. اختلاف‌های تازه برابر q+gn-(gi+e) هستند. چون gi+e تمام اعداد ۰ تا gn-1 را دقیقاً یک بار می‌سازد، اختلاف‌های تازه دقیقاً [q+1,q+gn] خواهند بود. برچسب‌های تازه بالاتر از همهٔ برچسب‌های قبلی‌اند. پس گریسفول بودن حفظ می‌شود.

بعد از a بار تکرار، اندازهٔ A برابر m0+ga و برچسب‌های افزوده برابر q0+vgn-e، برای 1<=v<=a و 0<=e<g، هستند. فرضِ بیشینه بودنِ برچسب‌های A در بذر لازم نیست.

## n=3، تمام m,k مثبت

هسته فقط C6 است. همیشه B=[0,2,4].

اگر m=2a+1، قرار دهید q0=3k+9 و:

```text
A=[q0] + [q0+6v-e : 1<=v<=a, e=0,1]
C=[1,3k+8,3k+6]
D=[7+3l : 0<=l<k]
```

برای بذر m=1، سه گروه اختلافِ CD به‌ترتیب 6,9,...,3k+3؛ 4,7,...,3k+1؛ و 2,5,...,3k-1 هستند. اجتماع آن‌ها [1,3k+3] به‌جز {1,3,3k+2} است. اختلاف‌های هسته {1,3,3k+8,3k+6,3k+4,3k+2} و اختلاف‌های AB برابر {3k+9,3k+7,3k+5} هستند؛ پس همهٔ [1,q0] دقیقاً یک بار پوشیده می‌شود.

اگر m=2a+2، قرار دهید q0=3k+12 و:

```text
A=[q0,q0-1] + [q0+6v-e : 1<=v<=a, e=0,1]
C=[3k+5,3k+6,1]
D=[3] + [7+3l : 0<=l<k-1]
```

در بذر m=2، یال‌های متصل به d با برچسب ۳، اختلاف‌های {3k+2,3k+3,2} را می‌دهند. بقیهٔ یال‌های CD بازهٔ [4,3k] را با سه تصاعدِ گام ۳ می‌پوشانند. هسته اختلاف‌های {3k+5,3k+1,3k+6,3k+4,1,3} را می‌دهد. اجتماعِ هسته و CD برابر [1,3k+6] است؛ AB بازهٔ [3k+7,3k+12] را می‌دهد. برای k=1 تصاعدهای تهی حذف می‌شوند و همان نتیجه برقرار است.

در هر دو بذر، B و C کوچک و سپس D و Cهای بزرگ و A، برچسب‌های متمایز در [0,q0] دارند؛ این موضوع مستقیماً از فهرست‌ها بررسی می‌شود. لمِ افزودن با g=2 تمام اندازه‌های همان زوجیت را ثابت می‌کند.

## n=4، هر دو هسته و تمام m,k مثبت

در هر دو حالت A_j=4(k+3+j) و D_l=5+4l. برای C8، قرار دهید B=[0,1,2,3] و C=[4k+8,4,4k+3,4k+9]. برای دو C4، قرار دهید B=[0,2,1,3] و C=[4k+7,4,4k+4,4k+9].

در حالت اول، CD بازهٔ [1,4k+4] به‌جز {3,4,4k+1,4k+2} را می‌سازد. هسته همین چهار عدد به‌علاوهٔ [4k+5,4k+8] را می‌دهد. در حالت دوم، اعداد حذف‌شدهٔ CD برابر {2,4,4k+1,4k+3} هستند و باز هسته همان حفره‌ها و [4k+5,4k+8] را پر می‌کند. این ادعا از تفریق هر C از تصاعد D با گام ۴ به دست می‌آید.

پس در هر دو حالت، هسته و CD دقیقاً [1,4k+8] هستند. هر A_j چون به B با مجموعهٔ [0,3] متصل است، چهار اختلاف متوالی می‌دهد؛ اجتماعِ آن‌ها [4k+9,q] است. B در [0,3]، C کوچک برابر ۴، D در [5,4k+1]، Cهای بزرگ بالاتر از آن و A بالاتر از همه قرار دارند؛ پس تزریق و کرانِ رأس‌ها نیز برقرار است.

## هستهٔ تک‌دوری، n=4w+2، تمام m,k مثبت

این نتیجه فرمولی برای دامنه‌ای بزرگ‌تر از حالتِ m=k=1 است. قرار دهید n=4w+2، r=2w+1، و:

```text
A_j=(k+3+j)n                 0<=j<m
B_i=i                       0<=i<n
D_l=n+w+rl                  0<=l<k

C_i=(k+2)n-i                0<=i<=w
C_i=6w+3+rk-i               w+1<=i<=3w+1
C_i=(k+3)n-i                3w+2<=i<=4w+1
```

تفریقِ دو همسایهٔ B از Cهای شاخهٔ میانی، اختلاف‌های [rk+1,rk+n] را می‌سازد؛ برای دو شاخهٔ دیگر، با در نظر گرفتنِ همسایهٔ دوریِ c_0، اختلاف‌ها [(k+1)n+1,(k+2)n] هستند. محاسبه همان جفت‌های متوالیِ اثباتِ حالتِ دوستتان است، با انتقالِ شاخهٔ میانی به‌اندازهٔ r(k-1) و دو شاخهٔ دیگر به‌اندازهٔ n(k-1).

Cهای میانی یک بازهٔ rتایی و D یک تصاعد با گام r هستند؛ اختلاف‌هایشان [1,rk] است. Cهای بزرگ نیز بازه‌ای rتایی دارند و اختلاف‌هایشان با D دقیقاً [rk+n+1,(k+1)n] است. در نهایت AB بازهٔ [(k+2)n+1,q] را می‌دهد. پنج بازهٔ حاصل جدا و متوالی‌اند و تمام [1,q] را می‌پوشانند. ترتیبِ B، D، C میانی، C بزرگ و A نیز تزریق و کران را ثابت می‌کند.

این فرمول برای هستهٔ تک‌دوری است. انتقال به یک هستهٔ چنددوری فقط وقتی مجاز است که گواهیِ اختلاف‌های دو گروهِ C در `PROOFS_R_trades.md` برقرار باشد. گواهی‌های تمام افرازهای n=10 و n=14 موجودند؛ نتیجه برای n دلخواه و تمام افرازها هنوز اثبات نشده است.

## n=6، حالتِ دو دور C6 و تمام m,k مثبت

سه رأس اول B و C مؤلفهٔ اول و سه رأس بعدی مؤلفهٔ دوم‌اند:

```text
A_j=6(k+3+j)
B=[0,2,4,1,3,5]
C=[3k+7,6k+12,6k+10,3k+6,3k+5,6k+14]
D_l=7+3l
```

CD برای سه C پایین، [1,3k] را می‌دهد. برای سه C بالا، [3k+6,6k+7] به‌جز {3k+7,6k+6} را می‌دهد. هسته در گروه پایین، [3k+1,3k+5] و 3k+7 را می‌سازد؛ در گروه بالا، 6k+6 و [6k+8,6k+12] را می‌سازد. AB دقیقاً [6k+13,q] است. بنابراین همهٔ اختلاف‌ها یک بار ظاهر می‌شوند. B، سپس D، سپس C پایین و C بالا و A، مجموعه‌های متمایزی در [0,q] هستند. سه افراز دیگر n=6 با گواهیِ انتقال R پوشش داده می‌شوند؛ در نتیجه n=6 برای تمام هسته‌ها حل شده است.

## گواهی‌های تناوبی و جدولِ فرمول‌های بزرگ‌تر

در `PROVED_PERIODIC_FORMULAS_FA.md` فرمول‌های ۳۷ هسته به فارسی آمده‌اند. اثباتِ مشترکشان چنین است: اختلافِ هر C با بخشِ تصاعدیِ D، یک تصاعدِ اختلاف با گام n می‌سازد. آغازها باید تمام باقی‌مانده‌های ۱ تا n را یک بار داشته باشند. در هر باقی‌مانده، اعدادِ حذف‌شده از ابتدا و انتهای بازهٔ [1,q] صریح و متناهی‌اند. اگر اختلاف‌های AB، هسته و Dهای استثنایی دقیقاً این دو فهرست را بدهند، کل [1,q] پوشیده می‌شود. برخوردِ رأس‌ها با حلِ برابری‌های خطی و بررسیِ باقی‌مانده‌ها جداگانه حذف می‌شود. سپس لمِ افزودن، تمام mهای مجاز را می‌دهد. بنابراین اعتبارِ نامحدود از هویتِ متناهی نتیجه می‌شود، نه از تعدادِ نمونه‌های آزمایش‌شده.

## دامنهٔ نتایج و مسیرِ مطالعه

فرمول و اثباتِ کاملاً فارسیِ حالتِ دوستتان در `FORMULA_FA_m1_k1_n4w2.md` است. فرمول‌های بزرگ‌تر در `PROVED_PERIODIC_FORMULAS_FA.md` و وضعیتِ جاری در `STATE_FA.md` هستند. برای n=5، قضیهٔ بذرهای متناهی و لمِ افزودن در `PROOFS_n5_frontier.md` آمده است؛ آن فایل جدولِ اعدادِ قابل بررسی دارد. تکمیلِ فارسیِ نتیجهٔ تازهٔ k=7 در `PROOFS_FA_n5_k7.md` است.

برای موانعِ منفی هنوز خانواده‌ای واقعاً غیرگریسفول اثبات نشده است. تمام دامنه‌های خارج از قضیه‌ها «حل‌نشده» هستند و از شکستِ قالب‌های امتحان‌شده، غیرگریسفول بودن نتیجه نمی‌شود.


## متن کامل اثبات: PROOFS_n3_all_outer

# Complete n=3 family: every positive m,k

**Theorem.** Ala(m,C6,k) is graceful for every m,k>=1, with the explicit formulas below. C6 is the only possible simple 2-regular bipartite core for n=3: its half-length partition is (3). Thus this is the complete n=3 classification.

The core convention is b_i~c_i,c_(i+1 mod3). In all cases put B=[0,2,4].

## Odd m=2a+1, a>=0

Put q0=3k+9 and

    A=[q0] union {q0+6t-e: 1<=t<=a, e=0,1},
    C=[1,3k+8,3k+6],
    D={7+3l:0<=l<k}.

For m=1, all vertex labels are distinct: the low labels are B={0,2,4} and c_0=1; D ranges from 7 to 3k+4 in steps of three; the two high C labels are 3k+6,3k+8; A=q0 is still higher. They lie in [0,q0]. The CD differences are

    c_0: 6,9,...,3k+3,
    c_1: 4,7,...,3k+1,
    c_2: 2,5,...,3k-1.

These are [1,3k+3] with exactly {1,3,3k+2} removed. The six core differences are

    c_0: {1,3},
    c_1: {3k+8,3k+6},
    c_2: {3k+4,3k+2}.

The AB differences are {3k+9,3k+7,3k+5}. Hence every difference 1,...,q0 occurs exactly once.

## Even m=2a+2, a>=0

Put q0=3k+12 and

    A=[q0,q0-1] union {q0+6t-e:1<=t<=a,e=0,1},
    C=[3k+5,3k+6,1],
    D={3} union {7+3l:0<=l<k-1}.

For m=2, B and c_2 give the low labels 0,1,2,4; D is 3 and the progression from 7 through 3k+1 (empty when k=1). High C labels 3k+5,3k+6 are distinct from these, and both A labels are higher. All lie in [0,q0].

The edges from d=3 to C have differences {3k+2,3k+3,2}. From the other D vertices the three C groups give, in increasing order,

    4,7,...,3k-2;
    5,8,...,3k-1;
    6,9,...,3k.

These three progressions tile [4,3k]. For k=1 all three are empty. The core differences are {3k+5,3k+1}, {3k+6,3k+4}, and {1,3}. Thus CD and core edges together tile [1,3k+6]. The two A vertices, with labels q0,q0-1, have differences q0,q0-1,...,q0-5 to B, exactly [3k+7,q0]. This proves the even base case.

## Extension to every m in its parity class

If the current edge count is q and B=[0,2,4], add two A vertices with labels q+6 and q+5. Their six new differences are

    {q+6,q+4,q+2} union {q+5,q+3,q+1}=[q+1,q+6].

Both labels exceed all old labels, so injectivity persists; the new edge count is q+6. Repeating a times gives precisely the displayed formulas for A and proves both parity families for all m.

More generally this argument proves a useful one-sided extension lemma without an alpha premise: if a graceful seed has B={0,g,...,g(n-1)}, adjoining g A vertices labeled q+gn-e, 0<=e<g, adds exactly the differences [q+1,q+gn]. This lemma is conditional on that B label set, not an existence theorem for arbitrary cores.

Implementation and independent checks are n3_all_outer.py and results/n3_all_outer_validation.json. The seeds were suggested by AP2_B_exact.cpp, then reduced to the closed progressions above and proved directly. Earlier fixed-B=[0,1,2] search exhaustion concerned that restricted template only and never contradicted this theorem.


## متن کامل اثبات: PROOFS_n4_all_cores

# Complete n=4 classification, with formulas for all positive m,k

**Theorem.** Every Ala(m,G,k) with n=4, t=2 and m,k>=1 is graceful. There are exactly two possible simple 2-regular bipartite cores up to isomorphism: C8 and C4 union C4, since the cycle half-lengths form a partition of 4 with parts at least two. The formulas below cover both. Vertex indices and canonical core adjacencies are those of general_t2.build_edges.

In both cases set

    f(a_j)=4(k+3+j),             0<=j<m,
    f(d_l)=5+4l,                0<=l<k.

For the connected C8 use

    B=[0,1,2,3],
    C=[4k+8,4,4k+3,4k+9].

For C4 union C4, with each component's two B and two C consecutive in the vertex indexing, use

    B=[0,2,1,3],
    C=[4k+7,4,4k+4,4k+9].

## Vertex labels

B uses exactly 0,1,2,3. The only small C label is 4. D labels are 5 modulo four, ranging from 5 to 4k+1. The three large C labels in either case are distinct and exceed 4k+1. They are at most 4k+9, below the smallest A label 4k+12. A labels are distinct and end at q=4(m+k+2). Thus all labels are injective and belong to [0,q].

## Connected core

The four C vertices' core differences are respectively

    {4k+8,4k+5}, {4,3}, {4k+2,4k+1}, {4k+7,4k+6}.

Thus the core supplies {3,4}, {4k+1,4k+2} and [4k+5,4k+8]. CD edges supply the following disjoint residue lists, displayed in increasing order:

    C_1: 1,5,...,4k-3,
    C_2: 2,6,...,4k-2,
    C_0: 7,11,...,4k+3,
    C_3: 8,12,...,4k+4.

Their union is [1,4k+4] with exactly {3,4,4k+1,4k+2} removed. Core and CD differences therefore tile [1,4k+8].

## Two C4 components

The first component's B labels are 0,2, the second's are 1,3. The four C vertices' core differences are

    {4k+7,4k+5}, {4,2}, {4k+3,4k+1}, {4k+8,4k+6}.

The core supplies {2,4}, {4k+1,4k+3} and [4k+5,4k+8]. The CD lists are

    C_1: 1,5,...,4k-3,
    C_0: 6,10,...,4k+2,
    C_2: 3,7,...,4k-1,
    C_3: 8,12,...,4k+4.

Their union is [1,4k+4] with exactly {2,4,4k+1,4k+3} removed. Again the combined core and CD differences are [1,4k+8] exactly once.

## Outer AB edges

For a_j, because the B label set is [0,3] in either case, its four AB differences are [4(k+2+j)+1,4(k+3+j)]. As j varies these intervals tile [4k+9,q]. This completes the gracefulness proof for every positive m,k.

Implementation: n4_all_cores.py. Independent validation and concrete examples: results/n4_all_cores_validation.json and results/n4_all_cores_examples.json. The formulas were suggested by the AP_D_cover.cpp and two_C4_AP_cover.cpp exact-cover searches, then proved by the residue partition above. Failures with other B pairings or AP restrictions were never assertions about the graphs themselves.


## متن کامل اثبات: PROOFS_n6_all_cores

# Complete n=6 family, with an explicit formula for two C6 components

Date: 2026-11-14. **Theorem:** Every Ala(m,G,k) with n=6, t=2 and m,k>=1 is graceful. All four possible core half-length partitions (6), (2,4), (2,2,2), (3,3) are covered. The first three already have the R-transfer certificates proved in PROOFS_R_trades.md. The formula below covers the remaining partition (3,3), outside those fixed R label sets.

## Formula for G=C6 union C6

On each component b_i is adjacent to c_i,c_(i+1 mod3), with vertices component-major. Set

    A_j=6(k+3+j),                 0<=j<m,
    B=[0,2,4, 1,3,5],
    C=[3k+7,6k+12,6k+10, 3k+6,3k+5,6k+14],
    D_l=7+3l,                    0<=l<k.

## Vertex injectivity and bounds

B is exactly [0,5]. D starts at 7 and ends at 3k+4. The three low C labels are [3k+5,3k+7], strictly above all D. The high C labels are 6k+10,6k+12,6k+14, strictly above the low group and distinct. The smallest A label is 6k+18, above every C label. The largest A label is 6(m+k+2)=q. Thus all vertex labels are distinct integers in [0,q]. Moreover this has the required alpha orientation, maximum in A, and C-B gap at least two, so the odd-lift lemmas apply for every m,k.

## CD differences

The low C labels are three consecutive integers, and D labels are spaced by three. Their differences tile [1,3k] once each.

For the high C labels, in increasing order, the differences are the progressions

    3k+6, 3k+9, ..., 6k+3;
    3k+8, 3k+11, ..., 6k+5;
    3k+10, 3k+13, ..., 6k+7.

These three residue classes modulo three give precisely [3k+6,6k+7] with {3k+7,6k+6} omitted. This holds also at k=1, where each progression has one entry.

## Core differences

The low C vertices, with their specified B neighbors, give

    c_0: {3k+7,3k+3},
    c_3: {3k+5,3k+1},
    c_4: {3k+4,3k+2}.

Their union is [3k+1,3k+5] together with {3k+7}.

The high C vertices give

    c_1: {6k+12,6k+10},
    c_2: {6k+8,6k+6},
    c_5: {6k+11,6k+9}.

Their union is {6k+6} together with [6k+8,6k+12]. These fill exactly the gaps between and within the CD intervals. Consequently core and CD edges together have every difference in [1,6k+12] exactly once.

## AB differences and completion

Since B is a permutation of [0,5], each A_j contributes the six consecutive differences [6(k+2+j)+1,6(k+3+j)]. These intervals tile [6k+13,q], proving gracefulness for all positive m,k.

Every simple 2-regular bipartite graph with six vertices per side is isomorphic to one of the four cycle partitions listed above. Together with the three old R certificates, this proves the complete n=6 theorem. n6_all_cores.py implements the four formula cases; its validation checks also verify eligibility for the odd lifts.

## Further parameter-uniform consequences

Odd replication of this two-C6 seed gives every odd number of copies of the seed, that is 2s disjoint C6 components for each positive odd s and every m,k>=1. Final n=6s. Edge-dependent odd lifts also permit changing component lengths, using the explicit permutation formulas from PROOFS_odd_cycle_lifts.md. For s=7 or 9, each of the two base half-lengths 3 can independently be replaced by 3 times an arbitrary partition of s. These consequences require no new search in m,k.

## How it was found and what has not been claimed

scan_two_C6_AP.py retained bounded exact-search witnesses under several arithmetic B templates. The k=7 witness with B=[0,2,4,1,3,5] suggested the formula above; direct residue calculations then proved it for all k, including even k and k=1. Finite samples did not establish the theorem. Failures under other arithmetic restrictions concern those templates only. No assertion of nongracefulness follows from the earlier fixed-R failure at (3,3).


## راهنمای منابع

متن‌های این بخش از فایل‌های پژوهشی موجود گردآوری شده‌اند. منبع قابل ویرایش هر اثبات در پوشهٔ sources همراه همین گزارش است. ترتیب زمانیِ جمله‌های وضعیت با جدول گزارش نهایی تطبیق داده شود. متن‌های انگلیسی در پیوست، با زبان اصلی حفظ شده‌اند.
