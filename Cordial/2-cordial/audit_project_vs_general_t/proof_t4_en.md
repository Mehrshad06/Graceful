# Complete construction for degree four

This result is an addition from the present audit. It does not depend on the neighborhood-profile assumptions in the project PDF.

**Theorem.** Let G be any fixed simple 4-regular bipartite graph with parts B,C of size n. For all positive m,k, Ala(m,G,k) is non-cordial exactly when n,m,k are odd.

All counts below use Δ=E₁−E₀. A binary labeling on two added outer vertices, one zero and one one, preserves both signed differences. It is therefore enough to treat outer bases 22,12,21,11. Reflection handles 21. When n is odd, base 11 is excluded by the odd-degree obstruction. When n is even it needs a construction.

## 1. An actual-subset construction

Let h,d,e be nonnegative integers. Assume

- d is either 0 or 1,
- 0≤e≤min(4,h),
- h−e≤n−4,
- n−4h≥h+d if e=0,
- n−4h≥h+d−1 if e>0.

There are S⊆B, T⊆C with |S|=h, |T|=h+d and e_G(S,T)=e.

For e=0, choose any h vertices S. At most 4h columns are adjacent to S, so at least h+d nonneighbors remain. Choose T there.

For e>0, fix a column c. Choose e of its four neighbors and h−e of its n−4 nonneighbors as S. The bounds make this possible. Choose h+d−1 further columns outside N(S), and let T consist of these columns together with c. Then only c contributes edges from S into T, and its contribution is exactly e.

This is a construction on G itself. No edge is modified.

Label B∖S by one, S by zero, T by one, and C∖T by zero. The actual middle cut is

E₁(G)=4n−4(|S|+|T|)+2e=4n−8h−4d+2e.

The correction term counts the S–T edges twice because both endpoints were flipped. Consequently

Δ_G=4n−16h−8d+4e.

## 2. Base 22

Label A=B=1 and C=D=0. There are n+2 vertices of each label. The connector contributes 4n one-edges, and the two outer blocks contribute 4n zero-edges. Thus the labeling is cordial for every n≥4.

## 3. Base 12, except n=8

Take A=1 and D=00. Use the actual subsets of part 1.

The vertex difference is 2d−1. Direct counting of AB, G, CD gives

Δ=n−10h−4d+4e.

Write n=10q+r. Choose the following parameters.

| r | h | d | e | Δ |
|---|---|---|---|---|
| 0 | q | 0 | 0 | 0 |
| 1 | q | 0 | 0 | 1 |
| 2 | q+1 | 0 | 2 | 0 |
| 3 | q | 1 | 0 | −1 |
| 4 | q | 1 | 0 | 0 |
| 5 | q | 1 | 0 | 1 |
| 6 | q+1 | 0 | 1 | 0 |
| 7 | q+1 | 0 | 1 | 1 |
| 8 | q+2 | 0 | 3 | 0 |
| 9 | q+1 | 0 | 0 | −1 |

These choices satisfy the subset-construction bounds for every n≥4 other than n=8.

Here are the bounds explicitly. In the e=0 rows the slack n−5h−d is respectively 5q,5q+1,5q+2,5q+3,5q+4,5q+4 for residues 0,1,3,4,5,9. In the e>0 rows the slack n−5h−d+1 is respectively 5q−2,5q+2,5q+3,5q−1 for residues 2,6,7,8. The residue-2 row has q≥1, and residue 8 has q≥1 after excluding n=8. Also h≥e in these rows. The remaining bound h−e≤n−4 follows in residue order from

9q≥4, 9q≥3, 9q≥1, 9q≥1, 9q≥0,
9q≥−1, 9q≥−2, 9q≥−3, 9q≥−5, 9q≥−4,

using the smallest allowed n in each row. Thus all required sets exist for arbitrarily large n, independently of the tests.

Both balances now have absolute value at most one.

## 4. Base 12 at n=8

If a connected component is not complete bipartite, it has an induced path on four vertices. To see this, choose a pair of opposite-part vertices in the component that are not adjacent and take a shortest path between them. The first four vertices give the path, and the missing fourth edge is forced by shortestness.

Thus there are two rows S and two columns T whose 2×2 submatrix has exactly three edges. Set h=2,d=0,e=3 and use the labeling counted in part 3. The signed differences are −1 on vertices and 8−20+12=0 on edges.

If no component has such an induced path, every component is complete bipartite. Four-regularity forces each component to be K₄,₄, so n=8 forces precisely two such components. Put two ones in each part of each component, take A=1 and D=01. Then u=v=Δ_G=0 and the outer blocks add zero imbalance. The vertex difference is one.

This covers every fixed connector at n=8.

## 5. Base 11 for even n, except n=8

Take A=1 and D=0, and let d=0. The middle labels from part 1 now give vertex difference zero and edge difference

Δ=2n−12h+4e.

Put h=⌈n/6⌉ and e=3h−n/2. Then e is an integer in {0,1,2} and Δ=0.

For n=6q, (h,e)=(q,0) and n≥5h. For n=6q+2, (h,e)=(q+1,2). Except at n=8, the relevant even orders have q≥2, so h≥e and n−4h=2q−2≥h−1. For n=6q+4, (h,e)=(q+1,1) and n−4h=2q≥h−1, including n=4. In all three rows h−e≤n−4. Therefore part 1 applies.

## 6. Base 11 at n=8

Take any two rows with neighborhoods U,V of size four. If U∩V is nonempty, its size equals the size of C∖(U∪V). Choose one column in each of these sets. The resulting 2×2 submatrix has two edges. If U∩V is empty, choose any two columns of U, which again gives two edges.

Use these rows as S and these columns as T, with h=2,d=0,e=2. The formula from part 5 gives Δ=16−24+8=0, and the vertices are exactly balanced.

## 7. The excluded family and all outer sizes

When n,m,k are odd, every degree of Ala(m,G,k) is odd. Its order plus size is congruent to two modulo four, so the odd-degree obstruction proves non-cordiality. For completeness, a cordial labeling would have N/2 ones and q/2 one-edges. Summing odd degrees over the one-labeled vertices gives q/2≡N/2 (mod 2), contrary to N+q≡2 (mod 4).

All other bases were constructed above. Add pairs of opposite labels to A and D to obtain every positive m,k with the corresponding parities. The reflection of a labeling on Gᵀ gives base 21 on G. The theorem follows.

## Verification

The independent script verify_t4.py recounts actual vertices and edges. It tests every labeled degree-four connector for n=4,5, switched examples through n=300, deliberately disconnected examples, and the parameter bounds through n=100000. The run recorded 724 graphs, 4232 directly counted witnesses and zero discrepancies. These tests complement the universal proof above.
