# eq3_analyze.py
# Reads eq3_matching_results.txt (from eq3_classify) and searches for the exact
# predicate characterizing when the matching-core Ala(m,G_match,v) is NOT
# 3-equitable. Writes eq3_analysis.txt.
import re
from collections import defaultdict

fails = set(); allc = set()
for line in open("eq3_matching_results.txt", encoding="utf-8", errors="replace"):
    mm = re.search(r'm=(\d+) n=(\d+) v=(\d+) : (\S+)', line)
    if not mm: continue
    m, n, v, verd = int(mm[1]), int(mm[2]), int(mm[3]), mm[4]
    allc.add((m, n, v))
    if verd.startswith("NOT"): fails.add((m, n, v))

OUT = open("eq3_analysis.txt", "w", encoding="utf-8")
def log(*a):
    s = " ".join(str(x) for x in a); print(s); OUT.write(s+"\n")

Rn = max(n for (_, n, _) in allc)
log(f"3-EQUITABLE classification analysis (matching core), range up to {Rn}")
log(f"total cases={len(allc)}  NOT-3-equitable={len(fails)}")
log("")

# failures grouped by n
byn = defaultdict(list)
for (m, n, v) in fails: byn[n].append((m, v))
for n in sorted(byn):
    log(f"n={n} (n%6={n%6}): {sorted(byn[n])}")
log("")

# candidate predicate tester
def score(pred, name):
    tp = fp = fn = 0
    for (m, n, v) in allc:
        p = pred(m, n, v); b = (m, n, v) in fails
        if p and b: tp += 1
        elif p and not b: fp += 1
        elif (not p) and b: fn += 1
    ok = (fp == 0 and fn == 0)
    log(f"  [{'EXACT' if ok else 'no'}] {name}: tp={tp} fp={fp} fn={fn}")
    return ok

log("Predicate hypotheses (want fp=fn=0):")
# H1: both m,v even and (m+v) mod 6 depends on n
def h1(m, n, v):
    if m % 2 or v % 2: return False
    return ((m+v) % 6) == ((2*n) % 6)   # guess
score(h1, "m,v even & (m+v)%6==(2n)%6")

# collect, among even-even failures, the (n%6 -> set of (m+v)%6)
evfail = defaultdict(set)
for (m, n, v) in fails:
    if m % 2 == 0 and v % 2 == 0: evfail[n % 6].add((m+v) % 6)
log("\neven-even failures: n%6 -> observed (m+v)%6 values:")
for r in sorted(evfail): log(f"  n%6={r}: (m+v)%6 in {sorted(evfail[r])}")

# odd-involved failures
oddfail = [(m, n, v) for (m, n, v) in fails if m % 2 or v % 2]
log(f"\nfailures with an odd m or v: {len(oddfail)}")
log(f"  their n values: {sorted(set(n for (_,n,_) in oddfail))}")
for (m, n, v) in sorted(oddfail):
    log(f"   m={m} n={n} v={v}  m+v={m+v} (par {m%2}{v%2})  n%6={n%6}")

OUT.close()
print("\nwrote eq3_analysis.txt")
