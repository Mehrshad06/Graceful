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


---
مسیر اجرای کدها و داده‌های این سند: `C:\0Me\IUST\Graceful\Graceful\ala\mehrshad2`؛ مسیرهای دادهٔ قدیمی نسبت به این پوشه‌اند.
