# Sources consulted during the general-proof work

Date: 2026-12-12. The constructive proof in this phase is self-contained; no unproved global cordiality claim is used.

- Mark Hovey, *A-cordial graphs*, Discrete Mathematics 93 (1991), 183–194. Publisher abstract and bibliographic information: https://www.sciencedirect.com/science/article/pii/0012365X9190254Y ; DOI 10.1016/0012-365X(91)90254-Y.
- Gallian, *A Dynamic Survey of Graph Labeling*, edition 27, 2024, actual PDF page 100: additive-group definition and the connected-graph conjecture. Local cache and hash are in the separate survey summary folder.
- University of Illinois REGS page: https://www.dwest.web.illinois.edu/regs/3cordial.html . Distinguishes the all-connected conjecture from established special cases; its alternate edge convention differs by a global edge-color permutation.
- Alaeiyan, *Characteristics and eigenvalues of the newly defined Ala graph*, Physica Scripta100(2025)055201, DOI10.1088/1402-4896/adc3d2; abstract confirms arbitrary regular bipartite core. The original problem is not restricted to circulants.
- A 2017 introductory list in https://www.ripublication.com/gjpam17/gjpamv13n10_01.pdf states that all connected graphs are 3-cordial. That introductory sentence supplies no general proof and conflicts with the conjecture status in the later survey. It is not used as a theorem here.

Proof routes checked before finding the cycle/root construction:

1. A proper three-edge-coloring into perfect matchings does not automatically arise from additive vertex labels. It would force each C-neighborhood to have three different B-colors, a much stronger condition.
2. Keeping every old label during an H-extension fails, even when the old core is positively labeled. If the four old endpoint colors are all zero, the change is 2e_x+2e_y+e_(x+y)−2e_0, which is never U. Thus a naive label-preserving induction is invalid.
3. Merely fixing an arbitrary balanced B, even with no monochromatic neighborhoods, is insufficient. The single-root-direction/one-zero exception is real as an abstract list. The new construction's omitted perfect matching is what excludes it.

These are limitations of proof methods, not negative Ala graphs. The final proof resolves the cubic simple bipartite case by a different construction.
