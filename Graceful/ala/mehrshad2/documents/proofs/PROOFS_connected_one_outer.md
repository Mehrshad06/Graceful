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


---
مسیر اجرای کدها و داده‌های این سند: `C:\0Me\IUST\Graceful\Graceful\ala\mehrshad2`؛ مسیرهای دادهٔ قدیمی نسبت به این پوشه‌اند.
