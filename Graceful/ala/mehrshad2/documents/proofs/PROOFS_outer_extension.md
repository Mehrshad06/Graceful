# Two-sided outer-layer extension, conditional on an arithmetic seed

Date: 2026-11-12. This lemma applies to any fixed 2-regular core; it does not assert that all cores admit the required seeds.

Let f be a graceful labeling of Ala(m0,G,k0), with n vertices per core side, and q0=n(m0+k0+2). Suppose:

    f(B)={0,g,...,g(n-1)},
    f(C)={X,X+h,...,X+h(n-1)},
    max f(B union D)<min f(A union C),
    min f(A)>max f(C).

Here g,h are positive integers, independent of vertex ordering. For any a,b>=0 one can label Ala(m0+ga,G,k0+hb) explicitly as follows:

    B labels: unchanged from the seed,
    C labels: old C labels + bhn,
    old A labels: old A labels + bhn,
    new A labels: q0+bhn+tgn-e,
                  1<=t<=a, 0<=e<g,
    old D labels: unchanged,
    new D labels: X+thn-1-e,
                  1<=t<=b, 0<=e<h.

### Proof by two commuting operations

Adding g new A vertices with labels q+gn-e, e=0,...,g-1, gives differences q+1,...,q+gn because g beta+e enumerates 0,...,gn-1. New labels are above the old maximum, so injectivity and the alpha/outer ordering persist.

To add h new D vertices, shift the entire high class A union C upward by hn. Every old edge difference increases by hn, giving hn+1,...,hn+q. The h new labels are X+hn-1-e. Their differences to the shifted C labels are h gamma+1+e, which give exactly 1,...,hn.

The new D labels lie above all old B,D labels and below the new C minimum. They also lie below new A because the old A minimum exceeded the old C maximum. Thus there are no vertex collisions. All labels remain within the new edge count. Both hypotheses on arithmetic sets persist, with X shifted by hn; the operations commute. Repeating them gives exactly the displayed formulas.

### Why this is only conditional progress

For a seed with C as an arithmetic progression, this reduces all reachable outer parameters to a residue class (m mod g,k mod h). To prove the full goal by this route, one must still prove existence and explicit formulas for enough seeds for **every** core, n and outer residue. No such seed theorem is asserted here.

The previously proved S constructions provide valid examples with g=1,h=2. For n divisible by four, starting at m0=1,k0=2 recovers all m and even k. The tests in results/outer_extension_validation.json check the implementation using those real seeds.


---
مسیر اجرای کدها و داده‌های این سند: `C:\0Me\IUST\Graceful\Graceful\ala\mehrshad2`؛ مسیرهای دادهٔ قدیمی نسبت به این پوشه‌اند.
