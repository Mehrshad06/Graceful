# Gallian survey: reusable local summary

Source: `../ds6v27-2024.pdf` in the user's original `All graph labels` folder. Edition 27, 2024-11-15, 712 actual PDF pages. Original source is preserved.

Start with `context_brief_fa.md` for low-token context. `survey_summary_20261211.pdf` and its editable Markdown/HTML give the broader Persian guide. `section_index.json` maps actual one-based PDF page numbers, rather than the stale table-of-contents offsets.

`survey_pages.jsonl.gz` caches extracted text for every page, one JSON object per line, keys `pdf_page`, `text`. Source SHA-256 and extraction metadata are in `survey_metadata.json`.

```
python search_survey.py --pages 100 101 514
python search_survey.py --query Hovey --limit 5
```

The cache supports exact targeted rereading. The overview is structural and the project-related portions were read in detail; it is not an independent validation of every result in the 712-page survey. Definitions must be checked before transferring results: additive Z3 cordiality, absolute-difference k-equitability and injective difference cordiality are different notions.
