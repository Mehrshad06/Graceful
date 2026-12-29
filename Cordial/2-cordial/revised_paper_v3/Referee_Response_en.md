# Response to the editor’s evaluation of PONE-D-26-55505

Dear Editor,

Thank you for identifying the gap in the realization of prescribed neighbor counts. We agree that the previous proof did not establish the unrestricted classification. We have withdrawn that assertion as a theorem. Theorem 3.15 now gives a classification for nine degree regimes. Conjecture 4.1 isolates the remaining degrees. All section and result numbers below refer to the revised manuscript unless described as original.

## 1. Mathematical motivation and relevance

Sections 1.1 and 1.2 formulate a constrained cut problem. Among vertex partitions whose sizes differ by at most one, can one realize a cut of size floor or ceiling of half the number of edges? In the complete outer blocks this depends only on the part counts. On the fixed middle graph even those counts together with regularity can leave different possible cuts. Section 3.5 illustrates how attaching complete blocks can make a non-cordial six-cycle part of a cordial graph. Examples 3.16 and 3.17 identify the resulting graphs with complete bipartite graphs minus a perfect matching or a single edge. Section 1.1 now consists of three focused paragraphs about the balanced cut problem. The four extended modeling interpretations and their unused sources were removed.

## 2. Originality, depth and examples

Section 2 treats the order, size, degrees and Eulerian characterization as preliminaries. Proposition 3.6 applies Cahit’s criterion. Proposition 3.7 applies the odd-degree obstruction of Seoud and Abdel Maqsoud, recorded in Gallian’s survey, edition 29, p. 95, entry [3367] in that survey. Both classical criteria are proved for clarity in Section 2.2.

Theorem 3.3 gives an exact recurrence and recovers a labeling by tracing selected states. Its row argument also applies to irregular bipartite connectors, with exponential enumeration on one side. Lemmas 3.4 and 3.5 reduce the outer sizes and specify signed completions. Theorems 3.8, 3.9, 3.14, Corollary 3.9a and Theorems 3.14a and 3.14b supply the required attainable states for the nine regimes. The cubic argument in Lemmas 3.10–3.13 handles repeated neighborhoods and disconnected connectors. Theorem 3.14b constructs actual small subsets using one column and columns outside their neighborhood union. Its capacities are proved for every residue class. The exceptional order n=8 uses an induced four-vertex path or two complete components. No prescribed row profile is assumed attainable.

The two original examples (now 3.16 and 3.17) include explicit witnesses and independent counts. Example 3.18 gives a structural obstruction to the original two-profile method using Fano incidence.

## 3. Realizability and the former Theorem 3.3

We accept the counterexample in Case I.1.1. At n=t=5 the prescription required three vertices in a class of size two. In Example 3.17, base (2,2), the four label words 10, 11100, 11000, 10 give vertex counts (7,7) and edge counts (22,23). The construction failure does not imply non-cordiality.

Lemma 3.1 now counts the actual cut. Remark 3.2 retains the local terminology and explains why regularity cannot enforce independent choices. Theorem 3.3 fixes one set T, computes the actual row weights and enumerates attainable pairs of cardinality and sum on the other side. The reverse implication reconstructs both outer classes and the actual middle subsets. No connector edge changes. Section 3.7 separates the two universal obstructions from the restricted converse.

## 4. Mathematical inconsistencies and rigor

- **Case I.2.B.** For n=4s+2, Section 3.4 uses s full groups and two residual matching pairs. Lemma 3.13 selects 2s=n/2−1 vertices on the first side and 2s+1 on the other. Theorem 3.14 specifies the orientation for the mixed base.
- **Case II.B.2.2.** Remark 3.2 gives Δ_G=2E₁(G)−nt, which is even for even t. Lemma 3.5 tests the signed total, allowing a unit discrepancy when the full edge count is odd. The unsupported general positive case is covered only by Conjecture 4.1 outside the proved degrees.
- **Case II.B.2.4.** Section 3.3 gives an explicit vertex-balanced example with Δ_K=6. Proposition 3.7 instead uses N+q=(n+1)(m+k)+2n+nt and the all-odd-degree condition, including t=0.
- **Signs and repetition.** We use Δ=E₁−E₀ in all three blocks. Shared counting steps appear in Lemmas 3.1 and 3.5. The supplied source and reference PDF contained a single numbered conclusion. The revision retains one conclusion in Section 4.

## Complementary degree and scope of verification

Remark 3.14c records that a quartic connector has middle imbalance divisible by four. Thus a target imbalance of two is impossible. The zero-imbalance balanced target was found on all 179 tested quartic connectors and gives 537 recounted complementary base witnesses. A universal existence proof for that target is still missing, so degree n-4 remains outside Theorem 3.15.

## Scope of verification and recommendation

Section 3.9 gives the exact bounds and outcomes for 76,992 instances on 4,482 labeled matrices. The exhaustive n<=5 checks lie in the proved range. Corollary 3.9a and Theorem 3.14a extend the classification to the complementary degrees n-2 and n-3, Theorem 3.14b adds degree four, so all degrees through n=8 are now classified. Separate exact-isomorphism enumeration tests 39 complement representatives, and 288 larger complement samples pass. At n=8,t=4, Theorem 3.3 finds witnesses on 52 pairwise non-isomorphic connectors in all three bases, giving 156 cordial sampled instances. Those n=8,t=4 samples now check the proved degree-four theorem. Fresh evidence for Conjecture 4.1 consists of 52 pairwise non-isomorphic n=9,t=5 connectors and 156 positive base instances. The remaining range is n>=9 and 5<=t<=n-4. The requested reconsideration of the objectives is reflected in the abstract, Theorem 3.15, the status table and Conjecture 4.1. No assertion of sufficiency for all intermediate degrees is used in the proofs.

Respectfully,

Kiana Kermanshahian, Mehrshad Hosseini and Mehdi Alaeiyan
