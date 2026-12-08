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


---
مسیر اجرای کدها و داده‌های این سند: `C:\0Me\IUST\Graceful\Graceful\ala\mehrshad2`؛ مسیرهای دادهٔ قدیمی نسبت به این پوشه‌اند.
