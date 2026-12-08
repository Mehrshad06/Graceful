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


---
مسیر اجرای کدها و داده‌های این سند: `C:\0Me\IUST\Graceful\Graceful\ala\mehrshad2`؛ مسیرهای دادهٔ قدیمی نسبت به این پوشه‌اند.
