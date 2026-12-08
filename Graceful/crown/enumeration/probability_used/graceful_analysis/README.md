# graceful_analysis — خروجی‌های تحلیل آماری $P(3), P(4), P(5)$

این پوشه توسط اسکریپت [`../analyze_graceful.py`](../analyze_graceful.py) از روی فایل‌های `solutions_n3.txt`، `solutions_n4.txt` و `solutions_n5.txt` تولید شده است.

## محتویات

- [`analysis_report.txt`](analysis_report.txt): گزارش جامع متنی شامل راستی‌آزمایی مستقل جواب‌ها ($54, 138, 114$)، آمار کمینه/بیشینه/میانگین/میانهٔ برچسب هر رأس، برچسب‌های ناممکن، ساختار شکاف‌ها و زوجیت $b_i$ و $c_i$، روابط جفتی $(b_i, c_i)$ و آزمون ویژگی‌های تجربی کاندیدا.
- `n{3,4,5}_vertex_label_frequency.csv`: فراوانی رخداد هر برچسب روی هر رأس.
- `n{3,4,5}_edge_difference_frequency.csv`: توزیع تولید هر اختلاف یالی روی یال‌ها.
- `n{3,4,5}_pair_data.csv`: داده‌های رابطه‌ای برای جفت‌های $(b_i, c_i)$.
- `vertex_summary_all.csv`, `impossible_labels_summary.csv`, `candidate_properties.csv`, `universal_or_near_universal_properties.csv`: جداول تجمیعی مقایسه‌ای بین $n=3,4,5$ (مورد استفاده در مدل احتمالی `n7_probability_wavefront_FIXED.cpp`).
