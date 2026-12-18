# Cordiality of Ala(2,G,2) for every simple cubic bipartite core

## Theorem and relation to the manuscript

Let G=(B,C;E) be any finite simple 3-regular bipartite graph, with |B|=|C|=n. Connectivity is not assumed. Form H=Ala(2,G,2) by adding disjoint two-vertex sets A,D, joining A completely to B and C completely to D, and adding no other edges. Then H admits a cordial labeling.

The proof keeps the vertex-class counts of Cases I.1.1, I.2.A.1 and I.2.B.1 of `Ala_Graph_elsarticle_clean.pdf`, specialized to m=k=2 and t=3. It replaces the unproved prescription of neighbor profiles by an explicit selection lemma for actual vertices of the fixed core. No core edge is modified, and no theorem about the cordiality of arbitrary cubic graphs is needed.

We use Delta=E_1-E_0 throughout. The graph H has 2n+4 vertices and 7n edges.

## Lemma 1: a genuine choice of the one-labeled vertices in C

If n>=4, there is a subset C_1 of C of size floor(n/2) and vertices u,v in B such that |N(u) intersect C_1|=1 and |N(v) intersect C_1|=2.

Proof. Two B vertices have different neighborhoods. Otherwise every B vertex would have the same three neighbors, and the remaining n-3 C vertices would have degree zero, contrary to regularity. Choose u,v with distinct neighborhoods U,V. Since both sets have size three, j=|U intersect V| is 0,1 or 2.

- If j=0, include one element of U and two of V in C_1. Include no other element of U union V, and fill C_1 with vertices outside that union. Here n>=6, and the required number floor(n/2)-3 lies between zero and n-6.
- If j=1, include the common neighbor and one vertex of V minus U. Exclude all other vertices of U union V. Fill outside that union. Here n>=5 and the number floor(n/2)-2 lies between zero and n-5.
- If j=2, include one common neighbor and the unique vertex of V minus U. Exclude the other two vertices of U union V. The number floor(n/2)-2 lies between zero and n-4.

In each case the chosen counts at u,v are exactly 1 and 2, respectively. All filling steps use existing vertices, and the displayed inequalities prove feasibility. QED.

## Lemma 2: zero-sum blocks

(a) Every finite multiset of numbers in {-3,-1,1,3} with sum zero can be partitioned into zero-sum blocks of these four forms:

```text
(-1,1)              (-3,3)
(3,-1,-1,-1)        (-3,1,1,1).
```

(b) If the multiset has sum -3 instead, the same partition is possible except for a residue equal to (-3) or (-1,-1,-1).

Proof. Remove opposite pairs while they exist. At that point each magnitude has at most one sign. If both positive and negative entries remain, their supports are either {3,-1} or {1,-3}; the other possibilities would contain an opposite pair. Remove the corresponding four-entry zero-sum blocks. In the zero-total case nothing remains. In the total -3 case the remaining negative entries must be one -3 or three -1's. This also covers a residue with no positive entries from the start. QED.

All blocks are blocks of indices of the actual vertices; equal numerical values do not identify distinct vertices.

## Lemma 3: selecting a prescribed even number of entries from zero blocks

Suppose a collection of zero-sum blocks has p blocks of size two and q blocks of size four. If p>=1, the union of some whole blocks can have any prescribed even size L between 0 and 2p+4q, while its sum remains zero.

Proof. Put u=L/2, choose q'=min(q,floor(u/2)) four-blocks and p'=u-2q' two-blocks. If q'=floor(u/2), then p' is zero or one and hence at most p. Otherwise q'=q and p'<=p follows from L<=2p+4q. In either case 2p'+4q'=L. If p=0, precisely the multiples of four in the allowed range can be obtained. QED.

## Lemma 4: the integer-selection lemma that supplies B_1

Let w_1,...,w_n belong to {-3,-1,1,3}, with at least one -1 and one +1. Suppose their total is zero when n is even and -3 when n is odd. There is a subset S of indices with the following size and sum:

| n | |S| | sum of w_i over S |
|---|---:|---:|
| 4s | 2s | 0 |
| 4s+1 | 2s+1 | -1 |
| 4s+2 | 2s | 0 |
| 4s+3 | 2s+2 | -2 |

Only n>=4 is needed below; in particular, the row 4s+1 starts at n=5.

Proof. Reserve an actual opposite pair P=(-1,+1).

If n is even, apply Lemma 2(a) to the remaining entries and retain P as a two-block. Lemma 3 permits selection of any even number of entries. In particular choose 2s entries for either n=4s or n=4s+2. The selected sum is zero.

Now suppose n is odd. Apply Lemma 2(b) to the entries outside P, obtaining zero blocks and a residue R.

First suppose R consists of three -1's. For n=4s+1 take one residue entry and 2s entries from the zero blocks, including P among the available blocks. For n=4s+3 take two residue entries and 2s entries from the zero blocks. The zero-block collection has size n-3 and contains P, so Lemma 3 proves both selections exist. They give exactly the sizes and sums in the table.

It remains to consider R=(-3). Combine R and P into T=(-3,-1,+1), leaving zero blocks Z of total size n-3.

For n=4s+1, the size of Z is 4s-2, so Z must contain a two-block. Choose the -1 in T and 2s entries of sum zero from Z. This gives size 2s+1 and sum -1.

For n=4s+3, start by choosing -3 and +1 in T, whose sum is -2. We need 2s zero-sum entries from Z, which has size 4s. If Z has a two-block, use Lemma 3. If all blocks of Z have size four and s is even, choose s/2 of them.

The only remaining case is that Z consists of s four-blocks and s is odd. Borrow one such block Q and choose four entries of sum -2 from T union Q:

| Q | A valid four-entry selection from T union Q |
|---|---|
| (3,-1,-1,-1) | (+1,-1,-1,-1) |
| (-3,+1,+1,+1) | (-3,-1,+1,+1) |

There are now s-1 four-blocks left, an even number. Take exactly (s-1)/2 of them. Their total size is 2s-2 and their sum is zero. Together with the four selected entries, they give size 2s+2 and sum -2. This completes every case. QED.

## Proof of the theorem

The case n=3 is immediate: G=K_{3,3}. Label A=D=(1,0), B=(1,1,0), C=(1,0,0). There are five vertices of each label, ten zero-edges and eleven one-edges.

Let n>=4. Choose C_1 using Lemma 1, and label its vertices 1 and C minus C_1 vertices 0. For every b_i in B define

\[
r_i=|N_G(b_i)\cap C_1|,\qquad w_i=2r_i-3.
\]

The weights belong to {-3,-1,1,3}; Lemma 1 provides a weight -1 and a weight +1. Counting the edges incident with C_1 from the two parts gives

\[
\sum_i r_i=3|C_1|,\qquad
\sum_i w_i=6\lfloor n/2\rfloor-3n
=\begin{cases}0&n\text{ even},\\-3&n\text{ odd}.\end{cases}
\]

Choose B_1 using Lemma 4 and label exactly those B vertices 1.

If b_i has label 0, its contribution to Delta_G is r_i-(3-r_i)=w_i. If b_i has label 1, its contribution is (3-r_i)-r_i=-w_i. Each core edge is counted exactly once from B. Therefore

\[
\Delta_G=\sum_{i=1}^{n}w_i-2\sum_{b_i\in B_1}w_i.
\]

The construction and the resulting imbalances are:

| n | one-labeled B vertices | one-labeled C vertices | A | D | Delta_G |
|---|---:|---:|---|---|---:|
| 4s | 2s | 2s | (1,0) | (1,0) | 0 |
| 4s+1 | 2s+1 | 2s | (1,0) | (1,0) | -1 |
| 4s+2 | 2s | 2s+1 | (1,0) | (1,1) | 0 |
| 4s+3 | 2s+2 | 2s+1 | (1,0) | (1,0) | +1 |

In every row the number of one-labeled vertices is n+2, exactly half the order of H. Thus the vertex condition holds with equality.

In AB, A has one vertex of each label, so this block has n edges of each label. If n is odd or divisible by four, D also has one vertex of each label and CD has n edges of each label. If n=4s+2, D has two one-labeled vertices but C is split evenly, so CD again has n edges of each label. Consequently Delta_AB=Delta_CD=0 in every case, and Delta_H=Delta_G belongs to {0,-1,+1}.

Both cordial conditions are proved for every fixed simple cubic bipartite G, including disconnected cores. QED.

## Exact repair to the manuscript's method

The class counts and the decomposition Delta_H=Delta_K+Delta_G are retained. The change is the missing existence argument: C_1 is explicitly realizable, and B_1 is selected from actual neighbor counts. The weights cover all four possible neighbor counts, not only one and two. It is not assumed that each B vertex can independently be given a desired profile.

For example, the Fano incidence core has seven C vertices and seven degree-three B neighborhoods, with every pair of C vertices lying in exactly one neighborhood. If all seven neighborhoods were nonmonochromatic under a C-labeling, each would contain two cross-color pairs, for a total of 14 cross-color pairs. But seven vertices split into two colors have at most 3*4=12 cross-color pairs. Thus some B neighborhood must be monochromatic for every C-labeling. Any universal proof forbidding both the zero and three neighbor-count cases would fail on this core. The theorem above includes it.

## Corollary for even outer part sizes

For the same cubic core, Ala(m,G,k) is cordial whenever m and k are positive even integers. Starting with the proved base case, add opposite-labeled twin pairs to A and D. Each added pair contributes one vertex of each label and n edges of each label, so both imbalances are preserved.

## Validation and scope

`scripts/construct_t3.py` implements the constructive proof. It counts every edge independently to verify each output witness. The accompanying result file records:

- All 42,298 admissible neighbor-count multisets with both counts one and two, for 4<=n<=100; every selection in Lemma 4 was constructed and checked.
- All 2,065 labeled simple cubic bipartite adjacency matrices for 3<=n<=5.
- 26 distinct cubic adjacency matrices read as input from the older saved data, with newly generated witnesses.
- 300 deterministic degree-preserving switch samples, including n=100 and n=200. They are neither uniform samples nor exhaustive enumeration.
- Explicit connected and disconnected illustrations, including the Fano incidence core.

These are checks of the implementation, not substitutes for the quantified proofs above. No claim for general t>=4 is made here.
