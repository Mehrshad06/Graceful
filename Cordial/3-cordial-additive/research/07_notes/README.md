# 3cordial_j — پژوهش ۳-کوردیال جمعی (`(f(u) + f(v)) mod 3`) برای اعلاگراف

این پوشه شاخهٔ **جمعی** برچسب‌گذاری ۳-کوردیال را به‌طور کامل و مستقل از مدل تفاضلی دنبال می‌کند. گزارش جامع فارسی این پژوهش در [`PROOF_general_fa.pdf`](../06_reports/PROOF_general_fa.pdf) آماده شده است.

## مستندات و اثبات‌های اصلی

- **[`RESEARCH_next_fa.md`](RESEARCH_next_fa.md)** و **[`../README.md`](../../../../Book/archive/3cordial/mehrshad/README.md)**: آخرین وضعیت، نتایج اثبات‌شده، لم باز $L$ و مسیر ادامه.
- [`PROOF_general_fa.md`](../01_proofs/PROOF_general_fa.md): بالابری بی‌قید لایه‌های بیرونی ($m+3, k+3$)، هسته‌های دوری با $3\mid n$ و پوشش ۳۹۱ هسته تا $n\le 8$.
- [`PROOF_t1_fa.md`](../01_proofs/PROOF_t1_fa.md) و [`PROOF_t2_dense_fa.md`](../01_proofs/PROOF_t2_dense_fa.md): اثبات‌های سازنده برای هر هسته با $t \in \{1, 2, n-2, n-1, n\}$ و هر $m,k$ مثبت.
- [`PROOF_middle_progress_fa.md`](../01_proofs/PROOF_middle_progress_fa.md): قضیهٔ هستهٔ متعادل $S(G)$ و متمم آن، ترکیب مؤلفه‌ها، چسباندن همبند (نمونهٔ $n=137, t=3$)، معیار محلی و طبقه‌بندی کامل تا $n\le 9$ و درجهٔ ۳ و ۷ در $n=10$.
- [`PROOF_core_reduction_fa.md`](../01_proofs/PROOF_core_reduction_fa.md): قضیهٔ باقیماندهٔ متمرکز و فروکاست تمام درجات به لم $L$ روی خود هسته.
- [`PROOF_fixed_B_obstruction_fa.md`](../01_proofs/PROOF_fixed_B_obstruction_fa.md): مثال نقض $n=9, t=3$ برای رد ادعای نادرست «هر $B$ متعادل ثابت قابل تکمیل است».
- جدول‌های ۲۷ سطری و گواهی‌های تکمیل: `balanced_core_completion_table.md`، `balanced_core_complement_table.md`، `core_package_completion_tables.md`، `families_tables.md`، `residue_table.md`.

## کدهای C++ و گواهی‌ها

- `build.ps1`: کامپایل برنامه‌ها با `C++17 -O3 -static`.
- `enumerate_cores.cpp`, `enumerate_refined.cpp`, `reference_core.hpp`: شمارش کامل هسته‌های منتظم در `graphs/` و `graphs_refined/` (شامل ۷۵۲۵ کلاس $n=9$ و ۱۱۶۵ کلاس $n=10, t=3$).
- `sum_general.cpp`, `sum_balanced_core.hpp`, `sum_core_package.hpp`, `certify_balanced_core.cpp`, `certify_core_packages.cpp`: جست‌وجو و ساخت گواهی‌های پایه و تکمیل برای $m,k$ نامحدود.
- `validate_core_composition.cpp`, `generate_neighbor_balanced.cpp`, `discover_*.cpp`, `probe_*.cpp`: ساخت‌های تحلیلی و اکتشافی.
- `verify_sum_certificates.cpp`, `verify_strong_cores.cpp`, `verify_core_packages.cpp`: راستی‌آزمایان مستقل روی ماتریس‌ها و فایل‌های گواهی (`*.tsv`, `*.txt`).

## زیرپوشه‌ها

- **[`continuation_20261115/`](continuation_20261115)**: ادامهٔ ۲۰۲۵/۱۱/۱۵ شامل قضیهٔ جایگزینی منتظم و پوشش‌های چندورقه‌ای (`PROOF_regular_fibers_fa.md`)، جست‌وجوی باقیماندهٔ متمرکز تا $n\le 120$ (`search_core.cpp`) و ۳۵۲۹ کلاس $n=9, t=4$ (راهنما در `continuation_20261115/README_fa.md`).
- **[`pdf_source/`](../06_reports/pdf_source)**: منابع تکمیلی گزارش (`01_graph.md`, `02_definitions.md`, `03_matching.md`, `08_endmatter.md`, `report_complete.md`)، اسکریپت ساخت (`build_report.mjs`, `qa_report.py`) و برگه‌های QA در `qa/`.
- `graphs/` و `graphs_refined/`: فهرست ماتریس‌های همسایگی هسته‌های $t$-منتظم ($n\le 8$ و $n=9,10$).
