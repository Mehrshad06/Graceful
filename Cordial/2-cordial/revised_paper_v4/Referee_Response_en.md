# Response to the editor’s evaluation of PONE-D-26-55505

Dear Editor,

We accept the central criticism: the original unrestricted classification was not proved. Version 4 replaces it with a restricted proved classification, a theorem covering every circulant connector, and an explicitly bounded conjecture. All numbers below refer to v4; result types share a continuous section-wise counter.

## 1. Mathematical motivation and relevance

Sections 1.1–1.2 formulate a cardinality-constrained cut problem on a fixed adjacency matrix. The outer complete blocks depend only on label counts; the middle block depends on the actual vertices. This connects the question with subset sums and balanced cuts. The extended speculative applications and their unused sources remain removed. Section 2 presents structural invariants as preliminaries, not new contributions. Examples 3.25–3.26 identify special cases as complete bipartite graphs minus a matching or an edge and give explicit independently counted labelings.

## 2. Originality, theoretical tools and depth

Theorem 3.3 gives an exact cardinality–weight recurrence on actual neighborhoods and recovers a labeling; its identity extends to irregular connectors. Lemmas 3.4–3.5 separate the outer parity cases. Section 3.6 adds the no-gap interval lemma (3.11), its invariance under bipartite complementation, the five exact targets (3.12), and the all-degree circulant classification (3.13). Universal no-gap existence for arbitrary connectors is not assumed.

Section 3.7 preserves the full cubic proof, including shifted and complementary targets. Section 3.8 replaces the longer quartic construction with the variance/exchange lemma 3.20, zero-block selection lemma 3.21, half-sized target theorem 3.22 and classification corollary 3.23 for degrees 4 and n−4. The proof covers disconnected connectors and small odd orders; conditional expectation supplies a polynomial construction without a minimization oracle. Remark 4.1 gives a symmetric-design obstruction to potential minimization alone. No unverified priority claim is made.

## 3. Fundamental realizability gap

We accept the n=t=5 counterexample to original Case I.1.1: three vertices cannot be selected from a class of size two. Example 3.26 instead gives (10,11100,11000,10), with vertex counts (7,7) and edge counts (22,23). A failed prescription is not a non-cordial graph.

Lemma 3.1 counts the actual cut, Remark 3.2 explains the dependence between row profiles, and Theorem 3.3 enumerates attainable cardinality–sum pairs after fixing T. Its converse reconstructs actual middle and outer labels. No connector edge is changed and no independent choice of shared neighbors is assumed.

Theorem 3.24 proves the converse for `D_n={0,1,2,3,4,n−4,n−3,n−2,n−1,n}∩[0,n]`, classifying all n≤9. Theorem 3.13 additionally covers circulants in every degree. Conjecture 4.2 is restricted to n≥10 and 5≤t≤n−5 outside the two obstructions. Section 3.9 distinguishes proven positive, proven negative and unresolved classes.

## 4. Specific inconsistencies and rigor

- **Original I.2.B:** Section 3.4 uses integer matching groups and residual pairs for n≡2 modulo four. Lemma 3.17 uses explicit integer sizes; Theorem 3.18 specifies the mixed-base orientation. Fractional groups n/4 are absent.
- **Original II.B.2.2:** Δ=E₁−E₀ throughout and Δ_G=2E₁(G)−nt. Thus the impossible value −1 for even t is absent. Lemma 3.5 checks the full signed imbalance, allowing a unit discrepancy only where appropriate.
- **Original II.B.2.4:** Section 3.3 gives a vertex-balanced example with Δ_K=6. Proposition 3.7 uses the established odd-degree obstruction and N+q=(n+1)(m+k)+2n+nt instead of the false universal value ±2. Proposition 3.6 applies Cahit’s obstruction. Both classical criteria are proved with attribution in Section 2.2; Gallian’s edition 29, p. 95 records the Seoud–Abdel Maqsoud criterion.
- **Repetition and signs:** Counting identities and outer completions are centralized. There is one conclusion, Section 4. Automatic references replace patched numbering. All three authors and first-page emails and both figures remain present.

## Verification and limits

Section 3.11 retains the exhaustive 76,992-instance table and earlier complementary-degree checks, updating their interpretation for now-proved degrees. No-gap enumeration covers all 439,024 labeled regular matrices through n=6. The 2,740-input potential experiment evaluates 304,928,696 subsets; its 70 failing minimizers admit equal-potential one-exchange repairs, but no universal exchange theorem is inferred.

For v4, complete labels in every permitted base 22,12,11,21 were separately recovered and directly recounted: 10,348 positive witnesses and 612 instances excluded by the proved parity obstructions, with zero discrepancy. This includes 26 n=10,t=5 inputs, with 78 positive witnesses and 26 base-11 obstructions. Zero discrepancy therefore does not mean every instance is cordial. Final checks also cover the design example, circulants and the analytic quartic construction. These bounded experiments are not proofs of the conjecture or guarantees of suitability for a particular journal.

Respectfully,

Kiana Kermanshahian, Mehrshad Hosseini and Mehdi Alaeiyan
