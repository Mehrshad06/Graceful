# Arbitrary affine labels: proof by signed AP boundaries

This is a sufficient construction theorem, not a classification theorem.
It generalizes the earlier slope-0-or-n certificate. Vertex labels may now
have arbitrary integer slopes, and a C vertex may lie inside a D stream.

Fix the core, the finite outer size m, and a parameter r. Every finite
vertex has a label ar+b. A D stream has labels

    ar+b+s*j,       0<=j<L(r),       L(r)=cr+d,

where all streams use the same positive integer step s. Their combined
length plus the number of exceptional D vertices is k(r). The required
edge count is q(r)=n(m+k(r)+2).

Split the parameter as r=s*u+rho, 0<=rho<s. All label slopes in u are then
divisible by s. For a C vertex and a stream write z(u)=C(u)-D_start(u).
The number of stream vertices strictly below C is

    h(u)=min(L(u),max(0,ceil(z(u)/s))).

For fixed rho the unclipped ceiling is an integer affine function of u.
Comparing affine slopes first, then constants, determines which clipping
case holds for all sufficiently large u. Each necessary inequality has
an explicit integer threshold, obtained without sampling.

The stream's differences split into at most two increasing APs:

    start z-s(h-1),     length h;
    start s*h-z,       length L-h.

A length identically zero contributes no strip. Otherwise require positive
length and positive first difference from the computed threshold onward.
Thus the formula handles crossings as well as streams wholly above or
below C. Every remaining AB, core, or exceptional-CD edge is one affine
singleton after its absolute-value sign is fixed by an affine inequality.

For a strip with positive start a and length l, introduce its signed
boundary contribution

    +x^a - x^(a+s*l).

For a singleton difference e this is +x^e-x^(e+s). Collect these boundaries
for all edges. Check the finite identity

    sum(all signed boundaries) = sum_(i=1)^s (x^i-x^(q+i)).

Each exponent is an affine function of u. Equality of the signed multisets
of (slope,constant) proves this identity for every u. Since

    (1-x^s)*(x+x^2+...+x^q) = sum_(i=1)^s (x^i-x^(q+i)),

and the polynomial ring over the integers has no zero divisors, cancelling
the nonzero polynomial (1-x^s) proves that the multiset of edge differences
is exactly {1,...,q}. Multiplicity is included; no repeated difference can
be hidden in this identity. This is not an identity inferred from examples.

Vertex injectivity and bounds are separate obligations. Check 0<=label<=q
for every finite vertex and for the first/last vertex of each nonempty
stream. Exclude every finite-finite affine equality beyond a threshold.
For a finite vertex x and a stream, either (x-D_start) has a nonzero fixed
residue modulo s, or its possible stream index (x-D_start)/s is affine;
require this index to stay below zero or at least L. For two streams with
the same residue, require their numeric intervals to be disjoint. Streams
with different residues cannot collide. These are all vertex pairs, so
the checks prove injectivity for the entire claimed parameter class.

Implementation: affine_strip_certificate.py. Its proof output gives the
accepted parameter residues and their exact lower thresholds. Rejection
means only that this particular proposed formula has not passed the
certificate, not that the graph is nongraceful.

## Discovering the slopes efficiently

affine_lift_milp.py starts from an exact finite graceful seed. It proposes
integer slopes for the vertices and starts of one or more growing D streams.
After fixing a proposed eventual above/inside/below geometry, every signed
boundary has a known constant and a slope linear in those unknowns.
Boundary constants must balance first. This cheap exact check discards most
geometries before optimization. For the survivors, match positive and
negative boundaries with equal constants, requiring equal slopes. Unique
matches yield ordinary linear equations; ambiguous matches use binary
assignment variables and bounded indicator equations.

The optimizer's floating solution is not itself a proof. Integer proposals
go through the independent exact certificate above, then through full graph
difference checks. The method recovered the already proved two-C6 formula
from a single k=1 seed with only 14 integer variables and no matching binaries.
This control has C slopes 3 and 6, outside the old 0-or-n restriction.
verify_affine_strip_certificate.py also checks a stream crossing a C label
and rejects a deliberately corrupted formula.

In the current new-seed runs no additional infinite family passed this
method. The failure files retain that distinction. In particular, a fit to
two successful small k values is never accepted as a general formula.


---
مسیر اجرای کدها و داده‌های این سند: `C:\0Me\IUST\Graceful\Graceful\ala\mehrshad2`؛ مسیرهای دادهٔ قدیمی نسبت به این پوشه‌اند.
