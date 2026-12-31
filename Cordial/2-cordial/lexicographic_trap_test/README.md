# Lexicographic local-trap test

The original (14,6) trap is not a lexicographic trap for `(abs(h-target), Phi_R+Phi_C)`. Complete symmetric-energy constraints rule out traps at (12,6), (14,5), (14,6) and (15,6), within the tested distance one. The (16,6) case remains UNKNOWN in the recorded time limits. No lexicographic SAT witness was found. This is not a universal proof or a decisive rejection of all local-swap methods.

Read [report_fa.md](report_fa.md). It distinguishes the requested delta-h-zero constraints from true lexicographic constraints, which must also control a jump across the target preserving absolute distance.

The model uses exact integer products, exact row/column-overlap identities, symmetry reductions and direct enumeration checks. Lazy search adds only constraints violated by exact candidate checks. Solver UNKNOWN histories are retained.

Use the isolated OR-Tools environment already installed at `../no_local_trap_attack/.venv`, or install `requirements.txt` in another isolated environment. Run `lex_model.py`, `lazy_search.py`, `validate_model.py`, `check_witnesses.py`, `summarize.py` and `final_check.py` as described in the report. Graph helpers import unchanged prior research. All execution is on CPU; v4 and the prior research are untouched.
