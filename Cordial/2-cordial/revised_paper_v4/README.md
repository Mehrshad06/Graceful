# Ala graph manuscript — version 4

This is a surgical integration of the complete v3 manuscript. The English PDF is 20 pages; the full Persian PDF is 21 pages; the advisor summary is one page. Both manuscript sources now declare `elsarticle`. The Persian source uses `xepersian` and an explicit RTL title/email adapter because its article title hook conflicts with the Elsevier frontmatter implementation. All three authors, first-page emails and both original TikZ files are preserved.

Main changes:

- Continuous automatic numbering and cross-references for all result types.
- No-gap subset-sum interval and complement invariance, Lemmas 3.11–3.12.
- All-degree circulant classification, Theorem 3.13.
- Full cubic and complementary-cubic proofs retained.
- Short analytic quartic target, Theorem 3.22, and degrees 4/n−4, Corollary 3.23.
- Classification Theorem 3.24 covers all n≤9.
- Symmetric-design barrier, Remark 4.1; remaining conjecture is 4.2, n≥10 and 5≤t≤n−5.
- Fresh full-edge recounts distinguish 10,348 positive witnesses from 612 proved parity exclusions on the 2,740 recorded inputs.

Deliverables include the two TeX/PDF pairs, bilingual referee responses, Persian change log, advisor TeX/PDF, final QC report, and verification certificates. The seven-reference bibliography is preserved. No guarantee of acceptance or journal quartile is implied by these checks.

## Compile

Use the built-in desktop compiler or XeLaTeX twice. Tectonic, which uses XeTeX, also compiles all three sources:

```
tectonic -X compile Ala_Graph_revised_en.tex --outdir build_en --keep-logs --keep-intermediates
tectonic -X compile Ala_Graph_revised_fa.tex --outdir build_fa --keep-logs --keep-intermediates
tectonic -X compile Summary_for_Advisor_v4_fa.tex --outdir build_advisor --keep-logs --keep-intermediates
```

Create the build directories first and copy the resulting PDFs to this directory. Keep `figures/` beside the sources. Persian fonts are DejaVu Sans and Times New Roman. Final PDFs are intentional versioned deliverables; build files, images and logs are ignored.

## Verify and reproduce

```
py -X utf8 verification/verify_final.py
py -X utf8 verification/verify_existing.py
py -X utf8 review/quality_check.py
```

The first script reads the recorded research matrices and certificates from sibling `general_t_attack`, `variance_general_t`, and `revised_paper_v3` folders. The second reads the recorded exhaustive CSV. The numerical programs use the Python standard library. Quality checks require pypdf, Pillow and pdftoppm. The full repository contains the dependencies; a source-only submission needs just the two manuscript sources and `figures/` to compile.

`review/build_v4.py` reproduces the surgical edits from the untouched v3 sources using the bilingual fragments in `review/`. `review/result_mapping.json` maps stable historical identifiers to current printed numbers. `review/quality_results.json` records objective checks and final PDF hashes. Page images are kept locally for visual inspection, not committed. All computations use CPU; no GPU acceleration is claimed.
