# Why the standard parity tests do not produce nongraceful Ala cases

Date: 2026-11-14. This theorem concerns necessary conditions only. It neither constructs a graceful labeling nor proves that any presently unclassified graph is graceful.

In a graceful graph with q edges, the odd edge differences number O=ceil(q/2). They form exactly the edge cut between vertices assigned odd and even labels. The odd-labeled side S must therefore satisfy

    |delta(S)|=O,
    |S|<=ceil(q/2),
    |V minus S|<=floor(q/2)+1.

The last two bounds count available odd/even vertex labels in 0,...,q. We now prove that **every** Ala(m,G,k), m,k>=1,n>=3,t=2 has a cut satisfying all three requirements, regardless of the cycle partition of G.

Let s=m+k, q=n(s+2), V=s+2n. A subset containing a vertices of A, b of B, no C vertices and d of D has cut size

    n(a+d)+(m+2-2a)b.

Indeed AB contributes an+(m-2a)b, CD contributes nd, and the 2-regular core contributes 2b. No particular connections of the core are used.

## Case 1: s even

Take any s/2+1 outer vertices from A union D and no core vertices. Their cut size is n(s/2+1)=q/2=O. There are enough outer vertices because s>=2. Here |S|=s/2+1<=O. The spare capacity for the other side is

    (q/2+1)-(V-|S|)=(n-1)s/2-n+2>=1.

## Case 2: s odd and n even

One outer parameter is even. If k is even, take b=n/2, d=k/2, a=0, and no C. The cut size is n(m+k+2)/2=O. Now |S|=(n+k)/2<=O. Twice the spare even-label capacity is

    2*(q/2+1-(V-|S|))=(m-1)(n-2)+k(n-1)>=0.

If m is even instead, reverse the four layers: take n/2 C vertices and m/2 A vertices. The same proof applies with m,k exchanged.

## Case 3: s and n both odd

Suppose k is even, so m is odd. Take a=(m+1)/2, b=(n+1)/2, d=k/2 and no C. The cut size is

    n(s+1)/2+(n+1)/2=(q+1)/2=O.

Both vertex-label parity classes have capacity (q+1)/2. Here |S|=(s+n+2)/2, and the complementary size is (s+3n-2)/2. Their doubled spare capacities are (n-1)(s+1) and (n-1)s-n+3, respectively, both nonnegative since n>=3,s>=3. If m is even, reverse the layers.

This proves the cut/capacity theorem in all cases. parity_cut.py gives the selected vertices and checks the statement on actual core edge sets.

## Eulerian parity criterion

An Eulerian graceful graph must have q congruent to 0 or 3 modulo four, because its every cut is even and therefore O must be even. In Ala with positive outer parameters, all degrees are even exactly when n,m,k are all even: A,D have degree n, B degree m+2, C degree k+2. In that case q=n(m+k+2) is divisible by four automatically. Thus this Eulerian necessary condition also eliminates no admissible Ala parameter tuple.

These results explain why a failed search or the absence of a formula must not be presented as a nongracefulness proof. Stronger obstructions would need additional arguments. No genuine nongraceful parameter family is asserted here.


---
مسیر اجرای کدها و داده‌های این سند: `C:\0Me\IUST\Graceful\Graceful\ala\mehrshad2`؛ مسیرهای دادهٔ قدیمی نسبت به این پوشه‌اند.
