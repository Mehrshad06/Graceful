# No-gap reduction and circulant connectors: complete proofs

All graphs here are simple and bipartite, with n vertices on each side and constant degree t, 0≤t≤n. The outer sizes m,k are positive. Write p=|B₁|, r=|C₁|, h=e(B₁,C₁), u=2p−n, v=2r−n and g=Δ_G=2t(p+r)−4h−nt. The convention is Δ=E₁−E₀.

## Interval lemma

Fix T⊆C, |T|=r, and sort a_i=|N(b_i)∩T| in nondecreasing order. Assume a_{i+1}−a_i≤1.

1. The minimum p-subset sum is a₁+⋯+a_p and the maximum is a_{n−p+1}+⋯+a_n.
2. Move the index set {1,…,p} to {n−p+1,…,n} by increasing one index by one whenever its successor is unoccupied, moving rightmost indices first.
3. Each move changes the sum by zero or one, so every integer between the two extremes occurs. The cases p=0,n are singletons.
4. The average over uniformly chosen p-subsets is (p/n)∑a_i=prt/n, using column regularity.
5. The integer interval therefore contains both floor(prt/n) and ceil(prt/n). □

Complementation preserves the hypothesis: a'_i=r−a_i. Its ordered support is the reverse reflection of the old support, so its consecutive gaps are identical.

## The five parity cases

In the following table, T must be no-gap at the displayed size r. The target h is guaranteed by the interval lemma.

| Condition | Row | p | r | Target h | Reason |
|---|---|---|---|---|---|
| n even, 4 divides nt | P | n/2 | n/2 | nt/4 | exact mean |
| n≡2 mod 4, t odd | R | n/2 | n/2−1 | t(n−2)/4 | exact mean |
| n odd, t odd | Q | (n+1)/2 | (n−1)/2 | (nt−η)/4 | floor if nt≡1, ceil if nt≡3 mod 4; η=1 or −1 respectively |
| n odd, t≡2 mod 4 | S | (n−1)/2 | (n−1)/2 | (t(n−2)+2)/4 | ceil of mean |
| n odd, 4 divides t | T | (n+1)/2 | (n−1)/2 | nt/4 | ceil of mean (also exact if t=0) |

For Q and T the mean is nt/4−t/(4n); for S it is t(n−2)/4+t/(4n). The bounds 0≤t≤n justify all floor/ceiling claims, including t=0,n. Substitution gives respectively (u,v,g)=(0,0,0),(0,−2,0),(1,−1,η),(−1,−1,−2),(1,−1,0).

The outer completions are those of Lemma 3.5. For base 21, P,Q,S,T use (x,y)=(0,1),(0,−η),(0,1),(0,1), respectively. Row R needs the reflected construction on Gᵀ. Consequently, a hypothesis only about the C-side of one particular connector does not by itself prove base 21 in case R. A hypothesis for every regular bipartite graph automatically also applies to Gᵀ.

The omitted base 11 entries in R,T are exactly Families I,II. In every other case, add opposite-label pairs in the outer parts to obtain all positive m,k. Thus no-gap existence for the relevant sizes on both orientations proves the full two-family classification. It is a sufficient reduction; no claim of necessity for cordiality is made.

## Complete theorem for circulant connectors

Let B=C=ℤ_n and join b_i to c_{i+d} for d in any fixed difference set D⊆ℤ_n. Then, for all positive m,k, Ala(m,G,k) is non-cordial exactly in the two families already proved in Propositions 3.6 and 3.7.

**Proof.** For any required r choose T={0,…,r−1}. The count a_i is |(i+D)∩T|=|D∩(T−i)|. Consecutive cyclic intervals T−i and T−i−1 lose one point and gain one, so |a_{i+1}−a_i|≤1, including the wraparound. A cyclic walk of integers with unit-or-zero steps visits every integer between its minimum and maximum. Hence the sorted row counts have no gap. The transpose is circulant with difference set −D, so the same reasoning supplies the reflected R case. Apply the five-case table and add outer opposite-label pairs. The two obstruction proofs apply to these graphs as well, completing necessity and sufficiency. n=1 is immediate or follows from the same formulas; a negative subset size is never requested. □

More generally, any connector for which the required sets admit a connected ordering of row counts with successive differences at most one satisfies the same sufficient reduction, provided the reflected R case is also available. This is a conditional statement, not an assertion that all connectors possess such an ordering.

The quartic no-gap proof and the new universal degree n−4 theorem are given in proof_quartic_no_gap_fa.md. Their finite-case table was independently checked by two enumerations. No claim of a universal no-gap theorem for arbitrary degree is made.
