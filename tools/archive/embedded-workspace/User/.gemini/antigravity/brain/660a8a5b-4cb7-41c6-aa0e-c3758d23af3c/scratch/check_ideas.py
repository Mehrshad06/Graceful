# Test two ideas:
# 1) Core-pair (1, t) for even t, even r:
#    In 8_4_1_4: beta[2u] = u, beta[2u+5] = 4+u.
#    What if for ANY even r = 2w and even t = 2h, we pair indices in 2-cycles or blocks of length 2t,
#    OR test all structured solutions for (t=4, r=4), (t=4, r=6), (t=2, r=4,6,8), (t=6, r=4)?
# 2) Test Iliya Kaheni Thm 4.3 (x -> 2x mod (n+1)) adapted to t=2, n=4L, C_{2n}!

# Let's first test Idea 2: Kaheni Thm 4.3 for t=2, n=4L!
# In Kaheni Thm 4.3 (t=1, n=4L): B_i = 2i (0..2n-2)? No, let's check what happens if
# B = [0, 1, ..., n-1] or B_i = 2i, C has permutation pi(i) = 2i mod (n+1), etc.
# Wait: for t=2, if A_j = n(k+3+j) and B = permutation of [0..n-1],
# D = [n+1] + [2n+1 + n*l : 0 <= l < k-1] (the EXACT n=4L setup of new_full_outer_catalog!)
# Look at what C must be for ALL m, k >= 1:
# C has L fixed labels in [n, 2n-1] (or so) and 3L affine labels n*k + c_i!
# Wait: in inspect_4L.py earlier, for n=8,12,16,20,24,28,32, what WERE the values of C_affine?!
import json
rows = json.loads(open(r"C:\0Me\IUST\Graceful\Graceful\ala\mehrshad2\results\new_full_outer_catalog.json").read())
for r in rows:
    if len(r["parts"]) == 1 and r["parts"][0] % 4 == 0:
        n = r["parts"][0]
        B = r["B_order"]
        C = r["C_affine"]
        lows = sorted(c for a, c in C if a == 0)
        highs = sorted(c for a, c in C if a > 0)
        # Look at residues mod n of lows and highs!
        print(f"n={n:2d}: lows={lows} (lows-n={[x-n for x in lows]})")
        print(f"      highs={highs}")

# Also inspect odd-n connected from PROVED_PERIODIC_FORMULAS_FA.md:
# Check n=5,7,9,11,13,15,17,19,23,27 in periodic_prefix or results/!
print("\n=== Checking odd-n periodic formulas ===")
odd_rows = [r for r in rows if False]
# Wait let's check what json files are in mehrshad2/results
import os
print("results files:", sorted(os.listdir(r"C:\0Me\IUST\Graceful\Graceful\ala\mehrshad2\results")))
