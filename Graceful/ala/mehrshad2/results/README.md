# results — گواهی‌ها، خروجی‌های جست‌وجو و گزارش‌های اعتبارسنجی (`mehrshad2`)

این پوشه خروجی‌های تولیدشدهٔ تمام برنامه‌های پایتون و ++C در [`../`](..) را ذخیره می‌کند (بیش از ۳۰۰ فایل در فرمت‌های `.json`، `.json.gz`، `.csv`، `.log` و `.txt`):

- **نتایج حسابرسی و سرشماری اولیه:** `t2_audit.json`، `general_t2_census.json` / `.csv` و `general_t2_summary.json` (۱۰۸ FOUND، ۱۲ UNKNOWN، ۰ EXHAUSTED).
- **گواهی‌های فرمولی و کاتالوگ‌های اثبات:** `basic_proved_formulas_validation.json`، `new_full_outer_formulas.json` / validation، `connected_even_through34_validation.json`، `one_outer_through14_validation.json`، `small_outer_catalog.json`، `proved_periodic_catalog.json`، `proved_fixed_outer_catalog.json`، `R_trade_formula_certificates.json` و `n5_frontier_validation.json`.
- **گواهی‌های تکثیر، بالابری و جابه‌جایی:** `replication_validation.json`، `uniform_odd_splitting_linear_verification.json`، `uniform_split_*.json.gz` (شاهدهای کامل فشرده)، `lift_catalogues_validation.json` و `three_edge_core_trades*.json`.
- **نتایج آزمایش‌های PySR:** `pysr_research_status.json`، `pysr_exact_control_certificate.json`، `pysr_run.log`، `pysr_python_versions.json` و زیرپوشهٔ `pysr_runs/R_low_mod4_control/` (`hall_of_fame.csv`, `checkpoint.pkl`).
- **لاگ جست‌وجوهای محدود و شکست‌های قالبی:** `n5_*_synthesis.json`، `n8_*`، `remaining_frontier_outer9.json` و `free_A_initial_run_failure.txt` (شکست قالب محدود هرگز به‌عنوان غیرگریسفول‌بودن گراف تفسیر نمی‌شود).
