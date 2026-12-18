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


---
مسیر اجرای کدها و داده‌های این سند: `C:\0Me\IUST\Graceful\Graceful\ala\mehrshad2`؛ مسیرهای دادهٔ قدیمی نسبت به این پوشه‌اند.
