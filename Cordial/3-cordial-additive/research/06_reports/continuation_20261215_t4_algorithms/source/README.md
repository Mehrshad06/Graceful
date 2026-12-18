# Rebuild the report

Run `node build_project.mjs` with Chrome installed at its configured path. `ALA_REPORT_OUTPUT` selects the output directory. `CODEX_NODE_MODULES` selects the bundled marked/playwright dependency directory when the runtime changes. All report inputs are published absolute research paths; no original working-directory input is required. The generated HTML embeds its font assets and logo. The PDF uses the same HTML. Historical workspace helper scripts are under research/07_notes/continuation_20261215_t4_algorithms/authoring_history.
