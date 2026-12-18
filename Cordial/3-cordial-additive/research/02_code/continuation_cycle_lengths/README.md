# All even cycle lengths and internal orientations

The previous triplet-block cactus theorem is strengthened: every uniform-sign cycle may now have ANY even length >=4. The block/all-or-none singleton assumptions, cactus property, and total signed weight W divisible by 3 remain required. Different cycles can have different signs and share vertices. This does not prove every arbitrary regular core is covered.

Balanced target words have bases at lengths4,6,8. For length4 and alternating sum A=0,1,2 use 0102,0021,0012. For length8 concatenate (F4(A)+1) and (F4(0)+2). Length6 uses the preceding 001122 swap rule. Append 001122 for each extra six positions. A global color shift chooses the surplus/deficit color. Every cycle now contributes at most one signed residual item; pair opposite signs and distribute extras012. This balances all residuals globally while preserving every cycle equation.

```
python arbitrary_cycles.py input.json 1 1 output.json
python construct_extended.py input.json 2 3 output.json
python orientations.py input.json 1 1 output.json --unlimited-orientations
python make_length_examples.py
python validate_lengths.py
```

Input: zero-based `adjacency`, optional ordered `B_triples`, `C_triples`, `B_fixed`, `C_fixed`, with the preceding default partition. The unified entry first tries the theorem, then up to64 internal orientation choices (override `--orientation-budget`), then preceding methods. `--unlimited` affects the old complete finite labeling decision, not orientation enumeration. Use the separate orientations.py `--unlimited-orientations` to exhaust orientations.

Orientation search is complete for applicability of THIS sufficient criterion under all internal orders of the GIVEN triple sets. Every permutation of three points is a translation plus a reversal; translations do not affect the criterion and are handled by phases. Global reversal leaves all block slopes unchanged, so at most 2^(2N-1) choices are needed. An unsuccessful exhaustion is still UNKNOWN, not a negative Ala graph. It does not search every partition into triples or prove the criterion necessary.

`make_length_examples.py` constructs new n=11 degree4,5,6,7 cores with a C4 defect graph, all outside the prior length-divisible-by-six criterion in the supplied partition. `examples(h)` gives n=11+6h and degree4,5,n-5,n-4 for all h>=0. `cycle_family(L)` gives examples for every even L>=4. Gains within local permutations remain arbitrary. Positive nine-base certificates are saved for all four n11 inputs.

All math code uses Python's standard library. Shared parsing/completion/verifier and fallbacks are published sibling releases. With a supplied partition and orientation, construction takes O(n^2+nt) time/storage; full verification O(n(m+k+t)). Orientation enumeration is exponential and budgeted. No result claims all regular cores solved. Mixed-sign cycles, noncactus defect graphs and arbitrary partitions remain gaps.

Validation reads the preceding phase-obstruction fixture from the published 03_certificates folder (or its workspace source). Set ALA_VALIDATION_OUTPUT to a separate reproduction folder to keep generated validation JSON out of the code directory. Archived authoritative reports and certificates remain under 05_validation and 03_certificates.
