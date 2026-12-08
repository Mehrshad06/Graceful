# A weaker sufficient condition for two-sided outer extension

Let a graceful seed have B={0,g,...,g(n-1)} and C={X,X+h,...,X+h(n-1)}.
It suffices that min(A)>max(B), X>max(B union D), and that no seed A label
belongs to

    {X-1-e-t*h*n : 0<=e<h, t>=0}.

The old condition min(A)>max(C) is unnecessary. Only the displayed actual
edge orientations are needed; there is no edge between A and D.

For a,b>=0 retain B and the old D labels, shift old A,C by bhn, and add

    new A: q0+bhn+vgn-e, 1<=v<=a, 0<=e<g;
    new D: X+whn-1-e,   1<=w<=b, 0<=e<h.

Every old edge crosses from A or C to B or D with the indicated sign, so
its difference increases by bhn. Each D block fills the next hn values
below the shifted old differences. Indeed, to a shifted C label X+h*i+bhn
its differences are (b-w)hn+h*i+1+e. Together they partition [1,bhn].
New A blocks then fill [q0+bhn+1,q0+bhn+agn].

The new D labels lie above old B,D and below shifted C. Distinct D blocks
are disjoint. Their only remaining possible collision is with shifted old
A: equality is precisely A=X-1-e-(b-w)hn, excluded by the hypothesis.
New A labels exceed all shifted old labels and all new D labels. Bounds
follow from X<=q0 and the seed bounds. This proves graceful labeling of
Ala(m0+ga,G,k0+hb) for all a,b>=0.

Implementation: relaxed_outer_extension.py. The forbidden-set test is
finite: for A<X it is exactly (X-A-1) modulo hn < h. This is a sufficient
construction theorem. Current searches have not yet found a new odd-n
family satisfying its premises. Their failures are not negative graph
classifications.


---
مسیر اجرای کدها و داده‌های این سند: `C:\0Me\IUST\Graceful\Graceful\ala\mehrshad2`؛ مسیرهای دادهٔ قدیمی نسبت به این پوشه‌اند.
