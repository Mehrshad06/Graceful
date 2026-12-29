# Ala graph manuscript, version 3

The English PDF has 18 pages. The full Persian PDF has 20 pages.

The English manuscript retains elsarticle. The Persian manuscript retains the existing article/xepersian layout, with corrected numbering for the new subsubsection. Both keep all three authors and first-page email addresses. Mehrshad Hosseini is the corresponding author as requested.

The complete quartic classification is Theorem 3.14b. The main classification is still Theorem 3.15. General degree n-4 remains open in this manuscript. Conjecture 4.1 now concerns n>=9 and 5<=t<=n-4.

## Compile

Keep figures/ next to the two sources. Use the desktop LaTeX compiler, XeLaTeX, or Tectonic. For the command-line builds, first create build_en/ and build_fa/.

~~~
tectonic -X compile Ala_Graph_revised_en.tex --outdir build_en --keep-logs
tectonic -X compile Ala_Graph_revised_fa.tex --outdir build_fa --keep-logs
~~~

XeLaTeX should be run twice. The Persian fonts are DejaVu Sans and Times New Roman.

## Verification

Run the following from this directory. The graph generators and isomorphism tests require NetworkX. Rendering and PDF checks require pypdf, Pillow and pdftoppm.

~~~
py -X utf8 verification/verify_t4_recheck.py
py -X utf8 verification/independent_review.py
py -X utf8 verification/first_open_n9_t5.py
~~~

The existing exhaustive-table check is verification/verify_existing.py. It reads the repository dataset at Cordial/2-cordial/review_2026-12-14/results/exhaustive_cases.csv. The current rerun passed all 76,992 cases.

review/proof_review_fa.md documents the mathematical review. review/quality_results.json records final page counts, emails, hashes and check outcomes. review/quality_check.py additionally compares the sources and figures with revised_paper_final, so that comparison needs the local baseline folder. review/provenance/ contains historical snapshots, not scripts needed for the current build.

Final PDFs are intentional versioned deliverables. Temporary builds, logs, page images, caches and editing history are ignored by Git. Computation is on CPU because these small branching graph workloads do not benefit from GPU execution in the provided implementations.
